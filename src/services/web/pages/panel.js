// Offline panel served by Lilka. Works on a LAN without internet; installing new apps uses the catalog.
// Everything from the device (file names, app names) goes in as text, never as HTML: this page holds the token.
'use strict';

const STRINGS = {
    en: {
        files: 'Files', apps: 'Apps', device: 'Device', catalog: 'Catalog ↗',
        pairTitle: 'Pair this browser', pairIntro: 'Lilka only lets in browsers you approve on the device itself.',
        pairName: 'Name for this browser', pairBtn: 'Pair', pairExpires: 'Expires in',
        pairStep1: 'On Lilka open Settings → Services → Web → Web access, then press:',
        up: '↑ Up', newFolder: 'New folder', upload: 'Upload', installed: 'Installed', install: 'Install',
        kindApps: 'app', kindWallpapers: 'wallpaper', wallpaper: 'Wallpaper', reset: 'Reset',
        reboot: 'Reboot', firmware: 'Firmware update', firmwareHint: "Pick firmware.bin. Lilka restarts when it's written.",
        chooseFile: 'Choose file', browsers: 'Paired browsers', unpair: 'Unpair this browser',
        run: 'Run', download: 'Download', rename: 'Rename', delete: 'Delete', remove: 'Remove', setWallpaper: 'Set wallpaper',
        empty: 'Empty', noApps: 'Nothing installed from the catalog yet', thisBrowser: 'this browser',
        update: 'Update to {0}', updateAll: 'Update all ({0})', updating: 'Updating {0}…', updated: 'Updated',
        folderName: 'Folder name', newName: 'New name', confirmDelete: 'Delete {0}?', confirmReboot: 'Reboot Lilka?',
        confirmFirmware: 'Flash {0}? Lilka restarts afterwards.', confirmRemove: 'Remove {0}?',
        started: 'Started on Lilka', done: 'Done', failed: 'Failed: {0}', uploading: 'Uploading {0}…',
        installing: 'Installing…', denied: 'Pairing was denied on Lilka', expired: 'Time ran out, try again',
        pairing_locked: 'Too many wrong combos, wait a minute', pairing_busy: 'This computer already waits for pairing',
        clients_full: 'Too many paired browsers, remove one on Lilka', restarting: 'Firmware written, Lilka restarts…',
        edit: 'Edit', back: '← Back', save: 'Save', saved: 'Saved', unsaved: 'Unsaved changes',
        confirmDiscard: 'Discard unsaved changes?', badJson: 'Invalid JSON: {0}', wrap: 'Wrap lines',
        edStatus: 'Ln {0}, Col {1} · {2} lines · {3}',
        ip: 'IP', version: 'Keira', model: 'Model', uptime: 'Uptime', memory: 'Free memory', sd: 'SD card', app: 'On screen',
    },
    uk: {
        files: 'Файли', apps: 'Застосунки', device: 'Пристрій', catalog: 'Каталог ↗',
        pairTitle: 'Підключити браузер', pairIntro: 'Лілка пускає лише браузери, які ви підтвердили на самому пристрої.',
        pairName: 'Назва цього браузера', pairBtn: 'Підключити', pairExpires: 'Залишилось',
        pairStep1: 'На Лілці відкрийте Налаштування → Сервіси → Веб → Веб-доступ і натисніть:',
        up: '↑ Вгору', newFolder: 'Нова тека', upload: 'Завантажити', installed: 'Встановлені', install: 'Встановити',
        kindApps: 'застосунок', kindWallpapers: 'шпалери', wallpaper: 'Шпалери', reset: 'Скинути',
        reboot: 'Перезавантажити', firmware: 'Оновлення прошивки', firmwareHint: 'Оберіть firmware.bin. Після запису Лілка перезавантажиться.',
        chooseFile: 'Обрати файл', browsers: 'Підключені браузери', unpair: 'Відключити цей браузер',
        run: 'Запустити', download: 'Скачати', rename: 'Перейменувати', delete: 'Видалити', remove: 'Видалити', setWallpaper: 'На шпалери',
        empty: 'Порожньо', noApps: 'З каталогу ще нічого не встановлено', thisBrowser: 'цей браузер',
        update: 'Оновити до {0}', updateAll: 'Оновити все ({0})', updating: 'Оновлення {0}…', updated: 'Оновлено',
        folderName: 'Назва теки', newName: 'Нова назва', confirmDelete: 'Видалити {0}?', confirmReboot: 'Перезавантажити Лілку?',
        confirmFirmware: 'Прошити {0}? Потім Лілка перезавантажиться.', confirmRemove: 'Видалити {0}?',
        started: 'Запущено на Лілці', done: 'Готово', failed: 'Помилка: {0}', uploading: 'Завантаження {0}…',
        installing: 'Встановлення…', denied: 'На Лілці відхилили запит', expired: 'Час вийшов, спробуйте ще',
        pairing_locked: 'Забагато невірних комбінацій, зачекайте хвилину', pairing_busy: "Цей комп'ютер уже чекає підключення",
        clients_full: 'Забагато браузерів, видаліть один на Лілці', restarting: 'Прошивку записано, Лілка перезавантажується…',
        edit: 'Редагувати', back: '← Назад', save: 'Зберегти', saved: 'Збережено', unsaved: 'Є незбережені зміни',
        confirmDiscard: 'Відкинути незбережені зміни?', badJson: 'Невірний JSON: {0}', wrap: 'Переносити рядки',
        edStatus: 'Рядок {0}, стовпець {1} · рядків: {2} · {3}',
        ip: 'IP', version: 'Keira', model: 'Модель', uptime: 'Працює', memory: "Вільна пам'ять", sd: 'SD-карта', app: 'На екрані',
    },
};
const LANG = (navigator.language || '').startsWith('uk') ? 'uk' : 'en';
function t(key, ...args) {
    const s = STRINGS[LANG][key] || STRINGS.en[key] || key;
    return s.replace(/\{(\d)\}/g, (_, i) => args[i]);
}

