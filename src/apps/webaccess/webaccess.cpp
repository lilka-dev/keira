#include "webaccess.h"

#include "keira/keira.h"
#include "keira/utils/qr.h"
#include "keira/utils/string.h"

#define WEBACCESS_CATALOG_URL "https://catalog.lilka.dev/#lilka="
#define WEBACCESS_QR_SIDE     100
#define WEBACCESS_KEY_SIZE    26
#define WEBACCESS_MESSAGE_MS  2500
#define WEBACCESS_REDRAW_MS   500

WebAccessApp::WebAccessApp() : App(K_S_WEB_ACCESS) {
}

bool WebAccessApp::readComboButton(const lilka::State& state, uint8_t& button) {
    if (state.up.justPressed) button = PAIR_BTN_UP;
    else if (state.down.justPressed) button = PAIR_BTN_DOWN;
    else if (state.left.justPressed) button = PAIR_BTN_LEFT;
    else if (state.right.justPressed) button = PAIR_BTN_RIGHT;
    else if (state.a.justPressed) button = PAIR_BTN_A;
    else if (state.c.justPressed) button = PAIR_BTN_C;
    else if (state.d.justPressed) button = PAIR_BTN_D;
    else return false;
    return true;
}

void WebAccessApp::flash(const String& text, uint16_t color) {
    message = text;
    messageColor = color;
    messageUntil = millis() + WEBACCESS_MESSAGE_MS;
}

