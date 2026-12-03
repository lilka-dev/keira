#pragma once

#include <Arduino.h>
#include <vector>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

// Paired browsers and tools allowed to use the web API.
// Tokens are never stored: only their SHA-256, so reading NVS doesn't give access.
#define WEBAUTH_NVS_NAMESPACE "webauth"
#define WEBAUTH_MAX_CLIENTS   8
#define WEBAUTH_ID_LEN        8 // hex chars
#define WEBAUTH_NAME_MAX      32
#define WEBAUTH_HASH_LEN      32
#define WEBAUTH_TOKEN_BYTES   32 // random bytes in a token

typedef struct {
    String id;
    String name;
    uint32_t created; // Unix time, 0 if clock wasn't set
    uint32_t lastSeen; // Unix time, 0 if never or clock wasn't set
} WebClientInfo;

class TokenStore {
public:
    TokenStore();
    ~TokenStore();

    // Loads clients from NVS. Call once before use
    void load();
    // Adds a client and returns its new token, or empty string if all slots are taken
    String add(const String& name, String& outId);
    // Returns client id for a valid token, empty string otherwise
    String verify(const String& token);
    bool remove(const String& id);
    void clear();
    std::vector<WebClientInfo> list();
    size_t count();
    // Writes changed lastSeen times. Cheap if nothing changed
    void flush();

    // Shared helpers
    static void randomHex(String& out, size_t bytes);
    static String base64url(const uint8_t* data, size_t len);
    static void sha256(const String& input, uint8_t out[WEBAUTH_HASH_LEN]);
    static bool equalsConstTime(const uint8_t* a, const uint8_t* b, size_t len);
    static String sanitizeName(const String& name);
    static uint32_t now();

private:
    typedef struct {
        String id;
        String name;
        uint8_t hash[WEBAUTH_HASH_LEN];
        uint32_t created;
        uint32_t lastSeen;
    } Client;

    void save();

    std::vector<Client> clients;
    bool dirty = false;
    SemaphoreHandle_t mtx = xSemaphoreCreateMutex();
};
