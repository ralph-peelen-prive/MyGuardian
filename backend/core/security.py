from datetime import datetime, timedelta
from jose import jwt
from passlib.context import CryptContext
from backend.core.config import SECRET_KEY, ALGORITHM, ACCESS_TOKEN_EXPIRE_MINUTES

pwd_context = CryptContext(schemes=["bcrypt"], deprecated="auto")

def hash_wachtwoord(wachtwoord: str) -> str:
    """Hash een wachtwoord voor veilige opslag"""
    return pwd_context.hash(wachtwoord)

def verifieer_wachtwoord(plain: str, hashed: str) -> bool:
    """Controleer of wachtwoord klopt"""
    return pwd_context.verify(plain, hashed)

def maak_access_token(data: dict) -> str:
    """Maak een JWT access token"""
    to_encode = data.copy()
    expire = datetime.utcnow() + timedelta(
        minutes=ACCESS_TOKEN_EXPIRE_MINUTES
    )
    to_encode.update({"exp": expire})
    return jwt.encode(to_encode, SECRET_KEY, algorithm=ALGORITHM)
