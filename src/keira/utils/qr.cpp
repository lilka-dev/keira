#include "qr.h"

#include <qrcode.h>

#include "keira/mutex.h"

// esp_qrcode only reports the result through a callback without user data,
// so the drawing target is passed through this context, one QR code at a time
typedef struct {
    lilka::Canvas* canvas;
    int16_t x;
    int16_t y;
    int16_t side;
} QrDrawContext;

static QrDrawContext& qrContext() {
    static QrDrawContext ctx;
    return ctx;
}

static SemaphoreHandle_t qrMutex() {
    static SemaphoreHandle_t mtx = xSemaphoreCreateMutex();
    return mtx;
}

static void qrDraw(esp_qrcode_handle_t qrcode) {
    const QrDrawContext& ctx = qrContext();
    int modules = esp_qrcode_get_size(qrcode);
    // Two modules of quiet zone on each side
    int scale = ctx.side / (modules + 4);
    if (scale < 1) scale = 1;
    int offsetX = ctx.x + (ctx.side - modules * scale) / 2;
    int offsetY = ctx.y + (ctx.side - modules * scale) / 2;

    ctx.canvas->fillRect(ctx.x, ctx.y, ctx.side, ctx.side, lilka::colors::White);
    for (int my = 0; my < modules; my++) {
        for (int mx = 0; mx < modules; mx++) {
            if (esp_qrcode_get_module(qrcode, mx, my)) {
                ctx.canvas->fillRect(offsetX + mx * scale, offsetY + my * scale, scale, scale, lilka::colors::Black);
            }
        }
    }
}

bool drawQrCode(lilka::Canvas* canvas, const String& text, int16_t x, int16_t y, int16_t side) {
    KMTX_LOCK(qrMutex());
    qrContext() = {canvas, x, y, side};

    esp_qrcode_config_t cfg = ESP_QRCODE_CONFIG_DEFAULT();
    cfg.display_func = qrDraw;
    cfg.max_qrcode_version = 10;
    cfg.qrcode_ecc_level = ESP_QRCODE_ECC_LOW;
    bool ok = esp_qrcode_generate(&cfg, text.c_str()) == ESP_OK;

    KMTX_UNLOCK(qrMutex());
    return ok;
}
