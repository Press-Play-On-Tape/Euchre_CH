#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons

    Buttons Core::buttons;
    uint32_t &Core::frameCount = chgame.frameCount;

    void Buttons::pollButtons() {

        const uint8_t now = chgame.buttons();
        static const uint8_t masks[NUM_BTN] = {
            LEFT_BUTTON, UP_BUTTON, RIGHT_BUTTON, DOWN_BUTTON, A_BUTTON, B_BUTTON, START_BUTTON | SELECT_BUTTON
        };

        for (uint8_t i = 0; i < NUM_BTN; i++) {

            if (now & masks[i]) {
                if (states[i] == 0xFFFF) states[i] = 0;
                if (states[i] < 0xFFFE) states[i]++;
            }
            else {
                states[i] = (states[i] != 0 && states[i] != 0xFFFF) ? 0xFFFF : 0;
            }

        }

    }


    // -------------------------------------------------------------------------
    //  Display

    void Display::drawScaled(int16_t cx, int16_t cy, const uint8_t *image, int16_t scale) {

        if (scale <= 0) return;

        const int16_t w = ((int32_t)image[0] * scale) >> 8;
        const int16_t h = ((int32_t)image[1] * scale) >> 8;
        sprite4(image, cx - w / 2, cy - h / 2, nullptr, scale);

    }

    // How far along a character moves the next one: a narrow space, i, ' and l.
    static int16_t advance(char ch) {

        switch (ch) {
            case ' ':
            case '~':
            case 'i':
            case '\'':  return 2;
            case 'l':   return 3;
            default:    return 4;
        }

    }

    int16_t Display::print(int16_t x, int16_t y, const char *s, uint8_t c) {

        const int16_t x0 = x;
        char one[2] = { 0, 0 };

        for (; *s; s++) {

            if (*s == '\n')                { x = x0; y = y + 7; continue; }
            if (*s == ' ' || *s == '~')     { x = x + advance(*s); continue; }

            // 'i' and the apostrophe are one centre column: drawn a pixel left, 2 px on. 'l' is
            // two columns: 3 px on. Everything else 4 px.

            one[0] = *s;
            text35((*s == 'i' || *s == '\'') ? x - 1 : x, y, one, c);
            x = x + advance(*s);

        }

        return x - x0;

    }

    int16_t Display::textWidth(const char *s) {

        int16_t w = 0, best = 0;

        for (; *s; s++) {

            if (*s == '\n') { if (w > best) best = w; w = 0; }
            else w = w + advance(*s);

        }

        if (w > best) best = w;
        return best ? best - 1 : 0;

    }

    void Display::printNumber(int16_t cx, int16_t y, uint8_t value, uint8_t c) {

        char buffer[4];
        uint8_t i = 0;
        if (value >= 100) buffer[i++] = '0' + value / 100;
        if (value >= 10)  buffer[i++] = '0' + (value / 10) % 10;
        buffer[i++] = '0' + value % 10;
        buffer[i] = 0;
        printCentred(cx, y, buffer, c);

    }

    void Display::fade(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t level, uint8_t c) {

        static const uint8_t bayer[16] = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 };

        if (level == 0) return;
        if (level >= 16) { gfx_fillRect(x, y, w, h, c); return; }

        for (int16_t j = 0; j < h; j++) {
            const int16_t py = y + j;
            if (py < 0 || py >= 128) continue;
            for (int16_t i = 0; i < w; i++) {
                const int16_t px = x + i;
                if (px < 0 || px >= 128) continue;
                if (bayer[(py & 3) * 4 + (px & 3)] < level) gfx_pixel(px, py, c);
            }
        }

    }

}


// -----------------------------------------------------------------------------
//  Random numbers

static uint32_t rndState = 0x9E3779B9;

void rndSeed(uint32_t seed) {

    rndState = seed != 0 ? seed : 0x9E3779B9;

}

int32_t rnd(int32_t lo, int32_t hi) {

    if (lo >= hi) return lo;

    uint32_t x = rndState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rndState = x;

    return lo + (int32_t)(x % (uint32_t)(hi - lo));

}
