# Worms.Server

ASP.NET Core backend a Worms-szerű játékhoz. Rétegzett felépítés (`api` / `services` / `data`), MSSQL, HTTP lobby (challenge long-poll).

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
# opcionális: MATCH_HOST / MATCH_PORT (lásd „Közös szerver” lent)

docker compose up -d --build
```

| Mit | Hol |
|---|---|
| Szerver API | http://localhost:5000 |
| Swagger | http://localhost:5000/swagger |
| Match (ENet UDP) | `MATCH_PORT` (default 7777) — Docker: `7777/udp` |

A kliens szerver URL-je egygépes demón: `http://localhost:5000`.

### Közös szerver (több gépről / bárki kihívhat bárkit)

A lobby **egy** futó szerverpéldány memóriájában él. Ha mindenki a saját `docker compose`-át indítja, **nem** látjátok egymás challenge-eit.

1. **Egy** ember (vagy egy VPS) futtatja a szervert.
2. A többiek **csak a klienst** indítják; a kliens base URL = `http://<szerver-cím>:5000` (nem localhost).
3. A szerver `.env`-jében állítsátok: `MATCH_HOST=<ugyanaz a cím, amit a kliensek elérnek>` (LAN IP, tunnel hostname, VPS IP). **Ne** írjatok személyes IP-t az `appsettings.json`-be és ne commitoljátok.
4. Solo / localhost demóra maradhat `MATCH_HOST=127.0.0.1`.

Távoli városokból a házi LAN IP gyakran nem elég — tunnel (ngrok / Cloudflare) vagy VPS kell.

### Leállítás

```powershell
docker compose down
```

```powershell
docker compose down -v # teljes törléshez
```



### API végpontok (Swagger)

#### Auth

| Metódus | Útvonal | Leírás |
|---|---|---|
| `POST` | `/api/auth/register` | regisztráció |
| `POST` | `/api/auth/login` | belépés |

Request:

```json
{ "username": "alice", "password": "test123" }
```

Sikeres válasz (`201` / `200`):

```json
{ "id": 1, "username": "alice" }
```

#### Users / Maps

| Metódus | Útvonal | Leírás |
|---|---|---|
| `GET` | `/api/users` | userek listája (`id`, `username`) |
| `GET` | `/api/maps` | pályák a DB-ből: `id`, `width`, `height`, `controlPoints[]` |
| `POST` | `/api/maps` | map upsert (create/update) ugyanazzal a sémával; közös MSSQL |

GET példa:

```json
{
  "maps": [
    {
      "id": "default",
      "width": 20.0,
      "height": 20.0,
      "controlPoints": [ { "x": 0.0, "y": 1.0 }, { "x": -4.0, "y": 1.0 }, { "x": 4.0, "y": 1.0 } ]
    }
  ]
}
```

Accept után a kliensek ENet-tel kapcsolódnak a `match.host`:`match.port`-ra. A szerver `MatchTransport` **ENet.Managed** (natív stock ENet wrapper, nem ENet-CSharp) fölött fogadja a `NetworkEvent` bájtokat (kliens `EventSerializer` framing), `ActiveMatchService` kezeli Init / Ready / StartRound / relay / EndGame. A Docker image symlinkeli a `libdl.so`-t (ENet.Managed betöltéshez).

#### Lobby

| Metódus | Útvonal | Leírás |
|---|---|---|
| `POST` | `/api/lobby/challenges` | challenge létrehozása; **long-poll** (max ~60s), amíg accept / reject / expire |
| `GET` | `/api/lobby/challenges?userId={id}` | a usernek szóló **Pending** challenge-ek |
| `POST` | `/api/lobby/challenges/{challengeId}/accept` | elfogadás |
| `POST` | `/api/lobby/challenges/{challengeId}/reject` | elutasítás |

Create body:

```json
{
  "fromUserId": 1,
  "toUserId": 2,
  "mapId": "default",
  "turnSeconds": 30,
  "weaponCount": 3
}
```

Accept / reject body:

```json
{ "userId": 2 }
```

Create / accept / reject válasz példa (accept):

```json
{
  "status": "Accepted",
  "challengeId": "24ea8579-c8b4-4f20-bb5d-38cc2aad7b84",
  "match": {
    "matchId": "126f9890-d6a4-4bec-ad38-02ea0b6c9027",
    "host": "127.0.0.1",
    "port": 7777
  }
}
```

A `match.host` / `match.port` a `.env` `MATCH_HOST` / `MATCH_PORT` értékéből jön (Docker: `Match__Host` / `Match__Port`). Local default: `127.0.0.1:7777`.

`status` értékei: `Accepted`, `Rejected`, `Expired`. Reject / expire esetén `match` `null`.

Poll válasz példa:

```json
{
  "challenges": [
    {
      "challengeId": "...",
      "fromUserId": 1,
      "mapId": "default",
      "turnSeconds": 30,
      "weaponCount": 3,
      "status": "Pending"
    }
  ]
}
```

**Teszt flow (Swagger, 2 tab):** Tab A `POST /api/lobby/challenges` (vár) → Tab B `GET .../challenges?userId=2` → Tab B accept vagy reject → Tab A megkapja az eredményt.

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
