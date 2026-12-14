// All HTTP communication with the backend lives here.
// Relative base URL: works when the frontend is served by Drogon or by a reverse
// proxy that forwards /api/ to the backend.
const API_BASE = '/api/v1';

export class ApiError extends Error {
  constructor(message, status) {
    super(message);
    this.name = 'ApiError';
    this.status = status; // 0 = network failure
  }
}

async function request(path, { method = 'GET', body } = {}) {
  const options = { method, headers: { Accept: 'application/json' } };
  if (body !== undefined) {
    options.headers['Content-Type'] = 'application/json';
    options.body = JSON.stringify(body);
  }

  let response;
  try {
    response = await fetch(`${API_BASE}${path}`, options);
  } catch {
    throw new ApiError('Cannot reach the server. Is the backend running?', 0);
  }

  if (response.status === 204) return null;

  let data = null;
  try {
    data = await response.json();
  } catch {
    // Non-JSON body; handled below.
  }

  if (!response.ok) {
    const message = data && typeof data.error === 'string'
      ? data.error
      : `Request failed (HTTP ${response.status}).`;
    throw new ApiError(message, response.status);
  }
  if (data === null) {
    throw new ApiError('Unexpected response from the server.', response.status);
  }
  return data;
}

export async function listTasks() {
  const data = await request('/tasks');
  return Array.isArray(data.tasks) ? data.tasks : [];
}

export function createTask(title) {
  return request('/tasks', { method: 'POST', body: { title } });
}

export function setTaskCompleted(id, completed) {
  return request(`/tasks/${encodeURIComponent(id)}`, { method: 'PATCH', body: { completed } });
}

export function deleteTask(id) {
  return request(`/tasks/${encodeURIComponent(id)}`, { method: 'DELETE' });
}
