from sqlalchemy import String, Enum, ForeignKey
from sqlalchemy.orm import Mapped, mapped_column
from core.database import Base
import enum
import uuid
from fastapi import APIRouter, Depends, HTTPException
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select
from core.database import get_db
from core.auth_dependency import get_huidige_gebruiker
from models.contact import Contact, ContactStatus
from models.user import User
from pydantic import BaseModel

class ContactStatus(enum.Enum):
    PENDING = "PENDING"
    ACCEPTED = "ACCEPTED"
    BLOCKED = "BLOCKED"

class Contact(Base):
    __tablename__ = "contacts"

    id: Mapped[str] = mapped_column(
        String,
        primary_key=True,
        default=lambda: str(uuid.uuid4())
    )

    owner_id: Mapped[str] = mapped_column(
        String,
        ForeignKey("users.id"),
        nullable=False
    )

    contact_user_id: Mapped[str] = mapped_column(
        String,
        ForeignKey("users.id"),
        nullable=False
    )

    status: Mapped[ContactStatus] = mapped_column(
        Enum(ContactStatus),
        nullable=False
    )

router = APIRouter(prefix="/contacts")

class InviteRequest(BaseModel):
    contact_user_id: str

@router.post("/invite")
async def invite_contact(
    req: InviteRequest,
    gebruiker_id: str = Depends(get_huidige_gebruiker),
    db: AsyncSession = Depends(get_db)
):
    if gebruiker_id == req.contact_user_id:
        raise HTTPException(400, "Je kunt jezelf niet toevoegen")

    user = await db.get(User, req.contact_user_id)
    if not user:
        raise HTTPException(404, "Gebruiker niet gevonden")

    bestaand = await db.execute(
        select(Contact).where(
            Contact.owner_id == gebruiker_id,
            Contact.contact_user_id == req.contact_user_id
        )
    )
    if bestaand.scalar_one_or_none():
        raise HTTPException(400, "Contact bestaat al")

    contact = Contact(
        owner_id=gebruiker_id,
        contact_user_id=req.contact_user_id,
        status=ContactStatus.PENDING
    )

    db.add(contact)
    await db.commit()

    return {"status": "uitnodiging_verstuurd"}

@router.post("/accept")
async def accept_contact(
    req: InviteRequest,
    gebruiker_id: str = Depends(get_huidige_gebruiker),
    db: AsyncSession = Depends(get_db)
):
    result = await db.execute(
        select(Contact).where(
            Contact.owner_id == req.contact_user_id,
            Contact.contact_user_id == gebruiker_id,
            Contact.status == ContactStatus.PENDING
        )
    )

    invite = result.scalar_one_or_none()
    if not invite:
        raise HTTPException(404, "Geen uitnodiging gevonden")

    invite.status = ContactStatus.ACCEPTED

    tegen = Contact(
        owner_id=gebruiker_id,
        contact_user_id=req.contact_user_id,
        status=ContactStatus.ACCEPTED
    )

    db.add(tegen)
    await db.commit()

    return {"status": "contact_geaccepteerd"}

@router.post("/block")
async def block_contact(
    req: InviteRequest,
    gebruiker_id: str = Depends(get_huidige_gebruiker),
    db: AsyncSession = Depends(get_db)
):
    result = await db.execute(
        select(Contact).where(
            Contact.owner_id == gebruiker_id,
            Contact.contact_user_id == req.contact_user_id
        )
    )
    contact = result.scalar_one_or_none()

    if contact:
        contact.status = ContactStatus.BLOCKED
    else:
        contact = Contact(
            owner_id=gebruiker_id,
            contact_user_id=req.contact_user_id,
            status=ContactStatus.BLOCKED
        )
        db.add(contact)

    # Verwijder omgekeerde relatie
    await db.execute(
        select(Contact).where(
            Contact.owner_id == req.contact_user_id,
            Contact.contact_user_id == gebruiker_id
        )
    )

    await db.commit()
    return {"status": "contact_geblokkeerd"}

@router.get("")
async def list_contacts(
    gebruiker_id: str = Depends(get_huidige_gebruiker),
    db: AsyncSession = Depends(get_db)
):
    result = await db.execute(
        select(Contact).where(
            Contact.owner_id == gebruiker_id,
            Contact.status == ContactStatus.ACCEPTED
        )
    )

    return result.scalars().all()
