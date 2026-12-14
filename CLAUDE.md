# Project Instructions for Claude

## Project goal

Build a small, maintainable web application with:

- **Frontend:** plain HTML, CSS, and vanilla JavaScript only.
- **Backend:** C++ using the **Drogon** HTTP framework.
- **Communication:** JSON over HTTP between the browser and backend.

Keep the first version deliberately small. Do not introduce a frontend framework, a Node.js build system, or unnecessary infrastructure.

## Technology constraints

### Frontend

- Use semantic HTML5, modern CSS, and vanilla JavaScript (ES modules are fine).
- Do not use React, Vue, Angular, jQuery, TypeScript, or frontend component frameworks.
- Do not require a frontend build step. The frontend should be directly servable as static files.
- Keep JavaScript modular and avoid putting application logic in inline event handlers.
- Use `fetch()` for API calls.
- Render user-provided data safely. Prefer `textContent` and DOM APIs; do not insert untrusted values with `innerHTML`.

### Backend

- Use C++ and Drogon for HTTP routing and request handling.
- Use CMake as the build system.
- Use the C++ standard supported by the installed compiler and Drogon version; prefer C++17 or newer when available.
- Return JSON responses with appropriate HTTP status codes and content types.
- Keep HTTP/controller code separate from application/business logic.
- Do not add a database in the initial version unless explicitly requested. Start with a simple in-memory model if persistence is not required, and document that data is lost when the process restarts.

## Suggested initial application

Implement a small **task list** application so the frontend and backend integration can be demonstrated without adding unnecessary complexity.

Minimum functionality:

1. Display the current tasks.
2. Add a task with a title.
3. Mark a task as completed or active.
4. Delete a task.
5. Show useful loading, empty, success, and error states in the UI.

Each task should have at least:

- `id`: unique identifier.
- `title`: non-empty string.
- `completed`: boolean.

## HTTP API contract

Use a versioned API prefix: `/api/v1`.

| Method | Path | Purpose | Expected response |
|---|---|---|---|
| `GET` | `/api/v1/tasks` | List tasks | `200` with a JSON array or object containing `tasks` |
| `POST` | `/api/v1/tasks` | Create a task | `201` with the created task |
| `PATCH` | `/api/v1/tasks/{id}` | Update completion state | `200` with the updated task |
| `DELETE` | `/api/v1/tasks/{id}` | Delete a task | `204` on success |
| `GET` | `/api/v1/health` | Health check | `200` with a small JSON status object |

Example task JSON:

```json
{
  "id": "unique-id",
  "title": "Read about Drogon",
  "completed": false
}
```

Example create request:

```json
{
  "title": "Read about Drogon"
}
```

API behavior:

- Validate request bodies and path parameters.
- Reject missing, empty, or excessively long task titles with `400 Bad Request` and a useful JSON error message.
- Return `404 Not Found` when a task ID does not exist.
- Return consistent JSON error objects, for example `{ "error": "A clear explanation" }`.
- Do not expose stack traces, filesystem paths, secrets, or internal implementation details in HTTP responses.

## Suggested repository layout

Use a straightforward layout similar to:

```text
project-root/
├── CLAUDE.md
├── README.md
├── CMakeLists.txt
├── backend/
│   ├── CMakeLists.txt          # Optional if the root CMake file is preferred
│   ├── config.json             # Non-secret local server configuration
│   ├── src/
│   │   ├── main.cpp
│   │   ├── controllers/
│   │   │   └── TaskController.h
│   │   ├── services/
│   │   │   ├── TaskService.h
│   │   │   └── TaskService.cpp
│   │   └── models/
│   │       └── Task.h
│   └── tests/
├── frontend/
│   ├── index.html
│   ├── css/
│   │   └── styles.css
│   └── js/
│       ├── app.js
│       └── api.js
└── .gitignore
```

Adjust the layout if the installed Drogon project conventions make a simpler structure more appropriate. Avoid creating empty abstractions or directories that are not needed.

## Design and implementation guidance

### Backend design