void WebAccessApp::run() {
    web = static_cast<WebService*>(ksystem.services["web"]);
    network = static_cast<NetworkService*>(ksystem.services["network"]);
    if (!web || !network) return;

    PairingManager& pairing = web->getPairing();
    uint32_t lastGeneration = UINT32_MAX;
    uint32_t lastDraw = 0;
    bool dirty = true;

    while (true) {
        lilka::State state = lilka::controller.getState();
        if (state.b.justPressed) return;

        if (!web->getEnabled()) {
            if (state.a.justPressed) {
                web->setEnabled(true);
                dirty = true;
            }
        } else {
            if (state.start.justPressed) {
                showClients();
                dirty = true;
                continue;
            }
            if (state.select.justPressed) {
                pairing.denyAll();
                enteredCount = 0;
                flash(K_S_WEB_ACCESS_DENIED, lilka::colors::Orange);
                dirty = true;
            }

            uint8_t button;
            // Presses count only while someone waits, so idle presses don't burn attempts
            if (readComboButton(state, button) && !pairing.pending().empty()) {
                entered[enteredCount++] = button;
                dirty = true;
                if (enteredCount == PAIR_COMBO_LEN) {
                    enteredCount = 0;
                    String name;
                    switch (pairing.enter(entered, name)) {
                        case PAIR_ENTER_APPROVED:
                            flash(StringFormat(K_S_WEB_ACCESS_PAIRED_FMT, name.c_str()), lilka::colors::Green);
                            break;
                        case PAIR_ENTER_MISS:
                            flash(K_S_WEB_ACCESS_WRONG, lilka::colors::Red);
                            break;
                        case PAIR_ENTER_LOCKED:
                            flash(K_S_WEB_ACCESS_LOCKED, lilka::colors::Red);
                            break;
                        case PAIR_ENTER_FULL:
                            flash(K_S_WEB_ACCESS_FULL, lilka::colors::Red);
                            break;
                    }
                }
            }
        }

        uint32_t generation = pairing.getGeneration();
        if (generation != lastGeneration) {
            lastGeneration = generation;
            // Requests changed under us: half-entered combo may belong to a request that's gone
            if (pairing.pending().empty()) enteredCount = 0;
            dirty = true;
        }

        if (dirty || millis() - lastDraw > WEBACCESS_REDRAW_MS) {
            draw();
            queueDraw();
            lastDraw = millis();
            dirty = false;
        } else {
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}

void WebAccessApp::drawKey(int16_t x, int16_t y, uint8_t button, bool filled) {
    const int16_t s = WEBACCESS_KEY_SIZE;
    if (!filled) {
        canvas->drawRoundRect(x, y, s, s, 4, lilka::colors::Silver);
        return;
    }
    canvas->fillRoundRect(x, y, s, s, 4, lilka::colors::White);
    uint16_t fg = lilka::colors::Black;
    int16_t cx = x + s / 2;
    int16_t cy = y + s / 2;
    const int16_t r = 7;
    switch (button) {
        case PAIR_BTN_UP:
            canvas->fillTriangle(cx, cy - r, cx - r, cy + r, cx + r, cy + r, fg);
            break;
        case PAIR_BTN_DOWN:
            canvas->fillTriangle(cx, cy + r, cx - r, cy - r, cx + r, cy - r, fg);
            break;
        case PAIR_BTN_LEFT:
            canvas->fillTriangle(cx - r, cy, cx + r, cy - r, cx + r, cy + r, fg);
            break;
        case PAIR_BTN_RIGHT:
            canvas->fillTriangle(cx + r, cy, cx - r, cy - r, cx - r, cy + r, fg);
            break;
        default: {
            const char* label = button == PAIR_BTN_A ? "A" : button == PAIR_BTN_C ? "C" : "D";
            canvas->setFont(FONT_9x15);
            canvas->setTextColor(fg);
            canvas->drawTextAligned(label, cx, cy, lilka::ALIGN_CENTER, lilka::ALIGN_CENTER);
            break;
        }
    }
}

// FONT_6x13 is 6 px per character. Client names and addresses are ASCII, so bytes are characters
static String fitAscii(const String& text, int16_t width) {
    size_t maxChars = width / 6;
    if (text.length() <= maxChars) return text;
    return text.substring(0, maxChars > 2 ? maxChars - 2 : 0) + "..";
}

// Layout of the 280x216 canvas: QR on the left, addresses on the right, combo area below
#define WA_QR_X    6
#define WA_QR_Y    24
#define WA_RIGHT_X (WA_QR_X + WEBACCESS_QR_SIDE + 8)
// The real screen has rounded corners (radius ~38 px): bottom rows keep away from the sides
#define WA_PROMPT_Y 138 // baseline of the prompt or message line
#define WA_KEYS_Y   146
#define WA_LIST_Y   182 // baseline of the first pending request
#define WA_LINE     11
#define WA_CORNER_X 20 // side inset for the bottom rows
#define WA_HINT_Y   16 // bottom hint baseline, from the bottom

void WebAccessApp::draw() {
    const int16_t w = canvas->width();
    const int16_t h = canvas->height();
    canvas->fillScreen(lilka::colors::Black);
    canvas->setTextBound(0, 0, w, h);
    canvas->setTextWrap(false);

    canvas->setFont(FONT_9x15);
    canvas->setTextColor(lilka::colors::White);
    canvas->setCursor(8, 18);
    canvas->print(K_S_WEB_ACCESS);

    canvas->setFont(FONT_6x13);
    if (!web->getEnabled()) {
        canvas->setTextWrap(true);
        canvas->setTextBound(8, 30, w - 16, h - 30);
        canvas->setTextColor(lilka::colors::White);
        canvas->setCursor(8, 48);
        canvas->print(K_S_WEB_ACCESS_OFF);
        return;
    }

    String ip = network->getipAddr();
    if (network->getnetworkState() != NETWORK_STATE_ONLINE || ip.length() == 0) {
        canvas->setTextColor(lilka::colors::Orange);
        canvas->setCursor(8, 48);
        canvas->print(K_S_WEB_ACCESS_NO_NETWORK);
        return;
    }

    // Left: QR that opens the catalog already pointed at this device
    drawQrCode(canvas, WEBACCESS_CATALOG_URL + ip, WA_QR_X, WA_QR_Y, WEBACCESS_QR_SIDE);

    // Right: where to go and how many browsers are paired
    const int16_t rightWidth = w - WA_RIGHT_X - 4;
    canvas->setFont(FONT_6x13);
    canvas->setTextColor(lilka::colors::Silver);
    canvas->setCursor(WA_RIGHT_X, 38);
    canvas->print(K_S_WEB_ACCESS_WAITING);
    canvas->setTextColor(lilka::colors::Cyan);
    canvas->setCursor(WA_RIGHT_X, 58);
    canvas->print(fitAscii("http://" + web->getHostname() + ".local", rightWidth));
    canvas->setCursor(WA_RIGHT_X, 74);
    canvas->print(fitAscii("http://" + ip, rightWidth));
    canvas->setTextColor(lilka::colors::Silver);
    canvas->setCursor(WA_RIGHT_X, 96);
    canvas->print(StringFormat(K_S_WEB_ACCESS_CLIENTS_FMT, web->getTokens().count()));
    if (web->getPairing().isLocked()) {
        canvas->setTextColor(lilka::colors::Red);
        canvas->setCursor(WA_RIGHT_X, 114);
        canvas->print(K_S_WEB_ACCESS_LOCKED_SHORT);
    }

    std::vector<PairPendingInfo> pending = web->getPairing().pending();

    // Prompt line, or the result of the last combo on a colored bar
    canvas->setFont(FONT_6x13);
    if (millis() < messageUntil) {
        canvas->fillRect(0, WA_PROMPT_Y - 13, w, 18, messageColor);
        canvas->setTextColor(lilka::colors::Black);
        canvas->drawTextAligned(message.c_str(), w / 2, WA_PROMPT_Y - 4, lilka::ALIGN_CENTER, lilka::ALIGN_CENTER);
    } else if (!pending.empty()) {
        canvas->setTextColor(lilka::colors::White);
        canvas->setCursor(8, WA_PROMPT_Y);
        canvas->print(K_S_WEB_ACCESS_ENTER_COMBO);
    }

    if (pending.empty()) {
        canvas->setFont(FONT_6x13);
        canvas->setTextColor(lilka::colors::Silver);
        canvas->drawTextAligned(K_S_WEB_ACCESS_IDLE, w / 2, 166, lilka::ALIGN_CENTER, lilka::ALIGN_CENTER);
        canvas->drawTextAligned(K_S_WEB_ACCESS_HINT_IDLE, w / 2, h - WA_HINT_Y, lilka::ALIGN_CENTER, lilka::ALIGN_END);
        return;
    }

    // Keys entered so far, the deny hint next to them
    for (int i = 0; i < PAIR_COMBO_LEN; i++) {
        drawKey(8 + i * (WEBACCESS_KEY_SIZE + 6), WA_KEYS_Y, entered[i], i < enteredCount);
    }
    const int16_t hintX = 8 + PAIR_COMBO_LEN * (WEBACCESS_KEY_SIZE + 6) + 8;
    canvas->setFont(FONT_6x13);
    canvas->setTextColor(lilka::colors::Silver);
    canvas->setCursor(hintX, WA_KEYS_Y + 17);
    canvas->print(K_S_WEB_ACCESS_HINT_DENY);

    // One line per request: name and address on the left, seconds left on the right
    int16_t y = WA_LIST_Y;
    for (const PairPendingInfo& p : pending) {
        // The IP tells which device asks, so the name gets shortened, not the address
        String right = StringFormat("%us", p.secondsLeft);
        String address = " " + p.ip;
        int16_t nameWidth = w - 2 * WA_CORNER_X - (right.length() + 1 + address.length()) * 6;
        canvas->setTextColor(lilka::colors::Yellow);
        canvas->setCursor(WA_CORNER_X, y);
        canvas->print(fitAscii(p.client, nameWidth));
        canvas->setTextColor(lilka::colors::Cyan);
        canvas->print(address);
        canvas->setTextColor(lilka::colors::Silver);
        canvas->setCursor(w - WA_CORNER_X - right.length() * 6, y);
        canvas->print(right);
        y += WA_LINE;
    }
}

void WebAccessApp::showClients() {
    // lilka::Alert doesn't wrap: titles fit ~16 characters, message lines ~22, so names are shortened
    while (true) {
        std::vector<WebClientInfo> clients = web->getTokens().list();
        if (clients.empty()) {
            alert(K_S_WEB_ACCESS_BROWSERS, K_S_WEB_ACCESS_NO_CLIENTS);
            return;
        }

        lilka::Menu menu(K_S_WEB_ACCESS_BROWSERS);
        menu.addActivationButton(K_BTN_BACK);
        for (const WebClientInfo& c : clients) {
            menu.addItem(fitAscii(c.name, 26 * 6), nullptr, lilka::colors::White);
        }
        menu.addItem(K_S_WEB_ACCESS_FORGET_ALL, nullptr, lilka::colors::Red);

        while (!menu.isFinished()) {
            menu.update();
            menu.draw(canvas);
            queueDraw();
        }
        if (menu.getButton() == K_BTN_BACK) return;

        int16_t index = menu.getCursor();
        if (index < static_cast<int16_t>(clients.size())) {
            const WebClientInfo& c = clients[index];
            String name = fitAscii(c.name, 20 * 6);
            if (confirm(K_S_WEB_ACCESS_BROWSERS, StringFormat(K_S_WEB_ACCESS_FORGET_FMT, name.c_str()))) {
                web->getTokens().remove(c.id);
            }
        } else if (confirm(K_S_WEB_ACCESS_BROWSERS, K_S_WEB_ACCESS_FORGET_ALL_CONFIRM)) {
            web->getTokens().clear();
        }
    }
}
