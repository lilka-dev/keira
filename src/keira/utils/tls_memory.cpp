#include "tls_memory.h"

#include <esp_heap_caps.h>
#include <mbedtls/platform.h>

static void* tlsCalloc(size_t n, size_t size) {
    void* p = heap_caps_calloc(n, size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    return p ? p : heap_caps_calloc(n, size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
}

static void tlsFree(void* p) {
    // Also frees blocks taken before the switch: heap_caps_free knows every heap
    heap_caps_free(p);
}

void tlsMemoryUsePsram() {
    if (heap_caps_get_total_size(MALLOC_CAP_SPIRAM) == 0) return; // no PSRAM: keep the default
    mbedtls_platform_set_calloc_free(tlsCalloc, tlsFree);
}