const $ = (id) => document.getElementById(id);

// Builds an element. Children that are strings become text nodes
function el(tag, attrs, ...children) {
    const node = document.createElement(tag);
    for (const k in attrs || {}) {
        if (k === 'onclick') node.addEventListener('click', attrs[k]);
        else if (k === 'class') node.className = attrs[k];
        else node.setAttribute(k, attrs[k]);
    }
    for (const c of children) if (c !== null && c !== undefined) node.append(c);
    return node;
}

// Outline icons on a 24x24 grid, drawn with currentColor so they follow the button's colour
const ICONS = {
    up: ['M12 19V5', 'M5 12l7-7 7 7'],
    folder: ['M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z'],
    file: ['M14 3H6a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V9z', 'M14 3v6h6'],
    folderPlus: ['M3 7a2 2 0 0 1 2-2h4l2 2h8a2 2 0 0 1 2 2v8a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z', 'M12 10v6', 'M9 13h6'],
    upload: ['M4 17v2a1 1 0 0 0 1 1h14a1 1 0 0 0 1-1v-2', 'M12 15V4', 'M7 9l5-5 5 5'],
    download: ['M4 17v2a1 1 0 0 0 1 1h14a1 1 0 0 0 1-1v-2', 'M12 4v11', 'M7 10l5 5 5-5'],
    run: ['M7 4v16l13-8z'],
    edit: ['M14 3H6a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V9z', 'M14 3v6h6', 'M8 13h8', 'M8 17h5'],
    wallpaper: ['M4 6a2 2 0 0 1 2-2h12a2 2 0 0 1 2 2v12a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2z', 'M4 16l5-5 4 4 2-2 5 5', 'M15 8h.01'],
    rename: ['M4 20h4L19 9a2.83 2.83 0 0 0-4-4L4 16z', 'M13.5 6.5l4 4'],
    wrap: ['M4 6h16', 'M4 12h13a3 3 0 0 1 0 6h-4', 'M15 16l-2 2 2 2', 'M4 18h5'],
    delete: ['M4 7h16', 'M10 11v6', 'M14 11v6', 'M5 7l1 12a2 2 0 0 0 2 2h8a2 2 0 0 0 2-2l1-12', 'M9 7V4h6v3'],
};

