#!/usr/bin/env python3
"""Smoke test for Keira web API v1 on a real Lilka.

    python3 tools/webapi_smoke.py pair  --host lilka.local   # pair, prints the combo to press on Lilka
    python3 tools/webapi_smoke.py test  --host lilka.local   # every route + failure cases
    python3 tools/webapi_smoke.py all   --host lilka.local

The token is kept in ~/.cache/keira-webapi-token-<host> between runs.
Only the standard library is used.
"""

import argparse
import http.client
import json
import os
import sys
import time

ARROWS = {"up": "↑", "down": "↓", "left": "←", "right": "→", "a": "A", "c": "C", "d": "D"}


class Api:
    def __init__(self, host, token=None):
        self.host = host
        self.token = token

    def call(self, method, path, body=None, headers=None, raw=None, timeout=30):
        conn = http.client.HTTPConnection(self.host, 80, timeout=timeout)
        h = {"Host": self.host}
        if self.token:
            h["Authorization"] = "Bearer " + self.token
        data = None
        if body is not None:
            data = json.dumps(body).encode()
            h["Content-Type"] = "application/json"
        if raw is not None:
            data = raw
            h["Content-Type"] = "application/octet-stream"
        if headers:
            h.update(headers)
        conn.request(method, path, body=data, headers=h)
        resp = conn.getresponse()
        payload = resp.read()
        conn.close()
        try:
            parsed = json.loads(payload) if payload else None
        except ValueError:
            parsed = payload
        return resp.status, parsed, resp


TOKEN_FILE = None


def token_file(host):
    return TOKEN_FILE or os.path.expanduser(f"~/.cache/keira-webapi-token-{host}")


def pair(host):
    api = Api(host)
    status, data, _ = api.call("POST", "/api/v1/pair", {"client": "webapi_smoke.py"})
    if status != 200:
        sys.exit(f"pair failed: {status} {data}")
    combo = " ".join(ARROWS.get(b, b) for b in data["combo"])
    print(f"\nOn Lilka: Settings > Services > Web > Web access, then press:  {combo}\n", flush=True)
    deadline = time.time() + data["expires_in"]
    while time.time() < deadline:
        status, res, _ = api.call("GET", f"/api/v1/pair/{data['request']}", headers={"X-Pair-Secret": data["secret"]})
        if res["status"] == "approved":
            os.makedirs(os.path.dirname(os.path.abspath(token_file(host))), exist_ok=True)
            with open(token_file(host), "w") as f:
                f.write(res["token"])
            os.chmod(token_file(host), 0o600)
            print("paired as client", res["client_id"])
            return res["token"]
        if res["status"] != "pending":
            sys.exit(f"pairing {res['status']}")
        time.sleep(1)
    sys.exit("pairing timed out")


class Checker:
    def __init__(self):
        self.failed = 0
        self.passed = 0

    def check(self, name, cond, detail=""):
        if cond:
            self.passed += 1
            print(f"  ok   {name}")
        else:
            self.failed += 1
            print(f"  FAIL {name} {detail}")


def wait_job(api, job_id, timeout=120):
    deadline = time.time() + timeout
    while time.time() < deadline:
        _, job, _ = api.call("GET", f"/api/v1/jobs/{job_id}")
        if job["state"] in ("done", "failed"):
            return job
        time.sleep(0.5)
    return {"state": "timeout"}


