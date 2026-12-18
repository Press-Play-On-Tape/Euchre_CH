#include "Euchre.h"
#include "sounds/Sounds.h"


// ----------------------------------------------------------------------------
//  The original's speech, as effects (src/sounds/Sounds.h).
//
//  The Pokitto played one of forty recordings: eight phrases in each of the
//  four players' voices, then the scores. Here the phrase picks the effect
//  and the player its pitch, so the table still has four voices.
//
void Game::playSpeech(Speech speech) {

    switch (this->cookie->getSFX()) {

        case SoundEffects::SFX:
        case SoundEffects::Both:
            break;

        default:
            return;

    }

    static const uint8_t voice[4] = { 0, 3, 7, 5 };     // semitones up, by player

    const uint8_t index = static_cast<uint8_t>(speech);

    if (index < static_cast<uint8_t>(Speech::TeamAlphaPlus1)) {

        // Pass, TakeIt, TakeItAlone, Winner, Mine, Sorry, Trumped and WooHoo
        // are four voices each, in Sound's order.

        audio::sfx(index / 4, voice[index % 4]);

    }
    else {

        switch (speech) {

            case Speech::TeamAlphaPlus1:    audio::sfx(Sound::Plus1);       break;
            case Speech::TeamAlphaPlus2:    audio::sfx(Sound::Plus2);       break;
            case Speech::TeamAlphaPlus4:    audio::sfx(Sound::Plus4);       break;
            case Speech::TeamBetaPlus1:     audio::sfx(Sound::Plus1, 5);    break;
            case Speech::TeamBetaPlus2:     audio::sfx(Sound::Plus2, 5);    break;
            case Speech::TeamBetaPlus4:     audio::sfx(Sound::Plus4, 5);    break;
            case Speech::TeamAlphaWins:     audio::sfx(Sound::Wins);        break;
            default:                        audio::sfx(Sound::Wins, 5);     break;

        }

    }

}


// ----------------------------------------------------------------------------
//  The tapes: the Pokitto streamed music/Euch_900 .. 902.raw from the SD card.
//
void Game::playTheme(uint8_t themeNumber) {

    switch (this->cookie->getSFX()) {

        case SoundEffects::Music:
        case SoundEffects::Both:
            audio::melody(Sounds::TRACKS[themeNumber % 3], true);
            break;

        default:
            this->muteTheme();
            break;

    }

}

void Game::muteTheme() {

    audio::stopMusic();

}
