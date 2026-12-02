// Shared by the panel (/) and the bridge (/bridge). Both run on this device's origin,
// so they share the token in localStorage: pairing once covers both.
'use strict';

const Lilka = (() => {
    const TOKEN_KEY = 'lilka.token';
    const KEYS = { up: '↑', down: '↓', left: '←', right: '→', a: 'A', c: 'C', d: 'D' };

    function getToken() {
        try {
            return localStorage.getItem(TOKEN_KEY) || '';
        } catch (e) {
            return '';
        }
    }

    function setToken(token) {
        try {
            if (token) localStorage.setItem(TOKEN_KEY, token);
            else localStorage.removeItem(TOKEN_KEY);
        } catch (e) {
            // Private mode: pairing lasts until the page closes
        }
    }

    function authHeaders() {
        const token = getToken();
        return token ? { Authorization: 'Bearer ' + token } : {};
    }

    // Calls /api/v1<path>. body: object (JSON), Blob/ArrayBuffer (raw) or nothing.
    // Resolves to {status, ok, data}, data is parsed JSON or a Blob
    async function api(method, path, body) {
        const headers = authHeaders();
        let data;
        if (body instanceof Blob || body instanceof ArrayBuffer) {
            data = body;
            headers['Content-Type'] = 'application/octet-stream';
        } else if (body !== undefined && body !== null) {
            data = JSON.stringify(body);
            headers['Content-Type'] = 'application/json';
        }
        const res = await fetch('/api/v1' + path, { method, headers, body: data, cache: 'no-store' });
        const type = res.headers.get('Content-Type') || '';
        const payload = type.startsWith('application/json') ? await res.json() : await res.blob();
        return { status: res.status, ok: res.ok, data: payload };
    }

    // Upload with progress (fetch has none). Resolves to {status, ok, data}
    function upload(method, path, blob, onProgress) {
        return new Promise((resolve) => {
            const xhr = new XMLHttpRequest();
            xhr.open(method, '/api/v1' + path);
            const headers = authHeaders();
            for (const k in headers) xhr.setRequestHeader(k, headers[k]);
            xhr.setRequestHeader('Content-Type', 'application/octet-stream');
            xhr.upload.onprogress = (e) => e.lengthComputable && onProgress && onProgress(e.loaded / e.total);
            xhr.onload = () => {
                let data = null;
                try {
                    data = JSON.parse(xhr.responseText);
                } catch (e) {
                    data = null;
                }
                resolve({ status: xhr.status, ok: xhr.status >= 200 && xhr.status < 300, data });
            };
            xhr.onerror = () => resolve({ status: 0, ok: false, data: null });
            xhr.send(blob);
        });
    }

    function clientName() {
        const ua = navigator.userAgent;
        const browser = /Edg\//.test(ua) ? 'Edge' : /Firefox\//.test(ua) ? 'Firefox' : /Chrome\//.test(ua) ? 'Chrome'
            : /Safari\//.test(ua) ? 'Safari' : 'Browser';
        const os = /Android/.test(ua) ? 'Android' : /iPhone|iPad/.test(ua) ? 'iOS' : /Windows/.test(ua) ? 'Windows'
            : /Mac OS/.test(ua) ? 'macOS' : /Linux/.test(ua) ? 'Linux' : '';
        return os ? browser + ' on ' + os : browser;
    }

    // Renders a combo as key caps
    function comboElement(combo) {
        const box = document.createElement('div');
        box.className = 'combo';
        for (const k of combo) {
            const key = document.createElement('span');
            key.className = 'key';
            key.textContent = KEYS[k] || k;
            box.appendChild(key);
        }
        return box;
    }

    const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

    // Asks for access. onCombo(combo, seconds) is called once the combo is known.
    // Resolves to 'approved' (token saved), 'denied', 'expired' or an error code
    async function pair(client, onCombo) {
        const res = await api('POST', '/pair', { client: client || clientName() });
        if (!res.ok) return (res.data && res.data.error && res.data.error.code) || 'error';
        const ticket = res.data;
        onCombo(ticket.combo, ticket.expires_in);
        const deadline = Date.now() + ticket.expires_in * 1000 + 3000;
        while (Date.now() < deadline) {
            await sleep(1000);
            let r;
            try {
                r = await fetch('/api/v1/pair/' + ticket.request, {
                    headers: { 'X-Pair-Secret': ticket.secret },
                    cache: 'no-store',
                });
            } catch (e) {
                continue; // WiFi hiccup, keep trying until the deadline
            }
            const result = await r.json();
            // Token goes straight to storage on this origin, it isn't handed to anyone
            if (result.status === 'approved') setToken(result.token);
            if (result.status !== 'pending') return result.status;
        }
        return 'expired';
    }

    // Waits for a background job. onProgress(job) gets every update
    async function waitJob(id, onProgress) {
        for (;;) {
            const res = await api('GET', '/jobs/' + id);
            if (!res.ok) return { state: 'failed', message: 'job lost' };
            if (onProgress) onProgress(res.data);
            if (res.data.state === 'done' || res.data.state === 'failed') return res.data;
            await sleep(700);
        }
    }

    function formatSize(n) {
        if (n === undefined || n === null) return '';
        const units = ['B', 'KB', 'MB', 'GB'];
        let i = 0;
        while (n >= 1024 && i < units.length - 1) {
            n /= 1024;
            i++;
        }
        return (i ? n.toFixed(1) : n) + ' ' + units[i];
    }

    // Same rules as the catalog API: 1.10 > 1.9 > 1.9-beta, "v" and "+build" ignored.
    // Null when either side isn't a dotted version
    function compareVersions(a, b) {
        const parse = (v) => {
            const m = /^v?(\d+(?:\.\d+)*)(?:-([0-9A-Za-z.-]+))?(?:\+[0-9A-Za-z.-]+)?$/i.exec(String(v || ''));
            return m ? { n: m[1].split('.').map(Number), pre: m[2] ? m[2].split('.') : null } : null;
        };
        const x = parse(a);
        const y = parse(b);
        if (!x || !y) return null;
        for (let i = 0; i < Math.max(x.n.length, y.n.length); i++) {
            const d = (x.n[i] || 0) - (y.n[i] || 0);
            if (d) return Math.sign(d);
        }
        if (!x.pre || !y.pre) return !x.pre && !y.pre ? 0 : x.pre ? -1 : 1;
        for (let i = 0; i < Math.max(x.pre.length, y.pre.length); i++) {
            const p = x.pre[i];
            const q = y.pre[i];
            if (p === undefined) return -1;
            if (q === undefined) return 1;
            const pn = /^\d+$/.test(p);
            const qn = /^\d+$/.test(q);
            if (pn && qn && Number(p) !== Number(q)) return Math.sign(Number(p) - Number(q));
            if (pn !== qn) return pn ? -1 : 1;
            if (p !== q) return p < q ? -1 : 1;
        }
        return 0;
    }

    // Newer catalog version for an installed item (from GET /apps), or '' if none or unknown.
    // item is its entry in the catalog's listing.json
    function availableUpdate(app, item) {
        if (!item || !item.version) return '';
        if (app.version) {
            const c = compareVersions(item.version, app.version);
            return (c === null ? item.version !== app.version : c > 0) ? item.version : '';
        }
        // Installed before Lilka recorded versions: newer if the catalog changed after the install.
        // The margin covers the SD card clock being in local time
        const updated = Date.parse(String(item.updated || '').replace(' ', 'T') + 'Z') / 1000;
        return app.installed_at && updated > app.installed_at + 6 * 3600 ? item.version : '';
    }

    return {
        api, upload, pair, waitJob, getToken, setToken, clientName, comboElement, formatSize, sleep,
        compareVersions, availableUpdate,
    };
})();
