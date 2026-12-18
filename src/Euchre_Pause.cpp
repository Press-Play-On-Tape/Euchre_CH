#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The pause: three tapes go round, one for each piece of music. LEFT and
//  RIGHT turn them, A plays the one in front and goes back to the game, as
//  START or SELECT does; holding START or SELECT goes back to the title.
//
//  The original's tapes ran round an oval of 84 steps (its xPath, yPath and
//  zPath); here the oval is 60 x 18, front at step 0, and the tapes are
//  drawn back to front.
//

namespace {

    constexpr uint8_t Path_Length = 84;
    constexpr uint8_t Path_Spacing = Path_Length / 3;

    const int8_t xPath[Path_Length] = {
          0,   2,   4,   7,   9,  11,  13,  15,  17,  19,  20,  22,  23,  25,  26,  27,  28,  29,  29,  30,  30,
         30,  30,  30,  29,  29,  28,  27,  26,  25,  23,  22,  20,  19,  17,  15,  13,  11,   9,   7,   4,   2,
          0,  -2,  -4,  -7,  -9, -11, -13, -15, -17, -19, -20, -22, -23, -25, -26, -27, -28, -29, -29, -30, -30,
        -30, -30, -30, -29, -29, -28, -27, -26, -25, -23, -22, -20, -19, -17, -15, -13, -11,  -9,  -7,  -4,  -2,
    };

    const int8_t yPath[Path_Length] = {
          9,   9,   9,   9,   9,   8,   8,   8,   7,   7,   7,   6,   6,   5,   5,   4,   3,   3,   2,   1,   1,
          0,  -1,  -1,  -2,  -3,  -3,  -4,  -4,  -5,  -6,  -6,  -7,  -7,  -7,  -8,  -8,  -8,  -9,  -9,  -9,  -9,
         -9,  -9,  -9,  -9,  -9,  -8,  -8,  -8,  -7,  -7,  -7,  -6,  -6,  -5,  -5,  -4,  -3,  -3,  -2,  -1,  -1,
          0,   1,   1,   2,   3,   3,   4,   4,   5,   6,   6,   7,   7,   7,   8,   8,   8,   9,   9,   9,   9,
    };

    constexpr int16_t Centre_X = 64;
    constexpr int16_t Centre_Y = 62;

    int16_t pathIdx[3];
    int8_t pathDir = 0;
    uint8_t pathCounter = 0;

}


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void Game::pause_Init() {

    this->gameState = GameState::Pause;
    this->tapeCursor = this->cookie->getTrack() % 3;

    pathDir = 0;
    pathCounter = 0;

    for (uint8_t i = 0; i < 3; i++) {
        pathIdx[i] = ((i + 3 - this->tapeCursor) % 3) * Path_Spacing;
    }

}


// ----------------------------------------------------------------------------
//  Handle state updates ..
//
void Game::pause() {

    this->gameState = this->savedState;
    this->renderGame(true);
    this->gameState = GameState::Pause;

    if (pathCounter == 0) {

        if (PC::buttons.pressed(BTN_LEFT)) {
            pathDir = -1;
            pathCounter = Path_Spacing;
        }

        if (PC::buttons.pressed(BTN_RIGHT)) {
            pathDir = 1;
            pathCounter = Path_Spacing;
        }

        if (PC::buttons.held(BTN_C, 16)) {
            this->gameState = GameState::Title_Init;
        }

        if (PC::buttons.released(BTN_C)) {
            PC::buttons.pollButtons();
            this->gameState = this->savedState;
        }

        if (PC::buttons.pressed(BTN_A)) {

            this->cookie->setTrack(this->tapeCursor);
            this->cookie->saveCookie();
            this->playTheme(this->cookie->getTrack());

            PC::buttons.pollButtons();
            this->gameState = this->savedState;

        }

    }

    if (pathCounter > 0) {

        pathCounter--;

        for (uint8_t i = 0; i < 3; i++) {

            pathIdx[i] = pathIdx[i] - pathDir;

            if (pathIdx[i] < 0) {
                pathIdx[i] = pathIdx[i] + Path_Length;
            }

            if (pathIdx[i] >= Path_Length) {
                pathIdx[i] = pathIdx[i] - Path_Length;
            }

        }

        if (pathCounter == 0) {

            this->tapeCursor = (this->tapeCursor + 3 + pathDir) % 3;
            this->playTheme(this->tapeCursor);

        }

    }


    // ----------------------------------------------------------------------------
    //  Render the state ..

    panel(10, 30, 108, 70, 3, 1, 7);
    PD::printCentred(64, 34, "Paused - pick a tape", 7);

    if (pathCounter == 0) {
        PD::drawBitmap(16, 61, Images::Arrow_Left);
        PD::drawBitmap(108, 61, Images::Arrow_Right);
    }

    {
        // Back to front: the lower on the screen, the nearer.

        uint8_t order[3] = { 0, 1, 2 };

        for (uint8_t i = 0; i < 2; i++) {
            for (uint8_t j = 0; j < 2 - i; j++) {
                if (yPath[pathIdx[order[j]]] > yPath[pathIdx[order[j + 1]]]) {
                    const uint8_t t = order[j];
                    order[j] = order[j + 1];
                    order[j + 1] = t;
                }
            }
        }

        for (uint8_t i = 0; i < 3; i++) {

            const uint8_t tape = order[i];
            const uint8_t *image = Images::Tapes[tape];

            PD::drawBitmap(Centre_X + xPath[pathIdx[tape]] - PD::width(image) / 2,
                           Centre_Y + yPath[pathIdx[tape]] - PD::height(image) / 2,
                           image);

        }
    }

    PD::printCentred(64, 87, "A: play   Hold START: quit", 6);

}
