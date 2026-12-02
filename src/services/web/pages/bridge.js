// Bridge between an allowed site (catalog.lilka.dev) and this Lilka.
//
// An https page can't call http://lilka.local (mixed content), but it can open this page in a popup
// and talk to it with postMessage. This page runs on the device's origin, keeps the token in its own
// localStorage and makes the API calls. The site never sees the token.
//
// Protocol (all messages are objects with a "type"):
//   site -> bridge  {type:'lilka:connect'}
//   bridge -> site  {type:'lilka:hello', v:1, device:{name, model, keira, api}, paired}
//   site -> bridge  {type:'lilka:pair', client}
//   bridge -> site  {type:'lilka:pair-combo', combo:[...], expires_in}, then
//                   {type:'lilka:paired'} or {type:'lilka:pair-failed', reason}
//   site -> bridge  {type:'lilka:req', id, method, path:'/api/v1/...', body}  (body: object, Blob or ArrayBuffer)
//   bridge -> site  {type:'lilka:res', id, status, data}                       (data: JSON or Blob)
//   site -> bridge  {type:'lilka:unpair'}
'use strict';

const STRINGS = {
    en: {
        title: 'Bridge', waiting: 'Waiting for the site that opened this window…',
        noOpener: 'Open this page from catalog.lilka.dev: it connects the site to this Lilka.',
        connected: 'Connected to {0}', pairStep1: 'On Lilka open Settings → Services → Web → Web access, then press:',
        keepOpen: 'Keep this window open while you use the site. Closing it ends the connection.',
        unpair: 'Unpair this browser', activity: 'Activity', paired: 'paired', notPaired: 'not paired',
        blocked: 'blocked: only Lilka\'s own panel can do this',
    },
    uk: {
        title: 'Міст', waiting: 'Чекаю на сайт, який відкрив це вікно…',
        noOpener: "Відкрийте цю сторінку з catalog.lilka.dev: вона з'єднує сайт з цією Лілкою.",
        connected: "З'єднано з {0}", pairStep1: 'На Лілці відкрийте Налаштування → Сервіси → Веб → Веб-доступ і натисніть:',
        keepOpen: "Не закривайте це вікно, поки користуєтесь сайтом. Закриття розриває з'єднання.",
        unpair: 'Відключити цей браузер', activity: 'Дії', paired: 'підключено', notPaired: 'не підключено',
        blocked: 'заблоковано: це можна лише з панелі самої Лілки',
    },
};
const LANG = (navigator.language || '').startsWith('uk') ? 'uk' : 'en';
const t = (key, ...args) => (STRINGS[LANG][key] || STRINGS.en[key] || key).replace(/\{(\d)\}/g, (_, i) => args[i]);
const $ = (id) => document.getElementById(id);

// Things only the device's own panel may do: replacing firmware and managing who has access
const PANEL_ONLY = [/^\/api\/v1\/system\/firmware$/, /^\/api\/v1\/auth\/clients/];
const METHODS = ['GET', 'POST', 'PUT', 'DELETE'];

let info = null;
let peerOrigin = null;
let pairing = false;

function log(text) {
    const li = document.createElement('li');
    li.textContent = new Date().toLocaleTimeString() + '  ' + text;
    $('log').prepend(li);
    while ($('log').children.length > 30) $('log').lastChild.remove();
}

function send(msg) {
    // Always to the exact origin that talked to us, never '*'
    if (window.opener && peerOrigin) window.opener.postMessage(msg, peerOrigin);
}

async function isPaired() {
    if (!Lilka.getToken()) return false;
    const me = await Lilka.api('GET', '/auth/me');
    if (me.status === 401) Lilka.setToken('');
    return me.ok;
}

async function showState() {
    const paired = await isPaired();
    $('state').textContent = t('connected', peerOrigin) + ' · ' + t(paired ? 'paired' : 'notPaired');
    $('unpair').hidden = !paired;
    return paired;
}

