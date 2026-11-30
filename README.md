# szoftverarch_worms_like_game_2026

Hálózati, körökre osztott 2D tüzérségi játék. **C++/Qt/OpenGL kliens** + **C# (.NET 9) szerver** MSSQL adatbázissal.

A játékhoz két dolog kell:
1. **Szerver + adatbázis** — Dockerrel indul (egy parancs).
2. **Kliens** — a játékosok gépén fut (Windows, CMake + vcpkg build).

Egy meccshez **két játékos** kell: egy kihívja a másikat, a másik elfogadja.

---

## 1. Előfeltételek

| Mihez | Mi kell |
|---|---|
| Szerver futtatása | [Docker Desktop](https://www.docker.com/products/docker-desktop/) |
| Kliens buildelése | Windows, [CMake](https://cmake.org/) ≥ 3.21, [vcpkg](https://github.com/microsoft/vcpkg), Visual Studio 2022 (vagy Ninja + MSVC) |

> A kliens jelenleg **Windowsra** épül. A szervert bármilyen Docker-képes gépen lehet futtatni.

---

## 2. Szerver indítása (Docker)

A **repó gyökeréből**:

```bash
# 1. Hozd létre a .env fájlt a minta alapján
cp .env.example .env
```

Nyisd meg a `.env`-et és állítsd be a jelszót:

```env
MSSQL_SA_PASSWORD=ValassEgyErosJelszot1!
MATCH_HOST=127.0.0.1
MATCH_PORT=7777
```

> **Jelszó szabály (MSSQL):** min. 8 karakter, legyen benne nagybetű, kisbetű és szám/szimbólum. **Ne használj `$` jelet** (a Docker Compose változónak értelmezi).

Indítsd el a szervert és az adatbázist:

```bash
docker compose up -d --build
```

Ellenőrzés (hol fut mi):

| Mi | Cím |
|---|---|
| Szerver API | http://localhost:5000 |
| Swagger (API teszteléshez) | http://localhost:5000/swagger |
| Meccs (ENet/UDP) | `7777/udp` port |

Leállítás:

```bash
docker compose down          # leállítás
docker compose down -v       # leállítás + adatbázis törlése
```

---

## 3. Kliens buildelése és futtatása (Windows)

```bash
# A vcpkg helyének beállítása (egyszer, a saját elérési utaddal)
set VCPKG_ROOT=C:\path\to\vcpkg

# A kliens mappájából
cd client/client

# Konfigurálás + build (Debug)
cmake --preset x64-debug
cmake --build --preset x64-debug
```

Release buildhez `x64-debug` helyett használd az `x64-release` presetet.

A build után a futtatható `ClientApp` az `out/build/x64-debug/` mappában jön létre — indítsd el onnan. A függőségeket (Qt 6, GLM, ENet, cpr, nlohmann-json) a vcpkg automatikusan letölti az első konfiguráláskor.

---

## 4. Játék menete (két játékossal)

1. **Mindkét játékos** elindítja a klienst.
2. Mindketten **regisztrálnak / bejelentkeznek** (felhasználónév + jelszó).
3. Az egyik játékos a főmenüben **kihívást küld** a másiknak (ellenfél + pálya + körhossz + fegyverszám).
4. A másik játékos **elfogadja** a kihívást.
5. Mindketten **karaktert választanak**, majd **Ready**.
6. A meccs körökre osztva zajlik: mozgás (A/D), ugrás (W), célzás egérrel, tüzelés. A játék akkor ér véget, ha az egyik karakter életereje elfogy.

---

## 5. Játék több gépről (közös szerver)

A lobby **egyetlen futó szerverpéldány** memóriájában él. Ha mindenki a saját gépén indít szervert, **nem látják egymás kihívásait**. Közös játékhoz:

1. **Egy** gép (vagy egy VPS) futtatja a szervert a 2. pont szerint.
2. A többiek **csak a klienst** indítják.
3. A kliens a szerver címére csatlakozik: `http://<szerver-IP>:5000` (nem `localhost`).
4. A szerver gépén a `.env`-ben a `MATCH_HOST` a kliensek által elérhető címre legyen állítva (LAN IP vagy VPS IP). Egygépes/solo demóhoz maradhat `127.0.0.1`.

> Ugyanazon a LAN-on a gép LAN IP-je elég (`ipconfig`). Interneten keresztül tunnel (ngrok / Cloudflare) vagy VPS kell.

---

## 6. Hibakeresés

| Probléma | Megoldás |
|---|---|
| `MSSQL_SA_PASSWORD must be set` | Nincs `.env`, vagy nincs benne jelszó. Lásd 2. pont. |
| A szerver azonnal leáll / nem éri el a DB-t | A DB-konténer még indul; a szerver automatikusan újrapróbál. Várj pár másodpercet, nézd: `docker compose logs -f`. |
| A kliens nem csatlakozik | Fut a szerver? (`http://localhost:5000/swagger`). Más gépről: a `localhost` helyett a szerver IP-je kell. |
| Nem látjátok egymás kihívásait | Nem ugyanazt a szervert használjátok. Lásd 5. pont. |
| vcpkg hiba a kliens buildnél | `VCPKG_ROOT` nincs beállítva, vagy nem a megfelelő elérési útra mutat. |
