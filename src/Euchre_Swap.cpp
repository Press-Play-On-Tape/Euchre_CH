#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Two players: hand the console over. The screen says whose turn it is and
//  what to do, and shows the last trick and this one so far.
//
void Game::swap_Init() {

    this->gameState = GameState::Swap;

}

void Game::swap() {

    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) {

        this->gameState = this->savedState;
        this->firstValidCard(this->gameStatus.getCurrentPlayer());

    }


    // The table's two colours, and the arrow to the one now playing ..

    const bool player2 = this->gameStatus.getPlayerView() != 0;

    PD::fillRect(0, 0, 64, 128, player2 ? 3 : 1);
    PD::fillRect(64, 0, 64, 128, player2 ? 1 : 3);
    PD::drawBitmap(46, 14, player2 ? Images::Swap_01 : Images::Swap_00);


    // Render caption ..

    {
        static const char * const captions[6] = { "discard a card", "lead a card", "follow the lead", "your bid", "redeal", "" };

        PD::printCentred(64, 48, player2 ? "Player 2" : "Player 1", 7);
        PD::printCentred(64, 56, captions[static_cast<uint8_t>(this->swapCaption)], 7);
    }


    // The last trick, and this one ..

    uint8_t prevCount = 0;
    uint8_t thisCount = 0;

    for (uint8_t i = 0; i < 4; i++) {

        if (this->gameStatus.getLastHand(i).getCardIndex() != Cards::NoCard) prevCount++;
        if (this->gameStatus.getCurrentHand(i).getCardIndex() != Cards::NoCard) thisCount++;

    }

    constexpr int16_t Step = 9;
    constexpr int16_t CardsY = 84;

    if (prevCount > 0) {

        PD::printCentred(32, CardsY - 8, "Last trick", 7);

        int16_t x = 32 - ((prevCount - 1) * Step + Layout::Card_Width) / 2;

        for (uint8_t i = 0; i < 4; i++) {

            if (this->gameStatus.getLastHand(i).getCardIndex() != Cards::NoCard) {

                this->renderCard(Orientation::Bottom, this->gameStatus.getLastHand(i), x, CardsY, false, true, CardMode::Normal);
                x = x + Step;

            }

        }

    }

    if (thisCount > 0) {

        PD::printCentred(96, CardsY - 8, "This trick", 7);

        int16_t x = 96 - ((thisCount - 1) * Step + Layout::Card_Width) / 2;

        for (uint8_t i = 0; i < 4; i++) {

            if (this->gameStatus.getCurrentHand(i).getCardIndex() != Cards::NoCard) {

                this->renderCard(Orientation::Bottom, this->gameStatus.getCurrentHand(i), x, CardsY, false, true, CardMode::Normal);
                x = x + Step;

            }

        }

    }

    if (PC::frameCount % 32 < 20) PD::printCentred(64, 120, "Press A", 7);

}
