#pragma once

#include <stdint.h>

namespace Palettes {

    // The original's palettePicoCustom in RGB444, with 14 and 15 changed
    // places (span4 sprites keep 15 for "clear"). PAL in scripts/make_art.py;
    // art/palette/Euchre.clr has them for drawing.
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0x235,      //  1 navy: the table in two-player games, player 2's turn
        0x725,      //  2 burgundy
        0x085,      //  3 table green
        0x074,      //  4 dark green
        0x655,      //  5 dark grey
        0xBBC,      //  6 light grey
        0xFEE,      //  7 white
        0xF05,      //  8 red
        0xFA0,      //  9 orange
        0xFE2,      // 10 yellow
        0x0D3,      // 11 green
        0x2AF,      // 12 blue
        0x879,      // 13 lavender
        0xDDE,      // 14 pale grey (15 in the original)
        0xF0F,      // 15 clear: never drawn
    };

    // The splash screen's own colours (Scramble_CH's).
    // SPLASH_PAL in scripts/make_art.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}
