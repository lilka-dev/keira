#pragma once

// mbedtls in this framework is built to take all its memory from internal RAM. A TLS connection with a
// certificate check needs ~60 KB of it at its peak, more than is free while a big app like LilCatalog runs,
// and then the handshake fails. Route mbedtls to PSRAM first (what ESP-IDF's MBEDTLS_EXTERNAL_MEM_ALLOC does),
// internal RAM only as a fallback. Call once at boot, before any TLS connection
void tlsMemoryUsePsram();
