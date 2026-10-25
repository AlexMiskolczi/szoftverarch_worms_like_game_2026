# Worms.Server

ASP.NET Core backend a Worms-szerű játékhoz. Rétegzett felépítés (`api` / `services` / `data`), MSSQL, HTTP + később SignalR.

---

## Kliens releváns

A kliens teszteléséhez elég a szervert Dockerben elindítani.

### Előfeltétel

- [Docker Desktop](https://www.docker.com/products/docker-desktop/)

### Indítás

A repo gyökeréből:

```powershell
cp .env.example .env
# szerkeszd a .env-et: MSSQL_SA_PASSWORD
# (min. 8 karakter, nagybetű + kisbetű + szám/szimbólum; ne használj $ jelet)

docker compose up -d --build
```

| Mit | Hol |
|---|---|
| Szerver API | http://localhost:5000 |
| Swagger | http://localhost:5000/swagger |

A kliens `config.json`-jában a szerver URL: `http://localhost:5000` .

### Leállítás

```powershell
docker compose down
```

```powershell
docker compose down -v # teljes törléshez
```



### Auth végpontok Swaggeren

| Metódus | Útvonal | Leírás |
|---|---|---|
| `POST` | `/api/auth/register` | regisztráció |
| `POST` | `/api/auth/login` | belépés |

Példa body:

```json
{ "username": "test_user", "email": "test_user@worms.local", "password": "test123" }
```

---

## Szerver releváns

Akkor kell, ha a szervert debugolod / kódot írsz. A DB továbbra is Dockerben fut.

### Előfeltételek

- [Docker Desktop](https://www.docker.com/products/docker-desktop/)
- [.NET SDK 9](https://dotnet.microsoft.com/download)

### Indítás

```powershell
# repo gyökér
docker compose up -d worms-db

# server mappa
cd server
dotnet tool restore
dotnet user-secrets set "ConnectionStrings:WormsDb" "Server=localhost,1433;Database=WormsDb;User Id=sa;Password=<ugyanaz mint a .env-ben>;TrustServerCertificate=True"
dotnet run
```

Swagger: http://localhost:5106/swagger
