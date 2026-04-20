from fastapi import Depends, HTTPException, status
from fastapi.security import HTTPBearer, HTTPAuthorizationCredentials
from jose import jwt, JWTError
from core.config import SECRET_KEY, ALGORITHM

security = HTTPBearer()

def get_huidige_gebruiker(
    credentials: HTTPAuthorizationCredentials = Depends(security)
) -> str:
    try:
        payload = jwt.decode(
            credentials.credentials,
            SECRET_KEY,
            algorithms=[ALGORITHM]
        )
        gebruiker_id = payload.get("sub")
        if not gebruiker_id:
            raise ValueError()
        return gebruiker_id
    except Exception:
        raise HTTPException(
            status_code=401,
            detail="Token ongeldig of verlopen"
        )