function icon(name) {
    const ns = 'http://www.w3.org/2000/svg';
    const svg = document.createElementNS(ns, 'svg');
    svg.setAttribute('class', 'ico');
    svg.setAttribute('viewBox', '0 0 24 24');
    svg.setAttribute('aria-hidden', 'true');
    for (const d of ICONS[name]) {
        const path = document.createElementNS(ns, 'path');
        path.setAttribute('d', d);
        svg.append(path);
    }
    return svg;
}

// Icon-only button; the label becomes its tooltip and accessible name
function iconButton(name, label, onclick, extraClass) {
    return el('button', { class: 'btn icon' + (extraClass ? ' ' + extraClass : ''), title: label, 'aria-label': label, onclick }, icon(name));
}

// Same for a button that's already in the page
function setIcon(node, name, label) {
    node.replaceChildren(icon(name), ...[...node.children].filter((c) => c.tagName === 'INPUT'));
    node.title = label;
    node.setAttribute('aria-label', label);
}

let toastTimer;
function toast(text, bad) {
    const box = $('toast');
    box.textContent = text;
    box.className = 'toast' + (bad ? ' bad' : '');
    box.hidden = false;
    clearTimeout(toastTimer);
    toastTimer = setTimeout(() => (box.hidden = true), 3500);
}

function errorText(res) {
    const e = res.data && res.data.error;
    return e ? STRINGS[LANG][e.code] || e.message || e.code : 'HTTP ' + res.status;
}

// Calls the API; on 401 drops the token and goes back to pairing
async function call(method, path, body) {
    const res = await Lilka.api(method, path, body);
    if (res.status === 401) {
        Lilka.setToken('');
        showPairing();
    }
    return res;
}

//============================================================================
// Pairing and tabs
//============================================================================

function showSection(name) {
    for (const id of ['pair', 'files', 'editor', 'apps', 'device']) $(id).hidden = id !== name;
    $('tabs').hidden = name === 'pair';
    const tab = name === 'editor' ? 'files' : name;
    for (const b of document.querySelectorAll('#tabs button')) b.classList.toggle('active', b.dataset.tab === tab);
    if (name === 'files') loadFiles();
    if (name === 'apps') loadApps();
    if (name === 'device') loadDevice();
}

function showPairing() {
    $('pair-start').hidden = false;
    $('pair-wait').hidden = true;
    $('pair-name').value = Lilka.clientName();
    showSection('pair');
}

let pairTimer;
$('pair-btn').onclick = async () => {
    $('pair-error').hidden = true;
    $('pair-btn').disabled = true;
    const result = await Lilka.pair($('pair-name').value, (combo, seconds) => {
        $('pair-start').hidden = true;
        $('pair-wait').hidden = false;
        $('pair-combo').replaceChildren(Lilka.comboElement(combo));
        const end = Date.now() + seconds * 1000;
        clearInterval(pairTimer);
        const tick = () => ($('pair-left').textContent = Math.max(0, Math.round((end - Date.now()) / 1000)));
        tick();
        pairTimer = setInterval(tick, 1000);
    });
    clearInterval(pairTimer);
    $('pair-btn').disabled = false;
    if (result === 'approved') {
        showSection('files');
        return;
    }
    $('pair-start').hidden = false;
    $('pair-wait').hidden = true;
    $('pair-error').textContent = t(result) !== result ? t(result) : t('failed', result);
    $('pair-error').hidden = false;
};

for (const b of document.querySelectorAll('#tabs button')) b.onclick = () => leaveEditor() && showSection(b.dataset.tab);

//============================================================================
// Files
//============================================================================

let cwd = '/sd';
const RUNNABLE = /\.(lua|bin|nes|rom|mp3|wav|mod|aac|flac|lt|png|jpe?g|gif|bmp)$/i;
// Lua files here are apps; Lua wallpapers come from the catalog (Apps tab)
const WALLPAPER = /\.(png|jpe?g|gif|bmp)$/i;
const EDITABLE = /\.(txt|lua|md|json|version)$/i;
// The whole file sits in a textarea and goes back in one request, so keep it small
const EDIT_MAX = 256 * 1024;
const join = (dir, name) => (dir === '/' ? '' : dir) + '/' + name;
const parent = (path) => path.substring(0, path.lastIndexOf('/')) || '/';
const q = encodeURIComponent;

