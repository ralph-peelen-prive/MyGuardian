from fastapi import APIRouter

router = APIRouter()

@router.get("/health")
def health_check():
    """
    Health check endpoint.
    Wordt gebruikt voor monitoring en docker checks.
    """
    return {
        "status": "ok",
        "service": "guardian-backend"
    }
