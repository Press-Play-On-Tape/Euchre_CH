#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::title_Init() {

    this->gameState = GameState::Title;
    this->playTheme(this->cookie->getTrack());

}


// ----------------------------------------------------------------------------
//  The title: EUCHRE over a row of cards, between two rows of suits that turn
//  one at a time. Along the bottom: play, the sound and the instructions.
//
void Game::title() {

    // Handle player actions ..

    switch (this->titleScreenVariables.mode) {

        case TitleScreenMode::Sounds:

            if (PC::buttons.pressed(BTN_UP) || PC::buttons.pressed(BTN_DOWN) || PC::buttons.pressed(BTN_A)) {

                if (PC::buttons.pressed(BTN_UP)) {
                    this->cookie->decSFX();
                }
                else {
                    this->cookie->incSFX();
                }

                this->cookie->saveCookie();
                this->playTheme(this->cookie->getTrack());

            }

            if (PC::buttons.pressed(BTN_LEFT)) {

                this->titleScreenVariables.mode = TitleScreenMode::StartGame;

            }

            if (PC::buttons.pressed(BTN_RIGHT)) {

                this->titleScreenVariables.mode = TitleScreenMode::Instructions;

            }

            break;

        case TitleScreenMode::StartGame:

            if (PC::buttons.pressed(BTN_A)) {

                this->gameState = GameState::Selection_Init;

            }

            if (PC::buttons.pressed(BTN_RIGHT)) {

                this->titleScreenVariables.mode = TitleScreenMode::Sounds;

            }

            break;

        case TitleScreenMode::Instructions:

            if (PC::buttons.pressed(BTN_A)) {

                this->gameState = GameState::Instructions_Init;

            }

            if (PC::buttons.pressed(BTN_LEFT)) {

                this->titleScreenVariables.mode = TitleScreenMode::Sounds;

            }

            break;

    }


    // Effects: a suit in each row turns away and back ..

    if (this->titleScreenVariables.counter == 0) {

        this->titleScreenVariables.top = rnd(0, 8);
        this->titleScreenVariables.bottom = rnd(0, 8);
        this->titleScreenVariables.counter = 8;

    }
    else {

        if (PC::frameCount % 2 == 0) {

            this->titleScreenVariables.counter--;

        }

    }


    // Render page ..

    PD::clear(3);

    for (int16_t x = 6; x < 110; x = x + 24) {
        PD::drawBitmap(x, 55, Images::Title_Card);
    }

    PD::drawBitmap(3, 42, Images::Title);

    constexpr int16_t SuitsX[2] = { 6, 66 };
    constexpr int16_t SuitsTop = 15;
    constexpr int16_t SuitsBottom = 87;

    for (uint8_t i = 0; i < 2; i++) {

        PD::drawBitmap(SuitsX[i] - 1, SuitsTop, Images::Title_Suits);
        PD::drawBitmap(SuitsX[i] - 1, SuitsBottom, Images::Title_Suits);

    }

    {
        // The suits' places in Title_Suits, and the turn: 0 .. 4 and back.

        static const uint8_t offsetX[4] = { 0, 16, 31, 45 };
        static const uint8_t frames[9] = { 0, 1, 2, 3, 4, 3, 2, 1, 0 };

        const uint8_t frame = frames[this->titleScreenVariables.counter];
        const uint8_t top = this->titleScreenVariables.top;
        const uint8_t bottom = this->titleScreenVariables.bottom;

        PD::drawBitmap(SuitsX[top / 4] + offsetX[top % 4] - 1, SuitsTop, Images::Suit_Turn[top % 4][frame]);
        PD::drawBitmap(SuitsX[bottom / 4] + offsetX[bottom % 4] - 1, SuitsBottom, Images::Suit_Turn[bottom % 4][frame]);
    }


    // The bar along the bottom ..

    PD::fillRect(0, 114, 128, 14, 1);

    const TitleScreenMode mode = this->titleScreenVariables.mode;

    PD::print(3, 118, "Play Game", mode == TitleScreenMode::StartGame ? 7 : 6);
    PD::drawBitmap(52, 118, Images::Sound_Icons[static_cast<uint8_t>(this->cookie->getSFX())], 0, mode == TitleScreenMode::Sounds ? nullptr : Images::Remap_Grey);
    PD::print(80, 118, "Instructions", mode == TitleScreenMode::Instructions ? 7 : 6);

    switch (mode) {
        case TitleScreenMode::StartGame:        PD::fillRect(3, 124, PD::textWidth("Play Game"), 1, 9);  break;
        case TitleScreenMode::Sounds:           PD::fillRect(52, 124, 20, 1, 9); break;
        case TitleScreenMode::Instructions:     PD::fillRect(80, 124, PD::textWidth("Instructions"), 1, 9); break;
    }

}
