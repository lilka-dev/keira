#pragma once

#include <lilka.h>

// Draws a QR code of text on a white square at (x, y) with given side, centered, with a quiet zone.
// Returns false if the text is too long for a QR code
bool drawQrCode(lilka::Canvas* canvas, const String& text, int16_t x, int16_t y, int16_t side);