- Keep `main.cpp` focused on application startup and Drogon configuration.
- Use Drogon controllers or clearly registered routes for HTTP endpoints.
- Put task operations and validation in a small service class rather than embedding all logic in route handlers.
- Use Drogon's JSON support for parsing and serializing JSON.
- Use appropriate HTTP methods and status codes; do not make state changes through `GET` requests.
- Avoid global mutable state where practical. If in-memory storage is used, protect shared state against concurrent requests (for example, with a mutex).
- Bind to a configurable address and port. For local development, use `127.0.0.1` unless access from another machine is intentionally required.
- Do not hard-code production secrets or credentials.

### Frontend design

- Keep the interface responsive and usable on desktop and mobile.
- Use a simple, accessible layout with labels, buttons, and visible keyboard focus states.
- Keep API communication in `frontend/js/api.js` and UI behavior in `frontend/js/app.js`.
- Handle non-2xx responses and network failures explicitly.
- Disable or otherwise protect controls while an operation is in progress to avoid accidental duplicate submissions.
- Do not assume the API is always available.

### Serving the frontend

For the initial development setup, it is acceptable to serve the frontend with a small static-file development server and run Drogon separately. Document the commands and configure the frontend API base URL clearly.

For a simple deployment, prefer serving the static frontend through a reverse proxy such as Caddy or Nginx and proxying `/api/` requests to the Drogon backend. Do not make the database or backend administration interfaces publicly accessible.

If the frontend and API are served from different origins during development, configure CORS narrowly for the exact development origin. Do not use wildcard origins with credentials.

## Build, run, and test

Provide clear, reproducible instructions in `README.md` for:

1. Installing the compiler, CMake, and Drogon dependencies on the target development OS.
2. Configuring and building the C++ backend with CMake.
3. Running the Drogon backend.
4. Serving the static frontend locally.
5. Opening the application in a browser.
6. Running backend tests or at least repeatable API smoke tests (for example, with `curl`).

Use an out-of-source build directory such as `build/`; do not commit generated build artifacts.

Add basic tests for task validation and service behavior where practical. Verify the API with both successful and invalid requests.

## Security baseline

Even for a small demo:

- Validate all client input on the backend; frontend validation is only a usability aid.
- Do not trust client-supplied IDs or state without validation.
- Do not log secrets or sensitive request data.
- Keep CORS restrictive.
- Use HTTPS when deployed outside localhost (normally terminated at Caddy/Nginx or a trusted hosting proxy).
- Keep the backend listening on localhost or a private interface when it is behind a reverse proxy.
- Expose only the required public HTTP(S) entry points. Never expose database ports publicly if a database is added later.
- Add authentication and authorization before storing private or user-specific data or exposing write operations to an untrusted public audience.
- Explain clearly that the initial task-list demo has no authentication and must not be treated as a production-ready public service.

## Working instructions for Claude

1. Inspect the existing repository before changing files. Preserve existing conventions where sensible.
2. If the repository is empty, create the minimal structure described above.
3. First propose a short implementation plan, then implement the smallest complete working vertical slice.
4. Build the backend and run the available tests. Fix build errors rather than merely describing them.
5. Verify the HTTP endpoints with repeatable requests where the environment permits.
6. Check the browser-side code for correct API paths, JSON handling, and error states.
7. Keep dependencies minimal and explain every additional dependency.
8. Do not silently replace the required technologies. The frontend must remain plain HTML/CSS/JavaScript, and the backend must remain C++ with Drogon.
9. Do not claim that a build or test passed unless you actually ran it and observed success. If a command cannot be run, state why and provide the exact command for the user.
10. Update `README.md` whenever setup, build, run, configuration, or deployment behavior changes.

## Definition of done

The initial implementation is complete when:

- The frontend loads in a browser without a frontend framework or build pipeline.
- The frontend can list, add, complete/uncomplete, and delete tasks through the Drogon API.
- The backend builds successfully with CMake in the target environment.
- API validation and error responses behave as documented.
- The health endpoint responds successfully.
- Setup and run instructions are documented in `README.md`.
- Known limitations, especially in-memory storage and lack of authentication, are clearly documented.