def test(host, token, lua_app=None, catalog_app=None):
    api = Api(host, token)
    anon = Api(host)
    c = Checker()
    base = "/sd/webapi-smoke"

    print("guard")
    s, d, _ = anon.call("GET", "/api/v1/info")
    c.check("info is public", s == 200 and d["api"] == 1, d)
    s, d, _ = anon.call("GET", "/api/v1/system")
    c.check("no token -> 401", s == 401, s)
    s, d, _ = Api(host, "wrong").call("GET", "/api/v1/system")
    c.check("bad token -> 401", s == 401, s)
    s, d, _ = anon.call("GET", "/api/v1/info", headers={"Host": "evil.example"})
    c.check("foreign Host -> 421", s == 421, s)
    s, d, _ = api.call("POST", "/api/v1/fs/mkdir", {"path": base}, headers={"Origin": "https://evil.example"})
    c.check("foreign Origin -> 403", s == 403, s)
    s, d, _ = api.call("POST", "/api/v1/fs/mkdir", {"path": base}, headers={"Origin": f"http://{host}"})
    c.check("own Origin allowed", s in (200, 409), s)

    print("auth")
    s, d, _ = api.call("GET", "/api/v1/auth/me")
    c.check("auth/me", s == 200 and d["name"], d)
    s, d, _ = api.call("GET", "/api/v1/auth/clients")
    c.check("auth/clients lists current", s == 200 and any(x["current"] for x in d["clients"]), d)
    s, d, _ = api.call("GET", "/api/v1/system")
    c.check("system", s == 200 and "heap_free" in d, d)

    print("files")
    for bad in ("/etc/passwd", "/sd/../spiffs", "relative", "/sd/a\\b"):
        s, d, _ = api.call("GET", "/api/v1/fs/list?path=" + bad)
        c.check(f"bad path {bad!r} -> 400", s == 400, s)
    s, d, _ = api.call("GET", "/api/v1/fs/list?path=/")
    c.check("list roots", s == 200 and any(e["name"] == "sd" for e in d["entries"]), d)
    api.call("DELETE", f"/api/v1/fs?path={base}&recursive=1")
    s, d, _ = api.call("POST", "/api/v1/fs/mkdir", {"path": base})
    c.check("mkdir", s == 200, d)
    blob = bytes(range(256)) * 40
    s, d, _ = api.call("PUT", f"/api/v1/fs/file?path={base}/blob.bin", raw=blob)
    c.check("upload", s == 200 and d["size"] == len(blob), d)
    s, d, _ = api.call("PUT", f"/api/v1/fs/file?path={base}/blob.bin", raw=blob)
    c.check("upload refuses overwrite", s == 409, s)
    s, d, _ = api.call("GET", f"/api/v1/fs/file?path={base}/blob.bin")
    c.check("download matches", s == 200 and d == blob, s)
    s, d, r = api.call("GET", f"/api/v1/fs/file?path={base}/blob.bin", headers={"Range": "bytes=100-199"})
    c.check("range", s == 206 and d == blob[100:200], (s, r.getheader("Content-Range")))
    s, d, _ = api.call("POST", "/api/v1/fs/copy", {"from": f"{base}/blob.bin", "to": f"{base}/copy.bin"})
    c.check("copy", s == 200, d)
    s, d, _ = api.call("POST", "/api/v1/fs/move", {"from": f"{base}/copy.bin", "to": f"{base}/moved.bin"})
    c.check("move", s == 200, d)
    s, d, _ = api.call("GET", f"/api/v1/fs/list?path={base}")
    names = sorted(e["name"] for e in d["entries"]) if s == 200 else []
    c.check("list shows files", names == ["blob.bin", "moved.bin"], names)
    s, d, _ = api.call("DELETE", f"/api/v1/fs?path={base}")
    c.check("non-empty folder needs recursive", s == 409, s)
    s, d, _ = api.call("DELETE", "/api/v1/fs?path=/sd")
    c.check("can't delete /sd", s == 400, s)

    print("run")
    script = b'display.fill_screen(display.color565(0, 80, 0))\ndisplay.set_cursor(20, 120)\ndisplay.print("webapi smoke")\ndisplay.queue_draw()\nutil.sleep(2)\n'
    s, d, _ = api.call("PUT", f"/api/v1/fs/file?path={base}/hello.lua", raw=script)
    s, d, _ = api.call("POST", "/api/v1/run", {"path": f"{base}/hello.lua"})
    c.check("run accepted", s == 202, d)
    if s == 202:
        job = wait_job(api, d["job"], 20)
        c.check("run started", job["state"] == "done", job)
    s, d, _ = api.call("POST", "/api/v1/run", {"path": f"{base}/blob.bin.txt"})
    c.check("run missing file -> 404", s == 404, s)

    if catalog_app:
        print("apps")
        s, d, _ = api.call("POST", "/api/v1/apps/install", {"kind": "apps", "id": catalog_app})
        c.check("install accepted", s == 202, d)
        if s == 202:
            job = wait_job(api, d["job"], 180)
            c.check("install done", job["state"] == "done", job)
        s, d, _ = api.call("GET", "/api/v1/apps")
        ids = [a["id"] for a in d.get("apps", [])] if s == 200 else []
        c.check("installed list has app", catalog_app in ids, ids)
        s, d, _ = api.call("DELETE", f"/api/v1/apps/apps/{catalog_app}")
        c.check("remove app", s == 200, d)

    time.sleep(3)
    s, d, _ = api.call("DELETE", f"/api/v1/fs?path={base}&recursive=1")
    c.check("recursive delete", s == 200, d)

    print(f"\n{c.passed} passed, {c.failed} failed")
    return c.failed == 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["pair", "test", "all"])
    ap.add_argument("--host", default="lilka.local")
    ap.add_argument("--catalog-app", help="catalog app id to install and remove")
    ap.add_argument("--token-file", help="where to keep the token")
    args = ap.parse_args()
    global TOKEN_FILE
    TOKEN_FILE = args.token_file

    token = None
    if args.mode in ("pair", "all"):
        token = pair(args.host)
    if args.mode in ("test", "all"):
        if token is None:
            try:
                token = open(token_file(args.host)).read().strip()
            except OSError:
                sys.exit("not paired yet, run with 'pair' first")
        sys.exit(0 if test(args.host, token, catalog_app=args.catalog_app) else 1)


if __name__ == "__main__":
    main()