async function handleRequest(msg) {
    const path = typeof msg.path === 'string' ? msg.path.split('?')[0] : '';
    const method = String(msg.method || 'GET').toUpperCase();
    if (!path.startsWith('/api/v1/') || path.includes('..') || !METHODS.includes(method)) {
        send({ type: 'lilka:res', id: msg.id, status: 400, data: { error: { code: 'bad_request' } } });
        return;
    }
    if (PANEL_ONLY.some((re) => re.test(path))) {
        log(method + ' ' + path + ' — ' + t('blocked'));
        send({ type: 'lilka:res', id: msg.id, status: 403, data: { error: { code: 'panel_only' } } });
        return;
    }
    log(method + ' ' + path);
    try {
        const res = await Lilka.api(method, msg.path.substring('/api/v1'.length), msg.body);
        if (res.status === 401) {
            Lilka.setToken('');
            showState();
        }
        send({ type: 'lilka:res', id: msg.id, status: res.status, data: res.data });
    } catch (e) {
        send({ type: 'lilka:res', id: msg.id, status: 0, data: { error: { code: 'network', message: String(e) } } });
    }
}

async function handlePair(msg) {
    if (pairing) return;
    pairing = true;
    log('pair');
    const host = (() => {
        try {
            return new URL(peerOrigin).host;
        } catch (e) {
            return 'site';
        }
    })();
    const client = (typeof msg.client === 'string' && msg.client) || Lilka.clientName() + ' via ' + host;
    const result = await Lilka.pair(client.substring(0, 32), (combo, seconds) => {
        $('pair-box').hidden = false;
        $('pair-combo').replaceChildren(Lilka.comboElement(combo));
        send({ type: 'lilka:pair-combo', combo, expires_in: seconds });
    });
    $('pair-box').hidden = true;
    pairing = false;
    if (result === 'approved') send({ type: 'lilka:paired' });
    else send({ type: 'lilka:pair-failed', reason: result });
    showState();
}

window.addEventListener('message', async (ev) => {
    // Only the window that opened us, and only from an allowed site
    if (!info || ev.source !== window.opener || !info.bridge_origins.includes(ev.origin)) return;
    const msg = ev.data;
    if (!msg || typeof msg !== 'object' || typeof msg.type !== 'string') return;
    if (peerOrigin && peerOrigin !== ev.origin) return;

    if (!peerOrigin) {
        peerOrigin = ev.origin;
        log(t('connected', peerOrigin));
    }

    switch (msg.type) {
        case 'lilka:connect':
            send({
                type: 'lilka:hello',
                v: 1,
                device: { name: info.name, model: info.model, keira: info.keira, api: info.api },
                paired: await showState(),
            });
            break;
        case 'lilka:pair':
            handlePair(msg);
            break;
        case 'lilka:req':
            handleRequest(msg);
            break;
        case 'lilka:unpair':
            await Lilka.api('DELETE', '/auth/me');
            Lilka.setToken('');
            log('unpair');
            send({ type: 'lilka:unpaired' });
            showState();
            break;
    }
});

$('unpair').onclick = async () => {
    await Lilka.api('DELETE', '/auth/me');
    Lilka.setToken('');
    send({ type: 'lilka:unpaired' });
    showState();
};

for (const node of document.querySelectorAll('[data-t]')) node.textContent = t(node.dataset.t);
document.documentElement.lang = LANG;

(async () => {
    info = (await Lilka.api('GET', '/info')).data;
    $('dev-name').textContent = info.name;
    $('dev-ver').textContent = info.keira;
    if (!window.opener) {
        $('state').textContent = t('noOpener');
        return;
    }
    // Tell the opener we're ready; it answers with lilka:connect. We don't know its origin yet,
    // so this carries nothing but the fact that the page loaded
    for (const origin of info.bridge_origins) window.opener.postMessage({ type: 'lilka:ready' }, origin);
})();