async function loadFiles(path) {
    if (path !== undefined) cwd = path;
    const res = await call('GET', '/fs/list?path=' + q(cwd));
    if (!res.ok) {
        if (res.status !== 401) toast(errorText(res), true);
        if (cwd !== '/' && res.status === 404) loadFiles(parent(cwd));
        return;
    }
    renderCrumbs();
    const entries = res.data.entries.sort((a, b) => b.dir - a.dir || a.name.localeCompare(b.name));
    const list = $('fs-list');
    list.replaceChildren();
    if (!entries.length) list.append(el('li', { class: 'empty' }, t('empty')));
    for (const e of entries) {
        const full = join(cwd, e.name);
        const editable = !e.dir && EDITABLE.test(e.name) && e.size <= EDIT_MAX;
        // Folders open, editable files open in the editor; a click anywhere on the row does it
        const open = e.dir ? () => loadFiles(full) : editable ? () => editPath(full) : null;
        const label = open
            ? el('a', { href: '#', class: e.dir ? 'label dir' : 'label', onclick: (ev) => (ev.preventDefault(), open()) }, e.name)
            : el('span', { class: 'label' }, e.name);
        if (editable) label.title = t('edit');
        const name = el('span', { class: 'name entry' }, icon(e.dir ? 'folder' : editable ? 'edit' : 'file'), label);
        const actions = el('span', { class: 'actions' });
        if (!e.dir && RUNNABLE.test(e.name)) actions.append(iconButton('run', t('run'), () => runPath(full)));
        if (!e.dir && WALLPAPER.test(e.name)) actions.append(iconButton('wallpaper', t('setWallpaper'), () => wallpaperPath(full)));
        if (!e.dir) actions.append(iconButton('download', t('download'), () => downloadPath(full, e.name)));
        if (cwd !== '/') {
            actions.append(iconButton('rename', t('rename'), () => renamePath(full, e.name)));
            actions.append(iconButton('delete', t('delete'), () => deletePath(full, e), 'danger'));
        }
        const row = el('li', open ? { class: 'openable' } : {}, name, el('span', { class: 'size' }, Lilka.formatSize(e.size)), actions);
        if (open) row.addEventListener('click', (ev) => !ev.target.closest('a, button') && open());
        list.append(row);
    }
    $('fs-up').disabled = cwd === '/';
    $('fs-mkdir').disabled = cwd === '/';
}

function renderCrumbs() {
    const box = $('crumbs');
    box.replaceChildren(el('a', { href: '#', onclick: (ev) => (ev.preventDefault(), loadFiles('/')) }, '/'));
    let acc = '';
    for (const part of cwd.split('/').filter(Boolean)) {
        acc += '/' + part;
        const target = acc;
        box.append(el('a', { href: '#', onclick: (ev) => (ev.preventDefault(), loadFiles(target)) }, part + '/'));
    }
}

async function runPath(path) {
    const res = await call('POST', '/run', { path });
    if (!res.ok) return toast(errorText(res), true);
    const job = await Lilka.waitJob(res.data.job);
    job.state === 'done' ? toast(t('started')) : toast(t('failed', job.message), true);
}

async function wallpaperPath(path) {
    const res = await call('POST', '/wallpaper', { path });
    res.ok ? toast(t('done')) : toast(errorText(res), true);
}

async function downloadPath(path, name) {
    const res = await call('GET', '/fs/file?path=' + q(path));
    if (!res.ok) return toast(errorText(res), true);
    // Download attribute keeps the browser from opening the file on this origin
    const url = URL.createObjectURL(res.data);
    const a = el('a', { href: url, download: name });
    document.body.append(a);
    a.click();
    a.remove();
    setTimeout(() => URL.revokeObjectURL(url), 10000);
}

async function renamePath(path, name) {
    const to = prompt(t('newName'), name);
    if (!to || to === name || to.includes('/')) return;
    const res = await call('POST', '/fs/move', { from: path, to: join(parent(path), to) });
    res.ok ? loadFiles() : toast(errorText(res), true);
}

