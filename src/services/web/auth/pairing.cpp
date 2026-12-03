#include "pairing.h"

#include <esp_random.h>

#include "keira/mutex.h"

PairingManager::PairingManager(TokenStore& tokens) : tokens(tokens) {
}

PairingManager::~PairingManager() {
    vSemaphoreDelete(mtx);
}

const char* PairingManager::buttonName(uint8_t button) {
    switch (button) {
        case PAIR_BTN_UP:
            return "up";
        case PAIR_BTN_DOWN:
            return "down";
        case PAIR_BTN_LEFT:
            return "left";
        case PAIR_BTN_RIGHT:
            return "right";
        case PAIR_BTN_A:
            return "a";
        case PAIR_BTN_C:
            return "c";
        case PAIR_BTN_D:
            return "d";
        default:
            return "?";
    }
}

void PairingManager::expire() {
    uint32_t t = millis();
    for (auto it = requests.begin(); it != requests.end();) {
        bool drop =
            it->status == PAIR_PENDING ? t - it->createdAt > PAIR_TTL_MS : t - it->resolvedAt > PAIR_RESULT_TTL_MS;
        if (drop) {
            it = requests.erase(it);
            generation++;
        } else {
            ++it;
        }
    }
    if (lockedUntil && static_cast<int32_t>(t - lockedUntil) >= 0) {
        lockedUntil = 0;
        misses = 0;
    }
}

bool PairingManager::comboTaken(const uint8_t combo[PAIR_COMBO_LEN]) {
    for (const Request& r : requests) {
        if (r.status == PAIR_PENDING && memcmp(r.combo, combo, PAIR_COMBO_LEN) == 0) return true;
    }
    return false;
}

bool PairingManager::create(const String& client, const String& ip, PairTicket& out, String& err) {
    KMTX_LOCK(mtx);
    expire();

    if (lockedUntil) {
        err = "pairing_locked";
        KMTX_UNLOCK(mtx);
        return false;
    }
    if (tokens.count() >= WEBAUTH_MAX_CLIENTS) {
        err = "clients_full";
        KMTX_UNLOCK(mtx);
        return false;
    }
    size_t pendingCount = 0;
    for (const Request& r : requests) {
        if (r.status != PAIR_PENDING) continue;
        pendingCount++;
        if (r.ip == ip) {
            err = "pairing_busy";
            KMTX_UNLOCK(mtx);
            return false;
        }
    }
    if (pendingCount >= PAIR_MAX_PENDING) {
        err = "too_many_requests";
        KMTX_UNLOCK(mtx);
        return false;
    }

    Request r;
    TokenStore::randomHex(r.id, 8);
    TokenStore::randomHex(out.secret, 16);
    TokenStore::sha256(out.secret, r.secretHash);
    do {
        for (int i = 0; i < PAIR_COMBO_LEN; i++) {
            r.combo[i] = esp_random() % PAIR_BTN_COUNT;
        }
    } while (comboTaken(r.combo));
    r.client = TokenStore::sanitizeName(client);
    r.ip = ip;
    r.createdAt = millis();
    r.status = PAIR_PENDING;
    r.resolvedAt = 0;
    requests.push_back(r);
    generation++;

    out.id = r.id;
    memcpy(out.combo, r.combo, PAIR_COMBO_LEN);
    out.expiresInMs = PAIR_TTL_MS;

    KMTX_UNLOCK(mtx);
    return true;
}

PairStatus PairingManager::poll(const String& id, const String& secret, String& token, String& clientId) {
    uint8_t hash[WEBAUTH_HASH_LEN];
    TokenStore::sha256(secret, hash);

    KMTX_LOCK(mtx);
    expire();
    PairStatus status = PAIR_EXPIRED;
    for (auto it = requests.begin(); it != requests.end(); ++it) {
        if (it->id != id || !TokenStore::equalsConstTime(it->secretHash, hash, WEBAUTH_HASH_LEN)) continue;
        status = it->status;
        if (status == PAIR_APPROVED) {
            token = it->token;
            clientId = it->clientId;
        }
        if (status != PAIR_PENDING) {
            // Result is given once
            requests.erase(it);
            generation++;
        }
        break;
    }
    KMTX_UNLOCK(mtx);
    return status;
}

std::vector<PairPendingInfo> PairingManager::pending() {
    std::vector<PairPendingInfo> result;
    KMTX_LOCK(mtx);
    expire();
    uint32_t t = millis();
    for (const Request& r : requests) {
        if (r.status != PAIR_PENDING) continue;
        uint32_t age = t - r.createdAt;
        result.push_back({r.client, r.ip, age < PAIR_TTL_MS ? (PAIR_TTL_MS - age + 999) / 1000 : 0});
    }
    KMTX_UNLOCK(mtx);
    return result;
}

PairEnterResult PairingManager::enter(const uint8_t combo[PAIR_COMBO_LEN], String& clientName) {
    KMTX_LOCK(mtx);
    expire();

    if (lockedUntil) {
        KMTX_UNLOCK(mtx);
        return PAIR_ENTER_LOCKED;
    }

    for (Request& r : requests) {
        if (r.status != PAIR_PENDING || memcmp(r.combo, combo, PAIR_COMBO_LEN) != 0) continue;
        clientName = r.client;
        String clientId;
        String token = tokens.add(r.client, clientId);
        if (token.length() == 0) {
            r.status = PAIR_DENIED;
            r.resolvedAt = millis();
            generation++;
            KMTX_UNLOCK(mtx);
            return PAIR_ENTER_FULL;
        }
        r.status = PAIR_APPROVED;
        r.resolvedAt = millis();
        r.token = token;
        r.clientId = clientId;
        misses = 0;
        generation++;
        KMTX_UNLOCK(mtx);
        return PAIR_ENTER_APPROVED;
    }

    misses++;
    if (misses >= PAIR_MAX_MISSES) {
        // Someone is guessing: deny everything and close pairing for a while
        for (Request& r : requests) {
            if (r.status == PAIR_PENDING) {
                r.status = PAIR_DENIED;
                r.resolvedAt = millis();
            }
        }
        lockedUntil = millis() + PAIR_LOCKOUT_MS;
        if (lockedUntil == 0) lockedUntil = 1;
        generation++;
        KMTX_UNLOCK(mtx);
        return PAIR_ENTER_LOCKED;
    }
    KMTX_UNLOCK(mtx);
    return PAIR_ENTER_MISS;
}

void PairingManager::denyAll() {
    KMTX_LOCK(mtx);
    for (Request& r : requests) {
        if (r.status == PAIR_PENDING) {
            r.status = PAIR_DENIED;
            r.resolvedAt = millis();
        }
    }
    generation++;
    KMTX_UNLOCK(mtx);
}

bool PairingManager::isLocked() {
    KMTX_LOCK(mtx);
    expire();
    bool locked = lockedUntil != 0;
    KMTX_UNLOCK(mtx);
    return locked;
}

uint32_t PairingManager::getGeneration() {
    KMTX_LOCK(mtx);
    expire();
    uint32_t g = generation;
    KMTX_UNLOCK(mtx);
    return g;
}
