from fastapi import FastAPI
from backend.core.database import engine, Base
from routers import health, auth, protected, contacts

app = FastAPI(
    title="Guardian Backend",
    description="Backend voor Guardian App",
    version="0.2.0"
)
@app.on_event("startup")
async def startup():
    async with engine.begin() as conn:
        await conn.run_sync(Base.metadata.create_all)
        
app.include_router(health.router)
app.include_router(auth.router)
app.include_router(protected.router)
app.include_router(contacts.router)