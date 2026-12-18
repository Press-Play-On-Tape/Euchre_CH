#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library Euchre used, rebuilt on CHGame's.
//
//  The Pokitto's screen was 220 x 176; CHGame's is 128 x 128, and a card
//  table does not survive being shrunk (the ranks and suits would be lost).
//  So the table, the dialogues and the screens are laid out again for 128 x
//  128 (Layout in src/utils/Enums.h), and everything here works in CHGame's
//  own pixels. The game's rules, its players and its order of play are the
//  original's.
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFFFF = came up this poll).
    // Polling twice in a frame forgets a press, as the original relied on.
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFFFF; }
            bool held(uint8_t b, uint8_t frames) const      { return states[b] == (uint16_t)(frames + 1); }

        private:

            uint16_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

    };

    class Display {

        public:

            static void clear(uint8_t c)                    { gfx_clear(c); }

            // A sprite (src/images/Sprites.h), as drawn, flipped (SPR_FLIP_V,
            // SPR_FLIP_H: both is a half turn) or recoloured.
            static void drawBitmap(int16_t x, int16_t y, const uint8_t *image, uint8_t flip = 0, const uint8_t *remap = nullptr) {
                sprite4(image, x, y, remap, 256, flip);
            }

            // A sprite at a size (Q8: 256 = as drawn), centred on (cx, cy).
            static void drawScaled(int16_t cx, int16_t cy, const uint8_t *image, int16_t scale);

            static uint8_t width(const uint8_t *image)      { return image[0]; }
            static uint8_t height(const uint8_t *image)     { return image[1]; }

            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) { gfx_fillRect(x, y, w, h, c); }

            // Text in the 3 x 5 font ('\n' = 7 px down). A space is 2 px
            // wide, as the font's '~'; i is 2 px and l 3 px.
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c);
            static int16_t textWidth(const char *s);
            static void printCentred(int16_t cx, int16_t y, const char *s, uint8_t c) { print(cx - textWidth(s) / 2, y, s, c); }

            // A number in the 3 x 5 font, centred on cx.
            static void printNumber(int16_t cx, int16_t y, uint8_t value, uint8_t c);

            // Fade a rectangle out of (level 16) or into (level 0) a colour,
            // 4 x 4 ordered dither: the original's Dither_* tiles.
            static void fade(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t level, uint8_t c);

    };

}

// The game's random numbers, as the Pokitto's random() gave them (an
// xorshift here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
