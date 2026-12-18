#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  How to play. The original showed five full-screen pictures from the SD
//  card (and read them aloud); the words are here as text, a page at a time,
//  beside the same border. LEFT and RIGHT turn the pages, A goes on, B goes
//  back to the title.
//

namespace {

    constexpr uint8_t Page_Count = 6;

    const char * const pages[Page_Count] = {

        "EUCHRE\n"
        "\n"
        "Four players, two teams.\n"
        "Partners sit opposite:\n"
        "you and the top player\n"
        "are Team Alpha.\n"
        "\n"
        "Each player is dealt five\n"
        "cards from a deck of 9s,\n"
        "10s, Jacks, Queens, Kings\n"
        "and Aces. The next card\n"
        "is turned up.\n"
        "\n"
        "The first team to reach\n"
        "10 points wins.",

        "BIDDING\n"
        "\n"
        "From the left of the\n"
        "dealer, each player can\n"
        "pass, or make the turned\n"
        "up card's suit trumps -\n"
        "with their partner, or\n"
        "alone, without the help\n"
        "of their partner.\n"
        "\n"
        "If trumps are made, the\n"
        "dealer picks up the card\n"
        "and discards another.",

        "If all four pass, the\n"
        "card is turned down and\n"
        "each player in turn can\n"
        "name any suit as trumps.\n"
        "If all pass again, the\n"
        "cards are dealt again.\n"
        "\n"
        "Stick the dealer: the\n"
        "dealer may not pass in\n"
        "the second round.",

        "CARD RANKINGS\n"
        "\n"
        "9 is low and Ace high.\n"
        "The Jack of trumps is\n"
        "the Right Bower, the best\n"
        "card; the other Jack of\n"
        "its colour, the Left\n"
        "Bower, is the next best.",

        "GAME PLAY\n"
        "\n"
        "The player left of the\n"
        "dealer leads a card. The\n"
        "others must follow suit\n"
        "if they can; if not, any\n"
        "card may be played.\n"
        "\n"
        "The highest trump wins\n"
        "the trick, or if none\n"
        "was played, the highest\n"
        "card of the suit led.\n"
        "The winner leads next.",

        "SCORING\n"
        "\n"
        "If the team that made\n"
        "trumps wins:\n"
        "3 or 4 tricks: 1 point\n"
        "all 5 tricks: 2 points,\n"
        "a march\n"
        "5 tricks alone: 4 points\n"
        "\n"
        "If they win only 0, 1 or\n"
        "2 tricks, they are\n"
        "euchred: the other team\n"
        "scores 2 points.\n"
        "\n"
        "Good luck!",

    };

}


void Game::instructions_Init() {

    this->gameState = GameState::Instructions_00;
    this->page = 0;

}

void Game::instructions() {

    if (PC::buttons.pressed(BTN_B) || PC::buttons.pressed(BTN_C)) {

        this->gameState = GameState::Title_Init;
        return;

    }

    if (PC::buttons.pressed(BTN_LEFT) && this->page > 0) {

        this->page--;

    }

    if (PC::buttons.pressed(BTN_RIGHT) || PC::buttons.pressed(BTN_A)) {

        if (this->page < Page_Count - 1) {
            this->page++;
        }
        else if (PC::buttons.pressed(BTN_A)) {
            this->gameState = GameState::Title_Init;
            return;
        }

    }


    // Render the page ..

    PD::clear(0);
    PD::drawBitmap(0, 0, Images::Border_Instructions);
    PD::print(27, 3, pages[this->page], 7);

    // The page's place, and the way on.

    for (uint8_t i = 0; i < Page_Count; i++) {
        PD::fillRect(53 + (i * 6), 122, 4, 3, i == this->page ? 9 : 5);
    }

    if (this->page > 0) PD::drawBitmap(28, 120, Images::Arrow_Left);
    if (this->page < Page_Count - 1) PD::drawBitmap(120, 120, Images::Arrow_Right);

}
