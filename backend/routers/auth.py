from fastapi import APIRouter, HTTPException, Depends
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select

from core.database import get_db
from core.security import (
    hash_wachtwoord,
    verifieer_wachtwoord,
    maak_access_token
)
from models.user import User
from pydantic import BaseModel

router = APIRouter()

class RegisterRequest(BaseModel):
    display_name: str
    phone_number: str
    password: str

class LoginRequest(BaseModel):
    phone_number: str
    password: str

@router.post("/auth/register")
async def register(
    req: RegisterRequest,
    db: AsyncSession = Depends(get_db)
):
    result = await db.execute(
        select(User).where(User.phone_number == req.phone_number)
    )
    if result.scalar_one_or_none():
        raise HTTPException(
            status_code=400,
            detail="Gebruiker bestaat al"
        )

    user = User(
        display_name=req.display_name,
        phone_number=req.phone_number,
        hashed_password=hash_wachtwoord(req.password)
    )

    db.add(user)
    await db.commit()

    return {"status": "geregistreerd"}

@router.post("/auth/login")
async def login(
    req: LoginRequest,
    db: AsyncSession = Depends(get_db)
):
    result = await db.execute(
        select(User).where(User.phone_number == req.phone_number)
    )
    user = result.scalar_one_or_none()

    if not user or not verifieer_wachtwoord(
        req.password, user.hashed_password
    ):
        raise HTTPException(
            status_code=401,
            detail="Ongeldige inloggegevens"
        )

    token = maak_access_token({"sub": user.id})

    return {
        "access_token": token,
        "token_type": "bearer"
    }
