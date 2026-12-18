#include "Euchre.h"
#include "utils/Utils.h"
#include "sounds/Sounds.h"
#include "utils/Palettes.h"

bool GameCookie::dirty = false;


void Game::setup(GameCookie *cookie) {

    this->cookie = cookie;

    // Sound is on; whether the music, the effects or both play is the
    // player's choice on the title (cookie->getSFX()), checked in playTheme()
    // and playSpeech().

    audio::begin(Sounds::EFFECTS, sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]), true);

    #if DEBUG_JUMP
        // A test switch (src/utils/Enums.h): no splash, so its palette goes now.
        pal::init(Palettes::Game);
        this->gameState = GameState::Game_Init;
    #endif

}

void Game::loop() {

    PC::buttons.pollButtons();

    switch (this->gameState) {

        case GameState::Splash_Init:
            this->splashScreen_Init();
            [[fallthrough]];

        case GameState::Splash:
            PD::clear(0);
            this->splashScreen();
            break;

        case GameState::Title_Init:
            this->title_Init();
            [[fallthrough]];

        case GameState::Title:
            this->title();
            break;

        case GameState::Selection_Init:
            this->selection_Init();
            [[fallthrough]];

        case GameState::Selection:
            this->selection();
            break;

        case GameState::Swap_Init:
            this->swap_Init();
            [[fallthrough]];

        case GameState::Swap:
            this->swap();
            break;

        case GameState::Pause_Init:
            this->pause_Init();
            [[fallthrough]];

        case GameState::Pause:
            this->pause();
            break;

        case GameState::Game_Init:
            this->game_Init();
            [[fallthrough]];

        case GameState::Game_NewHand_Init ... GameState::GameOver:
            this->game();
            break;

        case GameState::Instructions_Init:
            this->instructions_Init();
            [[fallthrough]];

        case GameState::Instructions_00 ... GameState::Instructions_04:
            this->instructions();
            break;

        default: break;

    }

}
