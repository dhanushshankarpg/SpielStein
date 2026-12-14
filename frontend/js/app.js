// UI behaviour. Uses DOM APIs + textContent only (no innerHTML with user data).
import { listTasks, createTask, setTaskCompleted, deleteTask } from './api.js';

const form = document.getElementById('task-form');
const input = document.getElementById('task-title');
const submitButton = form.querySelector('button[type="submit"]');
const listEl = document.getElementById('task-list');
const statusEl = document.getElementById('status');
const emptyEl = document.getElementById('empty-state');

let tasks = [];
let loaded = false;

function setStatus(message, kind = 'info') {
  statusEl.textContent = message;
  statusEl.dataset.kind = kind;
}

// Disables controls while `action` runs; reports errors in the status line.
async function withBusy(controls, action, successMessage) {
  controls.forEach((c) => { c.disabled = true; });
  try {
    await action();
    if (successMessage) setStatus(successMessage, 'success');
    return true;
  } catch (err) {
    setStatus(err.message || 'Something went wrong.', 'error');
    return false;
  } finally {
    controls.forEach((c) => { c.disabled = false; });
  }
}

function renderTask(task) {
  const li = document.createElement('li');
  li.className = 'task';
  li.classList.toggle('completed', task.completed);

  const label = document.createElement('label');
  const checkbox = document.createElement('input');
  checkbox.type = 'checkbox';
  checkbox.checked = task.completed;
  const title = document.createElement('span');
  title.className = 'task-title';
  title.textContent = task.title;
  label.append(checkbox, title);

  const del = document.createElement('button');
  del.type = 'button';
  del.className = 'delete';
  del.textContent = 'Delete';
  del.setAttribute('aria-label', `Delete task: ${task.title}`);

  checkbox.addEventListener('change', async () => {
    await withBusy([checkbox, del], async () => {
      const updated = await setTaskCompleted(task.id, checkbox.checked);
      tasks = tasks.map((t) => (t.id === updated.id ? updated : t));
    }, 'Task updated.');
    render(); // re-render from state (also reverts the checkbox on failure)
  });

  del.addEventListener('click', async () => {
    const ok = await withBusy([checkbox, del], async () => {
      await deleteTask(task.id);
      tasks = tasks.filter((t) => t.id !== task.id);
    }, 'Task deleted.');
    if (ok) render();
  });

  li.append(label, del);
  return li;
}

function render() {
  listEl.replaceChildren(...tasks.map(renderTask));
  emptyEl.hidden = !loaded || tasks.length > 0;
}

form.addEventListener('submit', async (event) => {
  event.preventDefault();
  const title = input.value.trim();
  if (!title) {
    setStatus('Please enter a task title.', 'error');
    input.focus();
    return;
  }

  const ok = await withBusy([input, submitButton], async () => {
    const task = await createTask(title);
    tasks.push(task);
  }, 'Task added.');

  if (ok) {
    input.value = '';
    render();
  }
  input.focus();
});

async function init() {
  setStatus('Loading tasks…');
  const ok = await withBusy([input, submitButton], async () => {
    tasks = await listTasks();
    loaded = true;
  });
  if (ok) setStatus('');
  render();
}

init();
