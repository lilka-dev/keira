#include "tokenstore.h"

#include <time.h>
#include <esp_random.h>
#include <mbedtls/sha256.h>
#include <Preferences.h>
#include <nvs.h>

#include "keira/ksystem.h"
#include "keira/mutex.h"

// NVS layout: "ver" = format version, "clients" = array of Record
#define WEBAUTH_NVS_VERSION 1

typedef struct {
    char id[WEBAUTH_ID_LEN + 1];
    char name[WEBAUTH_NAME_MAX + 1];
    uint8_t hash[WEBAUTH_HASH_LEN];
    uint32_t created;
    uint32_t lastSeen;
} Record;

TokenStore::TokenStore() {
}

TokenStore::~TokenStore() {
    vSemaphoreDelete(mtx);
}

void TokenStore::load() {
    KMTX_LOCK(mtx);
    clients.clear();

    NVS_LOCK;
    Preferences prefs;
    prefs.begin(WEBAUTH_NVS_NAMESPACE, true);
    uint8_t version = prefs.getUChar("ver", 0);
    size_t len = prefs.getBytesLength("clients");
    if (version == WEBAUTH_NVS_VERSION && len > 0 && len % sizeof(Record) == 0 &&
        len <= sizeof(Record) * WEBAUTH_MAX_CLIENTS) {
        std::vector<Record> records(len / sizeof(Record));
        prefs.getBytes("clients", records.data(), len);
        for (const Record& r : records) {
            Client c;
            c.id = String(r.id);
            c.name = String(r.name);
            memcpy(c.hash, r.hash, WEBAUTH_HASH_LEN);
            c.created = r.created;
            c.lastSeen = r.lastSeen;
            clients.push_back(c);
        }
    }
    prefs.end();
    NVS_UNLOCK;

    nvs_stats_t stats = {};
    nvs_get_stats(NULL, &stats);
    lilka::serial.log(
        "Web: %u paired clients loaded (format %u, %u bytes); NVS entries used %u, free %u",
        clients.size(),
        version,
        len,
        stats.used_entries,
        stats.free_entries
    );
    KMTX_UNLOCK(mtx);
}

// Must be called with mtx held
void TokenStore::save() {
    std::vector<Record> records;
    for (const Client& c : clients) {
        Record r = {};
        strncpy(r.id, c.id.c_str(), WEBAUTH_ID_LEN);
        strncpy(r.name, c.name.c_str(), WEBAUTH_NAME_MAX);
        memcpy(r.hash, c.hash, WEBAUTH_HASH_LEN);
        r.created = c.created;
        r.lastSeen = c.lastSeen;
        records.push_back(r);
    }

    NVS_LOCK;
    Preferences prefs;
    bool opened = prefs.begin(WEBAUTH_NVS_NAMESPACE, false);
    size_t want = records.size() * sizeof(Record);
    size_t written = 0;
    if (opened) {
        prefs.putUChar("ver", WEBAUTH_NVS_VERSION);
        if (records.empty()) {
            prefs.remove("clients");
        } else {
            written = prefs.putBytes("clients", records.data(), want);
        }
        prefs.end();
    }
    NVS_UNLOCK;

    nvs_stats_t stats = {};
    nvs_get_stats(NULL, &stats);
    if (!opened || written != want) {
        lilka::serial.err(
            "Web: saving %u paired clients FAILED (%u of %u bytes); NVS entries used %u, free %u",
            records.size(),
            written,
            want,
            stats.used_entries,
            stats.free_entries
        );
    } else {
        lilka::serial.log("Web: saved %u paired clients; NVS entries free %u", records.size(), stats.free_entries);
    }

    dirty = false;
}

String TokenStore::add(const String& name, String& outId) {
    KMTX_LOCK(mtx);
    if (clients.size() >= WEBAUTH_MAX_CLIENTS) {
        KMTX_UNLOCK(mtx);
        return "";
    }

    uint8_t raw[WEBAUTH_TOKEN_BYTES];
    esp_fill_random(raw, sizeof(raw));
    String token = base64url(raw, sizeof(raw));

    Client c;
    // Ids must be unique, they're used to remove clients
    bool unique;
    do {
        randomHex(c.id, WEBAUTH_ID_LEN / 2);
        unique = true;
        for (const Client& other : clients) {
            if (other.id == c.id) unique = false;
        }
    } while (!unique);
    c.name = sanitizeName(name);
    sha256(token, c.hash);
    c.created = now();
    c.lastSeen = c.created;
    clients.push_back(c);
    save();

    outId = c.id;
    KMTX_UNLOCK(mtx);
    return token;
}