async function deletePath(path, entry) {
    if (!confirm(t('confirmDelete', entry.name))) return;
    const res = await call('DELETE', '/fs?path=' + q(path) + (entry.dir ? '&recursive=1' : ''));
    res.ok ? loadFiles() : toast(errorText(res), true);
}

$('fs-up').onclick = () => loadFiles(parent(cwd));
$('fs-mkdir').onclick = async () => {
    const name = prompt(t('folderName'));
    if (!name || name.includes('/')) return;
    const res = await call('POST', '/fs/mkdir', { path: join(cwd, name) });
    res.ok ? loadFiles() : toast(errorText(res), true);
};

$('fs-upload').onchange = async (ev) => {
    const files = [...ev.target.files];
    ev.target.value = '';
    const bar = $('fs-progress');
    bar.hidden = false;
    for (const file of files) {
        toast(t('uploading', file.name));
        const res = await Lilka.upload('PUT', '/fs/file?overwrite=1&path=' + q(join(cwd, file.name)), file, (p) => {
            bar.firstChild.style.width = Math.round(p * 100) + '%';
        });
        if (!res.ok) toast(res.data ? errorText(res) : t('failed', res.status), true);
    }
    bar.hidden = true;
    bar.firstChild.style.width = '0';
    loadFiles();
};

//============================================================================
// Text editor
//============================================================================

let editorPath = null; // null when the editor is closed
let editorOriginal = '';

const editorDirty = () => editorPath !== null && $('ed-text').value !== editorOriginal;

// Closes the editor. False if the user wants to keep unsaved changes
function leaveEditor() {
    if (editorDirty() && !confirm(t('confirmDiscard'))) return false;
    editorPath = null;
    return true;
}

function updateEditorState() {
    $('ed-state').textContent = editorDirty() ? t('unsaved') : '';
}

// Line numbers in the gutter. With wrapping a long line takes several rows, so its number is followed
// by blank rows. How many comes from laying the lines out in a hidden copy as wide as the textarea
let linesFrame = 0;
function updateLines() {
    cancelAnimationFrame(linesFrame);
    linesFrame = requestAnimationFrame(drawLines);
}

function drawLines() {
    const ta = $('ed-text');
    if (!ta.clientWidth) return; // Editor hidden, nothing to lay out
    const lines = ta.value.split('\n');
    let rows = lines.map(() => 1);
    if (ta.wrap === 'soft') {
        const style = getComputedStyle(ta);
        const box = $('ed-measure');
        box.style.width = ta.clientWidth - parseFloat(style.paddingLeft) - parseFloat(style.paddingRight) + 'px';
        const copy = document.createDocumentFragment();
        for (const line of lines) copy.append(el('div', {}, line || ' '));
        box.replaceChildren(copy);
        const lineHeight = parseFloat(style.lineHeight);
        rows = [...box.children].map((d) => Math.max(1, Math.round(d.getBoundingClientRect().height / lineHeight)));
        box.replaceChildren();
    }
    $('ed-lines').textContent = rows.map((r, i) => i + 1 + '\n'.repeat(r - 1)).join('\n');
    $('ed-lines').scrollTop = ta.scrollTop;
}

function updateStatus() {
    const ta = $('ed-text');
    const before = ta.value.slice(0, ta.selectionStart).split('\n');
    const size = Lilka.formatSize(new Blob([ta.value]).size); // UTF-8 bytes, as stored on the card
    const lines = ta.value.split('\n').length;
    $('ed-status').textContent = t('edStatus', before.length, before[before.length - 1].length + 1, lines, size);
}

// Wrapping is remembered per extension; prose wraps by default, code doesn't
const wrapKey = (path) => 'lilka.wrap.' + (/\.([^./]+)$/.exec(path) || ['', ''])[1].toLowerCase();
function wrapPreference(path) {
    try {
        const saved = localStorage.getItem(wrapKey(path));
        if (saved !== null) return saved === '1';
    } catch (e) {
        // No storage: use the default
    }
    return /\.(txt|md)$/i.test(path);
}

function setWrap(on) {
    $('ed-text').wrap = on ? 'soft' : 'off';
    $('ed-box').classList.toggle('wrap', on);
    $('ed-wrap').classList.toggle('active', on);
    $('ed-wrap').setAttribute('aria-pressed', String(on));
    updateLines();
}

