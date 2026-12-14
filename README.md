# SpielStein

A minimal task-list web app:

- **Frontend:** plain HTML, CSS, and vanilla JavaScript (`frontend/`). No build step.
- **Backend:** C++17 with [Drogon](https://github.com/drogonframework/drogon) (`backend/`), built with CMake.
- **API:** JSON over HTTP under `/api/v1`.

> **Known limitations (read before using):**
> - Tasks are stored **in memory only**. All data is lost when the backend restarts.
> - There is **no authentication**. This is a demo, not a production-ready public service.
>   Keep it on localhost or behind a trusted network.

## Layout

```text
CMakeLists.txt                 # builds server + tests
backend/
  config.json                  # Drogon config (listen address/port, static file root)
  src/main.cpp                 # startup only
  src/controllers/             # HTTP layer (routes, JSON <-> status codes)
  src/services/                # TaskService: in-memory store + validation (no Drogon dependency)
  src/models/Task.h
  tests/TaskServiceTest.cpp    # dependency-free unit tests, run by CTest
frontend/
  index.html
  css/styles.css
  js/api.js                    # all fetch() calls
  js/app.js                    # UI behaviour
```

For development, Drogon serves both the API and the static `frontend/` folder from the
same origin (`http://127.0.0.1:8080`), so no CORS configuration is needed.

## 1. Install prerequisites

### Windows (vcpkg + Visual Studio)

1. Install **Visual Studio 2022** (or Build Tools) with the *Desktop development with C++* workload.
   This includes MSVC and CMake.
2. Install vcpkg and Drogon:

   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\vcpkg
   C:\vcpkg\bootstrap-vcpkg.bat
   C:\vcpkg\vcpkg install drogon:x64-windows
   ```

### Linux (Debian/Ubuntu)

```bash
sudo apt install build-essential cmake git libjsoncpp-dev uuid-dev zlib1g-dev openssl libssl-dev
# Then build and install Drogon from source:
# https://github.com/drogonframework/drogon/wiki/ENG-02-Installation
```

(Alternatively use vcpkg on Linux as well, then pass the toolchain file as shown below.)

## 2. Build

From the repository root, in a *Developer PowerShell for VS* on Windows:

```powershell
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Debug
```

On Linux with a system-installed Drogon:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## 3. Run tests

```bash
ctest --test-dir build -C Debug --output-on-failure
```

## 4. Run the backend (also serves the frontend)

Run from the **repository root** so `document_root: ./frontend` resolves:

```powershell
# Windows (Visual Studio generator puts binaries under build/<Config>/)
.\build\Debug\spielstein.exe backend\config.json
```

```bash
# Linux
./build/spielstein backend/config.json
```

The listen address/port is in `backend/config.json` (default `127.0.0.1:8080`).

## 5. Open the app

Browse to <http://127.0.0.1:8080/>.

## API

| Method | Path | Body | Success |
|---|---|---|---|
| `GET` | `/api/v1/health` | – | `200 {"status":"ok"}` |
| `GET` | `/api/v1/tasks` | – | `200 {"tasks":[...]}` |
| `POST` | `/api/v1/tasks` | `{"title":"..."}` | `201` created task |
| `PATCH` | `/api/v1/tasks/{id}` | `{"completed":true}` | `200` updated task |
| `DELETE` | `/api/v1/tasks/{id}` | – | `204` |

Errors return `{"error":"..."}` with `400` (invalid body, empty title, title over 200
characters, malformed id) or `404` (unknown id).

## Smoke tests with curl

Run in Git Bash or a Linux shell while the backend is running:

```bash
BASE=http://127.0.0.1:8080/api/v1

curl -i $BASE/health
curl -i $BASE/tasks
curl -i -X POST $BASE/tasks -H 'Content-Type: application/json' -d '{"title":"Read about Drogon"}'
curl -i -X PATCH $BASE/tasks/1 -H 'Content-Type: application/json' -d '{"completed":true}'
curl -i -X DELETE $BASE/tasks/1

# Expected failures
curl -i -X POST $BASE/tasks -H 'Content-Type: application/json' -d '{"title":"   "}'   # 400
curl -i -X POST $BASE/tasks -H 'Content-Type: application/json' -d 'not json'         # 400
curl -i -X PATCH $BASE/tasks/1 -H 'Content-Type: application/json' -d '{"completed":"yes"}' # 400
curl -i -X PATCH $BASE/tasks/abc -H 'Content-Type: application/json' -d '{"completed":true}' # 400
curl -i -X DELETE $BASE/tasks/9999                                                  # 404
```

## Deployment notes

- Serve `frontend/` through a reverse proxy (Caddy/Nginx) with HTTPS, and proxy `/api/` to
  Drogon listening on `127.0.0.1`.
- Add authentication before exposing write operations to an untrusted audience.
