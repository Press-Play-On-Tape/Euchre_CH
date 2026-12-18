#include "Euchre.h"
#include "utils/Utils.h"
#include "utils/Palettes.h"


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Scramble_CH's (Dark Trails')
//  pictures and animation, in the screen's pixels and its own palette
//  (Palettes::Splash, loaded in setup()). The game's palette comes in when
//  it is left.
//
void Game::splashScreen_Init() {

    this->splashScreenVariables.buttonCounter = 16;
    this->gameState = GameState::Splash;

}

void Game::splashScreen() {

    // Decrease button counter that prevents you skipping straight over PPOt splash ..

    if (this->splashScreenVariables.buttonCounter > 0) this->splashScreenVariables.buttonCounter--;

    bool justPressed = (this->splashScreenVariables.buttonCounter > 0 ? false : PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B) || PC::buttons.pressed(BTN_C));

    if (justPressed) {

        rndSeed(micros() ^ PC::frameCount);
        pal::init(Palettes::Game);
        pal::setCycling(false);
        this->gameState = GameState::Title_Init;

    }


    //  Render the state ..

    constexpr int16_t CentreY = 32;

    PD::drawBitmap(32, CentreY + 17, Images::Splash_PPOT);

    uint8_t y = 17;

    switch (PC::frameCount % 48) {

        case 12 ... 23:
            y = 30;
            /*-fallthrough*/

        case 0 ... 11:
            PD::drawBitmap(91, CentreY + 25, Images::Splash_Arrow);
            break;

        case 24 ... 35:
            y = 31;
            break;

        default: // 36 ... 47:
            y = 32;
            break;

    }

    // At y = 17 the dot sits on the tape's border, so it is not drawn.

    if (y != 17) gfx_pixel(52, CentreY + y, Palettes::SplashColour::White);

    if (y % 2 == 0) {
        PD::drawBitmap(45, CentreY + 28, Images::Splash_Spindle);
    }

}
