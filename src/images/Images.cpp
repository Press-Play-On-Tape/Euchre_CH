#include "Images.h"

namespace Images {

    const uint8_t * const Ranks[6] = { Rank_9, Rank_10, Rank_J, Rank_Q, Rank_K, Rank_A };
    const uint8_t * const Ranks_Side[6] = { Rank_9_Side, Rank_10_Side, Rank_J_Side, Rank_Q_Side, Rank_K_Side, Rank_A_Side };

    const uint8_t * const Suits[4] = { Suit_Spades, Suit_Clubs, Suit_Diamonds, Suit_Hearts };
    const uint8_t * const Suits_Side[4] = { Suit_Spades_Side, Suit_Clubs_Side, Suit_Diamonds_Side, Suit_Hearts_Side };

    const uint8_t * const Card_Fronts[3] = { Card_Front, Card_Front_Disabled, Card_Front_Highlight };

    const uint8_t * const Suit_Turn[4][5] = {
        { Suit_Turn_00, Suit_Turn_01, Suit_Turn_02, Suit_Turn_03, Suit_Turn_04 },
        { Suit_Turn_10, Suit_Turn_11, Suit_Turn_12, Suit_Turn_13, Suit_Turn_14 },
        { Suit_Turn_20, Suit_Turn_21, Suit_Turn_22, Suit_Turn_23, Suit_Turn_24 },
        { Suit_Turn_30, Suit_Turn_31, Suit_Turn_32, Suit_Turn_33, Suit_Turn_34 },
    };

    const uint8_t * const Tapes[3] = { Tape_Green, Tape_Red, Tape_Blue };

    const uint8_t * const Sound_Icons[4] = { Sound_Both, Sound_Music, Sound_SFX, Sound_None };

    const uint8_t Remap_Red[16] = { 8, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

    const uint8_t Remap_Grey[16] = { 0, 1, 2, 3, 4, 5, 6, 6, 8, 9, 10, 11, 12, 13, 14, 15 };
    const uint8_t Remap_Orange[16] = { 0, 1, 2, 3, 4, 5, 9, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

}
