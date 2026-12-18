#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed its music and forty spoken phrases from the SD card
//  (original/music/Music.zip: "Pass", "I'll take it", "Sorry partner", "Team
//  Alpha plus two" ...). CHGame plays one note at a time and has no room for
//  samples, so each phrase is a short effect with its shape - a shrug for a
//  pass, a rise for a call - and the players' voices are told apart by pitch.
//  The words are on the screen, in the speech bubbles, as they were. The
//  three tapes of the pause screen are three melodies written for the buzzer.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // Pass: a shrug, two notes down.
    AUDIO_STEPS(PASS) = { AUDIO_STEP(523, 0, 70), AUDIO_STEP(0, 0, 30), AUDIO_STEP(392, 0, 110) };

    // I'll take it: two notes up.
    AUDIO_STEPS(TAKE_IT) = { AUDIO_STEP(523, 0, 70), AUDIO_STEP(0, 0, 20), AUDIO_STEP(784, 0, 130) };

    // I'll go alone: three notes up, the last held.
    AUDIO_STEPS(ALONE) = { AUDIO_STEP(523, 0, 60), AUDIO_STEP(659, 0, 60), AUDIO_STEP(784, 0, 60),
                           AUDIO_STEP(1047, 1080, 220) };

    // Winner!: a bright trill.
    AUDIO_STEPS(WINNER) = { AUDIO_STEP(1047, 0, 50), AUDIO_STEP(1319, 0, 50), AUDIO_STEP(1047, 0, 50),
                            AUDIO_STEP(1319, 0, 50), AUDIO_STEP(1568, 0, 140) };

    // Mine!: a quick grab, up.
    AUDIO_STEPS(MINE) = { AUDIO_STEP(660, 1320, 90), AUDIO_STEP(1320, 0, 80) };

    // Sorry partner: a sigh, down.
    AUDIO_STEPS(SORRY) = { AUDIO_STEP(784, 0, 90), AUDIO_STEP(698, 0, 90), AUDIO_STEP(587, 520, 220) };

    // Trumped!: a swipe down, and a thump.
    AUDIO_STEPS(TRUMPED) = { AUDIO_STEP(1800, 600, 110), AUDIO_STEP(0, 0, 20), AUDIO_STEP(220, 160, 90) };

    // Woo hoo!: a whoop up and back.
    AUDIO_STEPS(WOOHOO) = { AUDIO_STEP(500, 1200, 120), AUDIO_STEP(0, 0, 30), AUDIO_STEP(600, 1500, 110),
                            AUDIO_STEP(1500, 1200, 60) };

    // Team ... plus one / two / four: a chime for each point.
    AUDIO_STEPS(PLUS_1) = { AUDIO_STEP(784, 0, 60), AUDIO_STEP(1047, 0, 180) };
    AUDIO_STEPS(PLUS_2) = { AUDIO_STEP(784, 0, 60), AUDIO_STEP(1047, 0, 90), AUDIO_STEP(0, 0, 40),
                            AUDIO_STEP(1047, 0, 180) };
    AUDIO_STEPS(PLUS_4) = { AUDIO_STEP(784, 0, 60), AUDIO_STEP(1047, 0, 80), AUDIO_STEP(0, 0, 30),
                            AUDIO_STEP(1047, 0, 80), AUDIO_STEP(0, 0, 30), AUDIO_STEP(1319, 0, 80),
                            AUDIO_STEP(0, 0, 30), AUDIO_STEP(1568, 0, 220) };

    // Team ... wins: a fanfare.
    AUDIO_STEPS(WINS) = { AUDIO_STEP(523, 0, 110), AUDIO_STEP(0, 0, 20), AUDIO_STEP(523, 0, 70),
                          AUDIO_STEP(659, 0, 110), AUDIO_STEP(784, 0, 110), AUDIO_STEP(0, 0, 30),
                          AUDIO_STEP(659, 0, 90), AUDIO_STEP(784, 0, 90), AUDIO_STEP(1047, 0, 400) };

    // In the order of Sound (src/utils/Enums.h). A phrase cuts off the one
    // before (players talk over each other), the scores and the win do not.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(PASS, 1),
        AUDIO_EFFECT(TAKE_IT, 2),
        AUDIO_EFFECT(ALONE, 2),
        AUDIO_EFFECT(WINNER, 2),
        AUDIO_EFFECT(MINE, 2),
        AUDIO_EFFECT(SORRY, 2),
        AUDIO_EFFECT(TRUMPED, 2),
        AUDIO_EFFECT(WOOHOO, 2),
        AUDIO_EFFECT(PLUS_1, 3),
        AUDIO_EFFECT(PLUS_2, 3),
        AUDIO_EFFECT(PLUS_4, 3),
        AUDIO_EFFECT(WINS, 4),
    };


    // The three tapes: (MIDI note, length) pairs, 0 = a rest.

    // Tape 1, green: a reel in G, for the card table.
    static const uint8_t TRACK_1_NOTES[] = {
        67,1, 71,1, 74,1, 71,1, 72,1, 76,1, 74,1, 72,1,
        71,1, 74,1, 79,1, 74,1, 72,2, 69,2,
        67,1, 71,1, 74,1, 71,1, 72,1, 76,1, 74,1, 72,1,
        71,1, 69,1, 67,1, 66,1, 67,4,
        74,1, 76,1, 78,1, 79,1, 81,1, 79,1, 78,1, 76,1,
        74,1, 72,1, 71,1, 72,1, 74,2, 67,2,
        74,1, 76,1, 78,1, 79,1, 81,1, 83,1, 81,1, 79,1,
        78,1, 74,1, 76,1, 78,1, 79,4,
    };

    // Tape 2, red: a slow blues shuffle in C.
    static const uint8_t TRACK_2_NOTES[] = {
        60,2, 64,1, 67,2, 69,1, 70,2, 69,1, 67,2, 64,1,
        60,2, 64,1, 67,2, 69,1, 70,2, 69,1, 67,2, 64,1,
        65,2, 69,1, 72,2, 74,1, 75,2, 74,1, 72,2, 69,1,
        60,2, 64,1, 67,2, 69,1, 70,2, 69,1, 67,2, 64,1,
        67,2, 71,1, 74,2, 71,1, 65,2, 69,1, 72,2, 69,1,
        60,2, 63,1, 64,3, 0,3, 55,2, 58,1, 59,3,
    };

    // Tape 3, blue: a rag in F.
    static const uint8_t TRACK_3_NOTES[] = {
        77,1, 76,1, 77,1, 81,1, 0,1, 77,1, 72,2,
        74,1, 73,1, 74,1, 77,1, 0,1, 74,1, 70,2,
        72,1, 71,1, 72,1, 76,1, 79,1, 76,1, 72,1, 69,1,
        70,1, 72,1, 74,1, 76,1, 77,2, 0,2,
        77,1, 76,1, 77,1, 81,1, 0,1, 77,1, 72,2,
        74,1, 73,1, 74,1, 79,1, 0,1, 77,1, 74,2,
        72,1, 76,1, 79,1, 82,1, 81,1, 79,1, 76,1, 72,1,
        77,2, 72,2, 77,2, 0,2,
    };

    static const audio::Melody TRACKS[3] = {
        { TRACK_1_NOTES, sizeof(TRACK_1_NOTES) / 2, 130, 20 },
        { TRACK_2_NOTES, sizeof(TRACK_2_NOTES) / 2, 120, 18 },
        { TRACK_3_NOTES, sizeof(TRACK_3_NOTES) / 2, 140, 20 },
    };

}