String TokenStore::verify(const String& token) {
    if (token.length() == 0) return "";

    uint8_t hash[WEBAUTH_HASH_LEN];
    sha256(token, hash);

    KMTX_LOCK(mtx);
    // Check all clients, so timing doesn't tell how many there are or which one matched
    int found = -1;
    for (size_t i = 0; i < clients.size(); i++) {
        if (equalsConstTime(clients[i].hash, hash, WEBAUTH_HASH_LEN)) found = i;
    }
    String id;
    if (found >= 0) {
        id = clients[found].id;
        uint32_t t = now();
        // Keep NVS writes rare: lastSeen is only a hint for the "paired browsers" list
        if (t > clients[found].lastSeen + 60) {
            clients[found].lastSeen = t;
            dirty = true;
        }
    }
    KMTX_UNLOCK(mtx);
    return id;
}

bool TokenStore::remove(const String& id) {
    KMTX_LOCK(mtx);
    bool removed = false;
    for (auto it = clients.begin(); it != clients.end(); ++it) {
        if (it->id == id) {
            clients.erase(it);
            removed = true;
            break;
        }
    }
    if (removed) save();
    KMTX_UNLOCK(mtx);
    return removed;
}

void TokenStore::clear() {
    KMTX_LOCK(mtx);
    clients.clear();
    save();
    KMTX_UNLOCK(mtx);
}

std::vector<WebClientInfo> TokenStore::list() {
    std::vector<WebClientInfo> result;
    KMTX_LOCK(mtx);
    for (const Client& c : clients) {
        result.push_back({c.id, c.name, c.created, c.lastSeen});
    }
    KMTX_UNLOCK(mtx);
    return result;
}

size_t TokenStore::count() {
    KMTX_LOCK(mtx);
    size_t n = clients.size();
    KMTX_UNLOCK(mtx);
    return n;
}

void TokenStore::flush() {
    KMTX_LOCK(mtx);
    if (dirty) save();
    KMTX_UNLOCK(mtx);
}

void TokenStore::randomHex(String& out, size_t bytes) {
    static const char hex[] = "0123456789abcdef";
    out = "";
    out.reserve(bytes * 2);
    for (size_t i = 0; i < bytes; i++) {
        uint8_t b;
        esp_fill_random(&b, 1);
        out += hex[b >> 4];
        out += hex[b & 0x0f];
    }
}

String TokenStore::base64url(const uint8_t* data, size_t len) {
    static const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    String out;
    out.reserve((len * 4 + 2) / 3);
    size_t i = 0;
    while (i + 3 <= len) {
        uint32_t v = (data[i] << 16) | (data[i + 1] << 8) | data[i + 2];
        out += alphabet[(v >> 18) & 0x3f];
        out += alphabet[(v >> 12) & 0x3f];
        out += alphabet[(v >> 6) & 0x3f];
        out += alphabet[v & 0x3f];
        i += 3;
    }
    size_t rest = len - i;
    if (rest == 1) {
        uint32_t v = data[i] << 16;
        out += alphabet[(v >> 18) & 0x3f];
        out += alphabet[(v >> 12) & 0x3f];
    } else if (rest == 2) {
        uint32_t v = (data[i] << 16) | (data[i + 1] << 8);
        out += alphabet[(v >> 18) & 0x3f];
        out += alphabet[(v >> 12) & 0x3f];
        out += alphabet[(v >> 6) & 0x3f];
    }
    return out;
}

void TokenStore::sha256(const String& input, uint8_t out[WEBAUTH_HASH_LEN]) {
    mbedtls_sha256_ret(reinterpret_cast<const unsigned char*>(input.c_str()), input.length(), out, 0);
}

bool TokenStore::equalsConstTime(const uint8_t* a, const uint8_t* b, size_t len) {
    uint8_t diff = 0;
    for (size_t i = 0; i < len; i++) {
        diff |= a[i] ^ b[i];
    }
    return diff == 0;
}

String TokenStore::sanitizeName(const String& name) {
    // Printable ASCII only: the name is drawn on Lilka's screen and shown in lists
    String out;
    for (size_t i = 0; i < name.length() && out.length() < WEBAUTH_NAME_MAX; i++) {
        char ch = name[i];
        if (ch >= 0x20 && ch < 0x7f) out += ch;
    }
    out.trim();
    if (out.length() == 0) out = "Browser";
    return out;
}

uint32_t TokenStore::now() {
    time_t t = time(nullptr);
    // Before NTP sync the clock counts from 1970
    return t > 1700000000 ? static_cast<uint32_t>(t) : 0;
}
