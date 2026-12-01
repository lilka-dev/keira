#pragma once

#include <Arduino.h>
#include <vector>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

#include "tokenstore.h"

// Pairing: a browser asks for access and gets a random button combo to show to the user.
// The user enters that combo on Lilka (Web access app). Only the request with that combo is approved,
// so a request racing in from another device can't be approved by mistake.
#define PAIR_COMBO_LEN     4
#define PAIR_MAX_PENDING   3
#define PAIR_TTL_MS        120000
#define PAIR_RESULT_TTL_MS 60000 // How long an approved/denied result waits to be collected
#define PAIR_MAX_MISSES    3
#define PAIR_LOCKOUT_MS    60000

// Buttons used in combos. B is left out so it always means "back"
typedef enum : uint8_t {
    PAIR_BTN_UP,
    PAIR_BTN_DOWN,
    PAIR_BTN_LEFT,
    PAIR_BTN_RIGHT,
    PAIR_BTN_A,
    PAIR_BTN_C,
    PAIR_BTN_D,
    PAIR_BTN_COUNT
} PairButton;

typedef enum { PAIR_PENDING, PAIR_APPROVED, PAIR_DENIED, PAIR_EXPIRED } PairStatus;

typedef enum {
    PAIR_ENTER_APPROVED, // Combo matched, request approved
    PAIR_ENTER_MISS, // No request has this combo
    PAIR_ENTER_LOCKED, // Too many misses, pairing closed for a while
    PAIR_ENTER_FULL, // Matched, but there's no room for another client
} PairEnterResult;

typedef struct {
    String id;
    String secret;
    uint8_t combo[PAIR_COMBO_LEN];
    uint32_t expiresInMs;
} PairTicket;

typedef struct {
    String client;
    String ip;
    uint32_t secondsLeft;
} PairPendingInfo;

class PairingManager {
public:
    explicit PairingManager(TokenStore& tokens);
    ~PairingManager();

    // Creates a request. On failure returns false and sets err to an API error code:
    // "pairing_locked", "pairing_busy" (this IP already waits), "too_many_requests", "clients_full"
    bool create(const String& client, const String& ip, PairTicket& out, String& err);
    // Request status. When approved, token and clientId are returned once and the request is removed.
    // Unknown id or wrong secret gives PAIR_EXPIRED
    PairStatus poll(const String& id, const String& secret, String& token, String& clientId);

    // For the Web access app
    std::vector<PairPendingInfo> pending();
    PairEnterResult enter(const uint8_t combo[PAIR_COMBO_LEN], String& clientName);
    void denyAll();
    bool isLocked();
    // Changes whenever the pending list changes, so UI knows when to redraw
    uint32_t getGeneration();

    static const char* buttonName(uint8_t button);

private:
    typedef struct {
        String id;
        uint8_t secretHash[WEBAUTH_HASH_LEN];
        uint8_t combo[PAIR_COMBO_LEN];
        String client;
        String ip;
        uint32_t createdAt; // millis
        PairStatus status;
        uint32_t resolvedAt; // millis, when approved or denied
        String token;
        String clientId;
    } Request;

    // Must be called with mtx held
    void expire();
    bool comboTaken(const uint8_t combo[PAIR_COMBO_LEN]);

    TokenStore& tokens;
    std::vector<Request> requests;
    uint8_t misses = 0;
    uint32_t lockedUntil = 0;
    uint32_t generation = 0;
    SemaphoreHandle_t mtx = xSemaphoreCreateMutex();
};
