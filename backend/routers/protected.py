from fastapi import APIRouter, Depends
from core.auth_dependency import get_huidige_gebruiker

router = APIRouter()

@router.get("/me")
def mijn_profiel(
    gebruiker_id: str = Depends(get_huidige_gebruiker)
):
    return {
        "user_id": gebruiker_id,
        "status": "ingelogd"
    }
