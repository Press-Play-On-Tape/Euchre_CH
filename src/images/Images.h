#pragma once

// The sprites (src/images/Sprites.h, made from art/*.png by
// scripts/make_art.py) and the tables the game picks them from.

#include <stdint.h>
#include "Sprites.h"

namespace Images {

    // By card number less Cards::Nine: 9, 10, J, Q, K, A.
    extern const uint8_t * const Ranks[6];
    extern const uint8_t * const Ranks_Side[6];

    // By CardSuit: spades, clubs, diamonds, hearts.
    extern const uint8_t * const Suits[4];
    extern const uint8_t * const Suits_Side[4];

    // By CardMode: normal, disabled, highlighted.
    extern const uint8_t * const Card_Fronts[3];

    // The title's turning suits: five frames a suit, turning away and back.
    extern const uint8_t * const Suit_Turn[4][5];

    // The pause screen's tapes, by track.
    extern const uint8_t * const Tapes[3];

    // The title's sound setting, by SoundEffects.
    extern const uint8_t * const Sound_Icons[4];

    // Red for the ranks of hearts and diamonds (drawn black in the PNGs).
    extern const uint8_t Remap_Red[16];

    // Grey for what cannot be chosen (white, 7, as light grey, 6).
    extern const uint8_t Remap_Grey[16];
    extern const uint8_t Remap_Orange[16];      // the grey edge (6) orange: a selected check box

}