// Types text at the cursor. execCommand keeps the browser's undo history
function insertText(ta, text) {
    if (!document.execCommand('insertText', false, text)) ta.setRangeText(text, ta.selectionStart, ta.selectionEnd, 'end');
}

// Removes one indent level (4 spaces or a tab) from the cursor's line
function outdent(ta) {
    const pos = ta.selectionStart;
    const lineStart = ta.value.lastIndexOf('\n', pos - 1) + 1;
    const m = /^( {1,4}|\t)/.exec(ta.value.slice(lineStart));
    if (!m) return;
    const n = m[0].length;
    ta.setSelectionRange(lineStart, lineStart + n);
    if (!document.execCommand('delete')) ta.setRangeText('', lineStart, lineStart + n, 'end');
    const caret = Math.max(lineStart, pos - n);
    ta.setSelectionRange(caret, caret);
}

async function editPath(path) {
    const res = await call('GET', '/fs/file?path=' + q(path));
    if (!res.ok) return toast(errorText(res), true);
    const text = await res.data.text();
    editorPath = path;
    editorOriginal = text;
    $('ed-path').textContent = path;
    $('ed-text').value = text;
    setWrap(wrapPreference(path));
    updateEditorState();
    updateLines();
    showSection('editor');
    $('ed-text').focus();
    $('ed-text').setSelectionRange(0, 0);
    $('ed-text').scrollTop = 0;
    updateStatus();
}

async function saveEditor() {
    if (editorPath === null || $('ed-save').disabled) return;
    const text = $('ed-text').value;
    if (/\.json$/i.test(editorPath)) {
        try {
            JSON.parse(text);
        } catch (e) {
            return toast(t('badJson', e.message), true);
        }
    }
    $('ed-save').disabled = true;
    const blob = new Blob([text], { type: 'text/plain' });
    const res = await Lilka.upload('PUT', '/fs/file?overwrite=1&path=' + q(editorPath), blob);
    $('ed-save').disabled = false;
    if (res.status === 401) {
        Lilka.setToken('');
        return showPairing();
    }
    if (!res.ok) return toast(res.data ? errorText(res) : t('failed', res.status), true);
    editorOriginal = text;
    updateEditorState();
    toast(t('saved'));
}

$('ed-back').onclick = () => leaveEditor() && showSection('files');
$('ed-save').onclick = saveEditor;
$('ed-wrap').onclick = () => {
    const on = $('ed-text').wrap !== 'soft';
    setWrap(on);
    try {
        localStorage.setItem(wrapKey(editorPath), on ? '1' : '0');
    } catch (e) {
        // Not remembered, still applies now
    }
};
$('ed-text').addEventListener('input', () => (updateEditorState(), updateLines(), updateStatus()));
for (const type of ['keyup', 'click', 'select']) $('ed-text').addEventListener(type, updateStatus);
// Width changes rewrap the text (window resize, the textarea's scrollbar appearing)
new ResizeObserver(updateLines).observe($('ed-text'));
$('ed-text').addEventListener('scroll', () => ($('ed-lines').scrollTop = $('ed-text').scrollTop));
$('ed-text').addEventListener('keydown', (ev) => {
    const ta = ev.target;
    const plain = !ev.ctrlKey && !ev.metaKey && !ev.altKey;
    if ((ev.ctrlKey || ev.metaKey) && ev.key.toLowerCase() === 's') {
        ev.preventDefault();
        saveEditor();
    } else if (ev.key === 'Tab' && plain) {
        // Indent instead of leaving the field
        ev.preventDefault();
        ev.shiftKey ? outdent(ta) : insertText(ta, '    ');
    } else if (ev.key === 'Enter' && plain && !ev.shiftKey && !ev.isComposing) {
        // New line keeps the current line's indent
        const lineStart = ta.value.lastIndexOf('\n', ta.selectionStart - 1) + 1;
        const indent = /^[ \t]*/.exec(ta.value.slice(lineStart, ta.selectionStart))[0];
        if (!indent) return;
        ev.preventDefault();
        insertText(ta, '\n' + indent);
    }
});
window.addEventListener('beforeunload', (ev) => {
    if (editorDirty()) ev.preventDefault();
});

