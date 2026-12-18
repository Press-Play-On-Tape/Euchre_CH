#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The game's options: one player or two (and where the second sits), and
//  the four house rules and helps. The original drew this over its first
//  instructions page from the SD card; here the left border is kept and the
//  rest written in.
//
//  dialogCursor: 0 one player, 1 two players, 2 .. 4 the second player's seat
//  (top, left, right), 5 .. 8 the check boxes. bidCursor remembers which of
//  0 .. 4 the cursor came down from.
//
void Game::selection_Init() {

    this->gameState = GameState::Selection;
    this->dialogCursor = this->cookie->getNumberOfPlayers() - 1;
    this->bidCursor = 0;

}


namespace {

    constexpr int16_t Left = 27;                    // right of the border

    // The seats round the table, and their check boxes.
    constexpr int16_t TableX = 76;
    constexpr int16_t Seats_Y = 16;                  // the top of the top seat

    constexpr int16_t Options_Y = 83;
    constexpr int16_t Options_Step = 9;

}


void Game::selection() {

    // Handle player actions ..

    if (PC::buttons.pressed(BTN_B)) {

        this->cookie->saveCookie();
        this->gameState = GameState::Title_Init;
        return;

    }

    if (PC::buttons.pressed(BTN_A)) {

        switch (this->dialogCursor) {

            case 0:
                this->cookie->setNumberOfPlayers(1);
                this->cookie->saveCookie();
                this->gameState = GameState::Game_Init;
                break;

            case 1:
                this->cookie->setNumberOfPlayers(2);
                this->cookie->saveCookie();
                this->gameState = GameState::Game_Init;
                break;

            case 2:
                this->cookie->setPlayer2Pos(2);
                break;

            case 3:
                this->cookie->setPlayer2Pos(1);
                break;

            case 4:
                this->cookie->setPlayer2Pos(3);
                break;

            case 5:
                this->cookie->setStickIt(!this->cookie->getStickIt());
                break;

            case 6:
                this->cookie->setShowWinner(!this->cookie->getShowWinner());
                break;

            case 7:
                this->cookie->setHighlightPlayable(!this->cookie->getHighlightPlayable());
                break;

            case 8:
                this->cookie->setShowHands(!this->cookie->getShowHands());
                break;

        }

    }

    if (PC::buttons.pressed(BTN_UP)) {

        switch (this->dialogCursor) {

            case 2:
                this->dialogCursor = 1;
                break;

            case 3 ... 4:
                this->dialogCursor = 2;
                break;

            case 5:
                this->dialogCursor = this->bidCursor;
                break;

            case 6 ... 8:
                this->dialogCursor--;
                break;

            default: break;

        }

    }

    if (PC::buttons.pressed(BTN_DOWN)) {

        switch (this->dialogCursor) {

            case 0:
                this->bidCursor = this->dialogCursor;
                this->dialogCursor = 5;
                break;

            case 1:
                this->dialogCursor = 2;
                break;

            case 2 ... 4:
                this->bidCursor = this->dialogCursor;
                this->dialogCursor = 5;
                break;

            case 5 ... 7:
                this->dialogCursor++;
                break;

            default: break;

        }

    }

    if (PC::buttons.pressed(BTN_LEFT)) {

        switch (this->dialogCursor) {

            case 1:
                this->dialogCursor = 0;
                this->bidCursor = 0;
                this->cookie->setNumberOfPlayers(1);
                break;

            case 2:
                this->dialogCursor = 3;
                this->bidCursor = 3;
                break;

            case 4:
                this->dialogCursor = 2;
                this->bidCursor = 2;
                break;

            default: break;

        }

    }

    if (PC::buttons.pressed(BTN_RIGHT)) {

        switch (this->dialogCursor) {

            case 0:
                this->dialogCursor = 1;
                this->cookie->setNumberOfPlayers(2);
                break;

            case 3:
                this->dialogCursor = 2;
                this->bidCursor = 2;
                break;

            case 2:
                this->dialogCursor = 4;
                this->bidCursor = 4;
                break;

            default: break;

        }

    }


    // Render the page ..

    PD::clear(0);
    PD::drawBitmap(0, 0, Images::Border_Instructions);

    this->renderButton(Left, 3, 46, "One Player", this->dialogCursor == 0);
    this->renderButton(Left + 50, 3, 49, "Two Players", this->dialogCursor == 1);


    // Where the second player sits ..

    const bool two = this->cookie->getNumberOfPlayers() == 2;
    const uint8_t pos = this->cookie->getPlayer2Pos();

    // The seats as a cross, placed by their sizes: the top one, the left and
    // right either side of the middle, yours at the bottom with "You" beside
    // it. The other three have their check boxes on the outside (the top
    // one's on its right).

    const uint8_t *seatTop = two ? Images::Seat_Top : Images::Seat_Top_Disabled;
    const uint8_t *seatLeft = two ? Images::Seat_Left : Images::Seat_Left_Disabled;
    const uint8_t *seatRight = two ? Images::Seat_Right : Images::Seat_Right_Disabled;
    const uint8_t *seatBot = two ? Images::Seat_Bot : Images::Seat_Bot_Disabled;

    const int16_t sideH = PD::height(seatLeft) > PD::height(seatRight) ? PD::height(seatLeft) : PD::height(seatRight);

    const int16_t topX = TableX - PD::width(seatTop) / 2;
    const int16_t topY = Seats_Y;
    const int16_t sideY = topY + PD::height(seatTop) + 2;
    const int16_t leftX = TableX - 14 - PD::width(seatLeft);
    const int16_t leftY = sideY + (sideH - PD::height(seatLeft)) / 2;
    const int16_t rightX = TableX + 14;
    const int16_t rightY = sideY + (sideH - PD::height(seatRight)) / 2;
    const int16_t botX = TableX - PD::width(seatBot) / 2;
    const int16_t botY = sideY + sideH + 2;

    PD::drawBitmap(topX, topY, seatTop);
    PD::drawBitmap(leftX, leftY, seatLeft);
    PD::drawBitmap(rightX, rightY, seatRight);
    PD::drawBitmap(botX, botY, seatBot);

    {
        const int16_t boxX[3] = { (int16_t)(topX + PD::width(seatTop) + 3), (int16_t)(leftX - 10), (int16_t)(rightX + PD::width(seatRight) + 3) };    // seat 2 (top), 1 (left), 3 (right)
        const int16_t boxY[3] = { (int16_t)(topY + PD::height(seatTop) / 2 - 3), (int16_t)(leftY + PD::height(seatLeft) / 2 - 3), (int16_t)(rightY + PD::height(seatRight) / 2 - 3) };
        const uint8_t seat[3] = { 2, 1, 3 };

        for (uint8_t i = 0; i < 3; i++) {

            const bool selected = two && this->dialogCursor == i + 2;

            // One player: every seat box disabled, whichever seat is saved.

            const uint8_t *box = !two ? Images::Checkbox_Disabled : (pos == seat[i] ? Images::Checkbox_Checked : Images::Checkbox_Empty);
            PD::drawBitmap(boxX[i], boxY[i], box, 0, selected ? Images::Remap_Orange : nullptr);

        }

        PD::print(botX + PD::width(seatBot) + 3, botY + (PD::height(seatBot) - 5) / 2, "You", two ? 7 : 5);     // beside your seat

        // Where player 2 sits, under the seats: two players only.

        if (two) {
            static const char * const where[4] = { "", "Player 2 sits left", "Player 2 is partner", "Player 2 sits right" };
            PD::printCentred(TableX, botY + PD::height(seatBot) + 4, where[pos], 7);
        }
    }


    // The house rules and helps ..

    {
        static const char * const labels[4] = { "Stick the dealer", "Show the winner", "Highlight playable", "Show all hands" };
        const bool checked[4] = { this->cookie->getStickIt(), this->cookie->getShowWinner(), this->cookie->getHighlightPlayable(), this->cookie->getShowHands() };

        for (uint8_t i = 0; i < 4; i++) {

            const int16_t y = Options_Y + (i * Options_Step);
            const bool selected = this->dialogCursor == i + 5;

            PD::drawBitmap(Left + 2, y, checked[i] ? Images::Checkbox_Checked : Images::Checkbox_Empty, 0, selected ? Images::Remap_Orange : nullptr);
            PD::print(Left + 13, y + 1, labels[i], selected ? 9 : 7);

        }
    }

    PD::print(Left + 2, 122, "A: choose   B: back", 7);       // under the check boxes; always there, so white

}
