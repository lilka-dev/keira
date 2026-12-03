# Keira web API v1

The web service (Settings → Services → Web) serves three things on port 80:

- `/` — a small panel that works without internet: files (with a text editor for .txt, .lua, .md, .json and .version), installed catalog items, device info, firmware update
- `/bridge` — a popup page that lets `https://catalog.lilka.dev` control this Lilka (see [Bridge](#bridge))
- `/api/v1/*` — the JSON API below

## Security model

- **Pairing on the device.** A client asks for access and gets a random combo of 4 buttons
  (↑ ↓ ← → A C D). The user opens *Settings → Services → Web → Web access* on Lilka and presses that
  combo. Only the request with that combo is approved, so a request racing in from another device can't
  be approved by mistake. Three wrong combos close pairing for a minute.
- **Tokens.** An approved client gets a token once. Lilka keeps only its SHA-256 in NVS, up to 8 clients.
  Every API call needs `Authorization: Bearer <token>`, except `GET /api/v1/info` and pairing.
  Paired clients are listed and removed in *Web access* (START) or with the API.
- **Guard on every request.**
  - `Host` must be the device IP, `<hostname>.local`, `<hostname>` or `localhost`, otherwise `421` (stops DNS rebinding).
  - A non-GET request with an `Origin` header must come from the device's own pages, otherwise `403` (stops CSRF).
  - 10 bad tokens in a minute from one IP block it for a minute (`429`).
- **No CORS.** Browsers reach the API only from the device's own pages. Other sites go through the bridge.
- **Limits.** Plain HTTP on the local network: this protects against other devices, malicious websites and
  DNS rebinding, not against someone sniffing an open WiFi network.

## Errors

Every reply is JSON. Errors look like `{"error": {"code": "not_found", "message": "..."}}`.

## Routes

Paths are relative to `/api/v1`. File paths are canonical: `/sd/...` or `/spiffs/...`; `..` is refused.

### Device and pairing

| Method | Path | Body / query | Reply |
|---|---|---|---|
| GET | `/info` (public) | | `{name, model, keira, api: 1, dev_mode, bridge_origins}` |
| POST | `/pair` (public) | `{client}` | `{request, secret, combo: ["up", "a", ...], expires_in}` |
| GET | `/pair/<request>` (public) | header `X-Pair-Secret` | `{status: pending\|approved\|denied\|expired}`; once approved also `{token, client_id}`, returned only once |
| GET | `/auth/me` | | `{id, name, created, last_seen}` |
| DELETE | `/auth/me` | | unpairs this client |
| GET | `/auth/clients` | | `{clients: [{id, name, created, last_seen, current}]}` |
| DELETE | `/auth/clients/<id>` | | |
| GET | `/system` | | `{name, ip, keira, model, uptime, heap_free, psram_free, top_app, sd: {total, used} \| null}` |
| POST | `/system/reboot` | | |
| POST | `/system/firmware` | raw `firmware.bin` | OTA update, Lilka restarts |

### Files

| Method | Path | Body / query | Reply |
|---|---|---|---|
| GET | `/fs/list` | `?path=` (`/` lists the roots) | `{path, entries: [{name, dir, size, mtime}]}` |
| GET | `/fs/file` | `?path=[&download=1]`, supports `Range` | file; only images, audio and plain text get their own type, the rest is `application/octet-stream` |
| PUT | `/fs/file` | `?path=[&overwrite=1]`, raw body | written to `<path>.part`, then renamed |
| POST | `/fs/mkdir` | `{path}` | |
| POST | `/fs/move` | `{from, to}` | |
| POST | `/fs/copy` | `{from, to}` | files only |
| DELETE | `/fs` | `?path=[&recursive=1]` | `/sd` and `/spiffs` can't be deleted |

### Running, catalog items, wallpaper

| Method | Path | Body | Reply |
|---|---|---|---|
| POST | `/run` | `{path}` | `202 {job}`: opens the file with the app the file manager would use |
| POST | `/system/multiboot` | `{path}` | same, `.bin` only |
| GET | `/apps` | | `{apps: [{kind, id, name, short_description, author, type, path, installed, version, installed_at}], wallpaper}` |
| POST | `/apps/install` | `{kind: apps\|wallpapers, id}` | `202 {job}`: Lilka downloads the item from catalog.lilka.dev itself |
| POST | `/apps/<kind>/<id>/run` | | `202 {job}` |
| DELETE | `/apps/<kind>/<id>` | | |
| POST | `/wallpaper` | `{kind: "wallpapers", id}` or `{path}` | catalog wallpapers and images only; apps are refused with `not_wallpaper` |
| DELETE | `/wallpaper` | | back to the default |
| GET | `/jobs/<id>` | | `{id, type, state: queued\|running\|done\|failed, progress, message}` |

### Updates

Lilka records the version it installed (`latest` from the item's `versions.json`) next to the cached
manifest, and `GET /apps` returns it as `version` (`null` for items installed by older firmware) with
`installed_at`. Clients compare it with `version` in the catalog's `listing.json` (1.10 > 1.9 > 1.9-beta);
for items without a recorded version, an item changed in the catalog after `installed_at` counts as an
update. An update is `POST /apps/install` again. Updating the wallpaper in use also refreshes its copy
on the home screen. LilCatalog on the device does the same check under *Оновлення*.

### Launching

Apps can't be started safely from another task, so `run` puts the app in a launch slot
(`AppManager::requestLaunch`) and the app on screen starts it on its next frame. If it doesn't within
10 seconds, the job fails with `busy`.

## Bridge

An https page can't call `http://lilka.local` (mixed content), but it can open a Lilka page in a popup and
talk to it with `postMessage`. `/bridge` runs on the device's origin, keeps the token in its own
`localStorage` and makes the API calls. The site never sees the token.

The bridge accepts messages only from the window that opened it, and only from `bridge_origins`
(`https://catalog.lilka.dev`; with *Developer mode* on also `http://localhost:8000`, `:5173` and
`127.0.0.1` on the same ports). Firmware updates and the paired client list are refused through the
bridge: only the panel on the device's own origin can do those.

| Direction | Message |
|---|---|
| bridge → site | `{type: 'lilka:ready'}` once loaded |
| site → bridge | `{type: 'lilka:connect'}` |
| bridge → site | `{type: 'lilka:hello', v: 1, device: {name, model, keira, api}, paired}` |
| site → bridge | `{type: 'lilka:pair', client}` |
| bridge → site | `{type: 'lilka:pair-combo', combo, expires_in}`, then `{type: 'lilka:paired'}` or `{type: 'lilka:pair-failed', reason}` |
| site → bridge | `{type: 'lilka:req', id, method, path: '/api/v1/...', body}` (body: object, `Blob` or `ArrayBuffer`) |
| bridge → site | `{type: 'lilka:res', id, status, data}` (data: JSON or `Blob`) |
| site → bridge | `{type: 'lilka:unpair'}` → `{type: 'lilka:unpaired'}` |

## Discovery

mDNS announces `_lilka._tcp` on port 80 with TXT `api=1`, `ver=<keira version>`, `name=<hostname>`.
*Web access* on the device shows `http://<hostname>.local`, the IP, and a QR code that opens
`https://catalog.lilka.dev/#lilka=<ip>`.

## Testing

`tools/webapi_smoke.py` pairs (prints the combo to press) and checks every route and the failure cases:

```sh
python3 tools/webapi_smoke.py all --host lilka.local
```