//============================================================================
// Apps
//============================================================================

// Catalog listings, to find updates. Fetched once; missing without internet, then updates just aren't shown
const listings = {};
async function catalogListing(kind) {
    if (!(kind in listings)) {
        try {
            const r = await fetch('https://catalog.lilka.dev/' + kind + '/listing.json', { cache: 'no-store' });
            listings[kind] = r.ok ? (await r.json()).items || [] : [];
        } catch (e) {
            listings[kind] = [];
        }
    }
    return listings[kind];
}

async function findUpdates(apps) {
    const [appsListing, wallpapersListing] = await Promise.all([catalogListing('apps'), catalogListing('wallpapers')]);
    const byKind = { apps: appsListing, wallpapers: wallpapersListing };
    const updates = new Map();
    for (const app of apps) {
        const item = (byKind[app.kind] || []).find((i) => i.path === app.id);
        const version = Lilka.availableUpdate(app, item);
        if (version) updates.set(app.kind + '/' + app.id, version);
    }
    return updates;
}

async function updateApps(apps) {
    for (const app of apps) {
        toast(t('updating', app.name || app.id));
        const res = await call('POST', '/apps/install', { kind: app.kind, id: app.id });
        if (!res.ok) return toast(errorText(res), true);
        const job = await Lilka.waitJob(res.data.job);
        if (job.state !== 'done') return toast(t('failed', job.message), true);
    }
    toast(t('updated'));
    loadApps();
}

async function loadApps() {
    const res = await call('GET', '/apps');
    if (!res.ok) return res.status !== 401 && toast(errorText(res), true);
    $('wallpaper-current').textContent = res.data.wallpaper || '—';
    const updates = await findUpdates(res.data.apps);
    const outdated = res.data.apps.filter((a) => updates.has(a.kind + '/' + a.id));
    $('update-all').hidden = outdated.length < 1;
    $('update-all').textContent = t('updateAll', outdated.length);
    $('update-all').onclick = () => updateApps(outdated);
    const list = $('app-list');
    list.replaceChildren();
    if (!res.data.apps.length) list.append(el('li', { class: 'empty' }, t('noApps')));
    for (const app of res.data.apps) {
        const actions = el('span', { class: 'actions' });
        const newer = updates.get(app.kind + '/' + app.id);
        if (newer) actions.append(el('button', { class: 'btn small primary', onclick: () => updateApps([app]) }, '⬆ ' + t('update', newer)));
        if (app.kind === 'apps') actions.append(el('button', { class: 'btn small', onclick: () => runApp(app) }, t('run')));
        if (app.kind === 'wallpapers') {
            actions.append(el('button', { class: 'btn small', onclick: () => wallpaperApp(app) }, t('setWallpaper')));
        }
        actions.append(el('button', { class: 'btn small danger', onclick: () => removeApp(app) }, t('remove')));
        list.append(el('li', {},
            el('span', { class: 'name' }, el('b', {}, app.name || app.id), ' ',
                el('span', { class: 'muted' }, (app.version ? 'v' + app.version + ' · ' : '') + (app.short_description || ''))),
            el('span', { class: 'tag' }, app.kind === 'apps' ? app.type : t('kindWallpapers')),
            actions));
    }
}

async function runApp(app) {
    const res = await call('POST', '/apps/' + app.kind + '/' + q(app.id) + '/run');
    if (!res.ok) return toast(errorText(res), true);
    const job = await Lilka.waitJob(res.data.job);
    job.state === 'done' ? toast(t('started')) : toast(t('failed', job.message), true);
}

async function wallpaperApp(app) {
    const res = await call('POST', '/wallpaper', { kind: app.kind, id: app.id });
    res.ok ? (toast(t('done')), loadApps()) : toast(errorText(res), true);
}

async function removeApp(app) {
    if (!confirm(t('confirmRemove', app.name || app.id))) return;
    const res = await call('DELETE', '/apps/' + app.kind + '/' + q(app.id));
    res.ok ? loadApps() : toast(errorText(res), true);
}

$('install-btn').onclick = async () => {
    const id = $('install-id').value.trim();
    if (!id) return;
    const res = await call('POST', '/apps/install', { kind: $('install-kind').value, id });
    if (!res.ok) return toast(errorText(res), true);
    toast(t('installing'));
    const job = await Lilka.waitJob(res.data.job);
    job.state === 'done' ? (toast(t('done')), loadApps()) : toast(t('failed', job.message), true);
};

$('wallpaper-clear').onclick = async () => {
    const res = await call('DELETE', '/wallpaper');
    res.ok ? loadApps() : toast(errorText(res), true);
};

//============================================================================
// Device
//============================================================================

async function loadDevice() {
    const [sys, clients] = await Promise.all([call('GET', '/system'), call('GET', '/auth/clients')]);
    if (sys.ok) {
        const s = sys.data;
        const rows = [
            ['model', s.model], ['version', s.keira], ['ip', s.ip],
            ['uptime', Math.floor(s.uptime / 3600) + 'h ' + Math.floor((s.uptime % 3600) / 60) + 'm'],
            ['memory', Lilka.formatSize(s.heap_free) + ' + PSRAM ' + Lilka.formatSize(s.psram_free)],
            ['sd', s.sd ? Lilka.formatSize(s.sd.used) + ' / ' + Lilka.formatSize(s.sd.total) : '—'],
            ['app', s.top_app],
        ];
        $('sys').replaceChildren(...rows.flatMap(([k, v]) => [el('dt', {}, t(k)), el('dd', {}, String(v))]));
    }
    if (clients.ok) {
        const list = $('clients');
        list.replaceChildren();
        for (const c of clients.data.clients) {
            const remove = c.current ? el('span', { class: 'tag' }, t('thisBrowser'))
                : el('button', { class: 'btn small danger', onclick: () => removeClient(c) }, t('remove'));
            list.append(el('li', {}, el('span', { class: 'name' }, c.name), remove));
        }
    }
}

async function removeClient(c) {
    if (!confirm(t('confirmRemove', c.name))) return;
    const res = await call('DELETE', '/auth/clients/' + q(c.id));
    res.ok ? loadDevice() : toast(errorText(res), true);
}

$('reboot').onclick = async () => {
    if (!confirm(t('confirmReboot'))) return;
    const res = await call('POST', '/system/reboot');
    res.ok ? toast(t('done')) : toast(errorText(res), true);
};

$('unpair').onclick = async () => {
    await call('DELETE', '/auth/me');
    Lilka.setToken('');
    showPairing();
};

$('fw-file').onchange = async (ev) => {
    const file = ev.target.files[0];
    ev.target.value = '';
    if (!file || !confirm(t('confirmFirmware', file.name))) return;
    const bar = $('fw-progress');
    bar.hidden = false;
    const res = await Lilka.upload('POST', '/system/firmware', file, (p) => (bar.firstChild.style.width = Math.round(p * 100) + '%'));
    bar.hidden = true;
    res.ok ? toast(t('restarting')) : toast(res.data ? errorText(res) : t('failed', res.status), true);
};

//============================================================================
// Start
//============================================================================

for (const node of document.querySelectorAll('[data-t]')) node.textContent = t(node.dataset.t);
document.documentElement.lang = LANG;
setIcon($('fs-up'), 'up', t('up').replace(/^\S+\s/, ''));
setIcon($('fs-mkdir'), 'folderPlus', t('newFolder'));
setIcon($('fs-upload-btn'), 'upload', t('upload'));
setIcon($('ed-wrap'), 'wrap', t('wrap'));

(async () => {
    $('catalog-link').href = 'https://catalog.lilka.dev/#lilka=' + location.host;
    try {
        const info = (await Lilka.api('GET', '/info')).data;
        $('dev-name').textContent = info.name;
        $('dev-ver').textContent = info.keira;
        document.title = info.name + ' · Lilka';
    } catch (e) {
        // Shown as "Lilka"
    }
    if (!Lilka.getToken()) return showPairing();
    const me = await Lilka.api('GET', '/auth/me');
    if (me.ok) showSection('files');
    else {
        Lilka.setToken('');
        showPairing();
    }
})();
