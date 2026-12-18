#include "Euchre.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The table, laid out again for 128 x 128 (the original's was 220 x 176).
//
//  The seats go round from the player looking at the screen: 0 the bottom,
//  1 the left, 2 the top, 3 the right (positions[] in renderGame() gives the
//  player sitting in each). Their cards, chips, speech and bids are placed
//  from the tables here.
//

namespace {

    // The top hand's trick count, under its rightmost card (count: cards held, at least 1).
    inline int16_t topTricksX(uint8_t count) {
        return 65 + ((count - 1) * Layout::Top_Step + Layout::Card_Width) / 2 - Layout::Card_Width + (Layout::Card_Width - 7) / 2;
    }

    // The speech bubbles (Bubble_Bottom, _Left, _Top, _Right).
    constexpr int16_t Bubble_X[4] = {  17,  14,  74,  75 };
    constexpr int16_t Bubble_Y[4] = {  80,  70,  13,  70 };

    // The trumps the bidder called, beside their hand.
    constexpr int16_t Bid_X[4] = {  98,   1,  42,  97 };
    constexpr int16_t Bid_Y[4] = { 118,  28,  13,  30 };

    // The dealer's card, turned up for the first round of bids and down for
    // the second.
    constexpr int16_t DealerCard_X = 54;
    constexpr int16_t DealerCard_Y = 44;

    // The end of a hand: the big score.
    constexpr int16_t Points_X = 104;
    constexpr int16_t Points_Y = 82;

    const uint8_t *bubbles[4] = { Images::Bubble_Bottom, Images::Bubble_Left, Images::Bubble_Top, Images::Bubble_Right };

    const char * const suitNames[4] = { "Spades", "Clubs", "Diamonds", "Hearts" };

}


void Game::renderSuit(int16_t x, int16_t y, CardSuit suit, bool side, uint8_t flip) {

    if (suit == CardSuit::None) return;

    PD::drawBitmap(x, y, side ? Images::Suits_Side[static_cast<uint8_t>(suit)] : Images::Suits[static_cast<uint8_t>(suit)], flip);

}

void Game::renderCard(Orientation orientation, Card card, int16_t x, int16_t y, bool raise, bool showCards, CardMode cardMode) {

    if (raise) y = y - Layout::Bottom_Raise;

    const CardSuit suit = card.getSuit(CardSuit::None);
    const uint8_t number = card.getNumber() - Cards::Nine;
    const uint8_t *remap = (suit == CardSuit::Diamonds || suit == CardSuit::Hearts) ? Images::Remap_Red : nullptr;

    switch (orientation) {

        case Orientation::Bottom:
        case Orientation::Top:

            if (showCards) {

                // The index in the top left corner, and turned round in the
                // bottom right: the top hand shows only that one. Ranks share a
                // left edge (the 10 is wider), mirrored in the turned corner.

                const uint8_t *rank = Images::Ranks[number];
                const int16_t w = PD::width(rank);

                PD::drawBitmap(x, y, Images::Card_Fronts[static_cast<uint8_t>(cardMode)]);
                PD::drawBitmap(x + 3, y + 2, rank, 0, remap);
                this->renderSuit(x + 2, y + 8, suit);
                PD::drawBitmap(x + Layout::Card_Width - 3 - w, y + Layout::Card_Height - 7, rank, SPR_FLIP_V | SPR_FLIP_H, remap);
                this->renderSuit(x + Layout::Card_Width - 7, y + Layout::Card_Height - 14, suit, false, SPR_FLIP_V | SPR_FLIP_H);

            }
            else {

                PD::drawBitmap(x, y, Images::Card_Back);

            }

            break;

        case Orientation::Left:
        case Orientation::Right:

            if (showCards) {

                // A quarter turn: the left hand shows the index at the card's
                // right end, the right hand the one at its left.

                const uint8_t *rank = Images::Ranks_Side[number];
                const int16_t h = PD::height(rank);

                PD::drawBitmap(x, y, Images::Card_Front_Side);
                PD::drawBitmap(x + Layout::Card_Height - 7, y + 3, rank, 0, remap);
                this->renderSuit(x + Layout::Card_Height - 14, y + 2, suit, true);
                PD::drawBitmap(x + 2, y + Layout::Card_Width - 3 - h, rank, SPR_FLIP_V | SPR_FLIP_H, remap);
                this->renderSuit(x + 8, y + Layout::Card_Width - 7, suit, true, SPR_FLIP_V | SPR_FLIP_H);

            }
            else {

                PD::drawBitmap(x, y, Images::Card_Back_Side);

            }

            break;

    }

}

void Game::renderToken(int16_t x, int16_t y, const uint8_t *token, uint8_t value) {

    PD::drawBitmap(x, y, token);
    PD::printNumber(x + PD::width(token) / 2, y + 1, value, 7);

}

void Game::renderButton(int16_t x, int16_t y, int16_t w, const char *label, bool selected, bool enabled) {

    if (selected) {
        fillRound(x, y, w, 9, 2, 2);
        roundRect(x, y, w, 9, 2, 9);
    }
    else {
        fillRound(x, y, w, 9, 2, 7);
        roundRect(x, y, w, 9, 2, 6);
    }

    PD::printCentred(x + w / 2, y + 2, label, selected ? 7 : (enabled ? 5 : 6));

}

void Game::renderGame(bool pause) {

    PD::clear(this->gameStatus.getPlayerView() == 0 ? 3 : 1);

    if (this->cookie->getNumberOfPlayers() == 1) {
        PD::drawBitmap(19, 53, Images::Watermark);
    }


    // Highlight players card?

    bool highlightCard = false;

    switch (this->gameState) {

        case GameState::Game_DealerExtraCard:
            if (this->isHuman(this->gameStatus.getDealer() % 4)) {
                highlightCard = true;
            }
            break;

        case GameState::Game_LeadCard ... GameState::Game_Follow_03:
            if (this->isHuman(this->gameStatus.getCurrentPlayer())) {
                highlightCard = true;
            }
            break;

        default: break;

    }


    // Who sits where: the player looking at the screen at the bottom ..

    uint8_t positions[4] = { 0, 0, 0, 0 };

    if (this->cookie->getNumberOfPlayers() > 1) {

        if (this->gameStatus.getPlayerView() != 0) {

            positions[0] = this->cookie->getPlayer2Pos();

        }

    }

    positions[1] = (positions[0] + 1) % 4;
    positions[2] = (positions[0] + 2) % 4;
    positions[3] = (positions[0] + 3) % 4;

    // The top hand called: its call goes in the top right corner, and the
    // Trumps disc down to the bottom right (renderFinalBid, renderTrumps).

    const bool topCalled = this->hands[positions[2]].isBidWinner();


    // Render Hands ---------------------------------------------------------------------------------------

    switch (this->gameState) {

        case GameState::Game_NewHand_00 ... GameState::Game_EndOfTrick:
            {
                // Seat 0, the player's own hand along the bottom.

                const uint8_t count0 = this->hands[positions[0]].getCardsInHand();
                const int16_t x0 = 64 - ((count0 - 1) * Layout::Bottom_Step + Layout::Card_Width) / 2;

                for (uint8_t i = 0; i < count0; i++) {

                    const int16_t x = x0 + (i * Layout::Bottom_Step);

                    switch (this->gameState) {

                        case GameState::Game_Follow_01 ... GameState::Game_Follow_03:

                            if (this->isHuman(this->gameStatus.getCurrentPlayer()) && this->counter == 0) {

                                CardSuit suitLed = this->gameStatus.getSuitLed();
                                uint8_t canPlay = !this->cookie->getHighlightPlayable() ? true : this->gameStatus.getFirstPlayer() != positions[0] && !(this->hands[positions[0]].getCard(i).getSuit(this->gameStatus.getTrumps()) != suitLed && this->hands[positions[0]].hasSuit(suitLed, this->gameStatus.getTrumps()));
                                this->renderCard(Orientation::Bottom, this->hands[positions[0]].getCard(i), x, Layout::Bottom_Y, this->bidCursor == i && highlightCard, true, !(this->cookie->getHighlightPlayable() && canPlay) ? CardMode::Disabled : CardMode::Normal);

                            }
                            else {

                                this->renderCard(Orientation::Bottom, this->hands[positions[0]].getCard(i), x, Layout::Bottom_Y, false, true, CardMode::Normal);

                            }
                            break;

                        default:

                            this->renderCard(Orientation::Bottom, this->hands[positions[0]].getCard(i), x, Layout::Bottom_Y, this->bidCursor == i && highlightCard, true, CardMode::Normal);
                            break;

                    }

                }


                // Seat 1, on the left: the first card at the top.

                if (this->isPlayingThisHand(positions[1])) {

                    const uint8_t count = this->hands[positions[1]].getCardsInHand();
                    const int16_t y1 = Layout::Side_Y - ((count - 1) * Layout::Side_Step + Layout::Card_Width) / 2;

                    for (uint8_t i = 0; i < count; i++) {

                        this->renderCard(Orientation::Left, this->hands[positions[1]].getCard(i), Layout::Left_X, y1 + (i * Layout::Side_Step), false, this->cookie->getShowHands(), CardMode::Normal);

                    }

                }


                // Seat 2, across the table: the first card on the right.

                if (this->isPlayingThisHand(positions[2])) {

                    const uint8_t count = this->hands[positions[2]].getCardsInHand();
                    const int16_t x2 = 65 + ((count - 1) * Layout::Top_Step + Layout::Card_Width) / 2 - Layout::Card_Width;     // centred, then 1 px right

                    for (uint8_t i = 0; i < count; i++) {

                        this->renderCard(Orientation::Top, this->hands[positions[2]].getCard(i), x2 - (i * Layout::Top_Step), Layout::Top_Y, false, this->cookie->getShowHands(), CardMode::Normal);

                    }

                }


                // Seat 3, on the right: the first card at the bottom.

                if (this->isPlayingThisHand(positions[3])) {

                    const uint8_t count = this->hands[positions[3]].getCardsInHand();
                    const int16_t y3 = Layout::Side_Y + ((count - 1) * Layout::Side_Step + Layout::Card_Width) / 2 - Layout::Card_Width;

                    for (uint8_t i = 0; i < count; i++) {

                        this->renderCard(Orientation::Right, this->hands[positions[3]].getCard(i), Layout::Right_X, y3 - (i * Layout::Side_Step), false, this->cookie->getShowHands(), CardMode::Normal);

                    }

                }


                // The dealer's chip, and each player's tricks once play starts ..

                // Each hand's trick count sits beside it and follows it as it
                // shrinks: yours left of your cards, the side hands' below their
                // cards against the edge, the top hand's below its rightmost card.
                // The dealer's chip takes the trick count's place until that shows,
                // then moves out of its way: up for yours, down for the top hand's,
                // inwards beside it for the side hands'.

                bool playing = false;

                switch (this->gameState) {
                    case GameState::Game_StartPlay ... GameState::Game_EndOfHand:
                        playing = true;
                        break;
                    default: break;
                }

                for (uint8_t seat = 0; seat < 4; seat++) {

                    uint8_t count = this->hands[positions[seat]].getCardsInHand();
                    if (count == 0) count = 1;

                    int16_t x = 0, y = 0;           // the trick count
                    int16_t dx = 0, dy = 8;         // where the dealer's chip goes when it shows

                    switch (seat) {

                        case 0:     // left of your cards, 3 px off
                            x = 64 - ((count - 1) * Layout::Bottom_Step + Layout::Card_Width) / 2 - 10;
                            y = 120;
                            dy = -8;
                            break;

                        case 1:     // under the left hand, at the edge
                            x = 1;
                            y = Layout::Side_Y - ((count - 1) * Layout::Side_Step + Layout::Card_Width) / 2 + (count - 1) * Layout::Side_Step + Layout::Card_Width + 3;
                            dx = 8; dy = 0;         // beside it, inwards
                            break;

                        case 2:     // under the top hand's rightmost card
                            x = topTricksX(count);
                            y = Layout::Top_Y + Layout::Card_Height + 1;
                            break;

                        case 3:     // under the right hand, at the edge
                            x = 120;
                            y = Layout::Side_Y + ((count - 1) * Layout::Side_Step + Layout::Card_Width) / 2 + 3;
                            dx = -8; dy = 0;        // beside it, inwards
                            break;

                    }

                    const bool tricksShown = playing && (seat == 0 || this->isPlayingThisHand(positions[seat]));

                    if (this->gameStatus.getDealer() == positions[seat]) {
                        PD::drawBitmap(tricksShown ? x + dx : x, tricksShown ? y + dy : y, Images::Dealer);
                    }

                    if (tricksShown) {
                        this->renderToken(x, y, Images::Token_Tricks, this->gameStatus.getTricks(positions[seat]));
                    }

                }

            }

            break;

        default: break;

    }


    // Dealer card

    if (!pause) {

        if (this->dealerCard.getCardIndex() != Cards::NoCard) {

            switch (this->gameState) {

                case GameState::Game_DealerCard ... GameState::Game_Bid_03:
                    this->renderCard(Orientation::Bottom, this->dealerCard, DealerCard_X, DealerCard_Y, false, true, CardMode::Normal);
                    break;

                case GameState::Game_Open_Bid_00 ... GameState::Game_Open_Bid_03:
                    this->renderCard(Orientation::Left, this->dealerCard, DealerCard_X - 4, DealerCard_Y + 4, false, false, CardMode::Normal);
                    break;

                default: break;

            }

        }


        // Render Played Cards, in the order they were played -------------------------------------------

        if (this->gameState != GameState::GameOver) {

            for (uint8_t i = this->gameStatus.getFirstPlayer(); i < this->gameStatus.getFirstPlayer() + 4; i++) {

                for (uint8_t j = 0; j < 4; j++) {

                    if (i % 4 == positions[j]) {
                        this->renderPlayedCard(Layout::Played_X[j], Layout::Played_Y[j], positions[j]);
                    }

                }

            }

        }


        // Bid?

        switch (this->gameState) {

            case GameState::Game_Bid_00:
            case GameState::Game_Bid_01:
            case GameState::Game_Bid_02:
            case GameState::Game_Bid_03:
                {
                    uint8_t offset = (static_cast<uint8_t>(this->gameState) - static_cast<uint8_t>(GameState::Game_Bid_00) + 1) % 4;
                    this->renderBids(positions);
                    if (this->isHuman((this->gameStatus.getDealer() + offset) % 4)) {

                        this->renderPlayerBid();

                    }

                }
                break;

            case GameState::Game_Open_Bid_00:
            case GameState::Game_Open_Bid_01:
            case GameState::Game_Open_Bid_02:
            case GameState::Game_Open_Bid_03:
                {
                    uint8_t offset = (static_cast<uint8_t>(this->gameState) - static_cast<uint8_t>(GameState::Game_Open_Bid_00) + 1) % 4;
                    this->renderBids(positions);
                    if (this->isHuman((this->gameStatus.getDealer() + offset) % 4) && this->counter == 0) {
                        this->renderPlayerSecondBid();
                    }

                }
                break;

            case GameState::Game_DealerExtraCard:
                this->renderSoreboard(Constants::AllWinners, Constants::AllWinners, true, true);
                this->renderTrumps(this->gameStatus.getTrumps(), topCalled && !this->isHuman(this->gameStatus.getDealer() % 4));
                if (this->isHuman(this->gameStatus.getDealer() % 4)) {
                    this->renderPrompt("Discard a card");
                }
                else {
                    this->renderFinalBid(positions);
                }
                break;

            case GameState::Game_LeadCard ... GameState::Game_Follow_03:
                this->renderSoreboard(Constants::AllWinners, Constants::AllWinners, true, true);
                this->renderTrumps(this->gameStatus.getTrumps(), topCalled);
                this->renderFinalBid(positions);
                if (this->isHuman(this->gameStatus.getCurrentPlayer()) && this->counter == 0) {
                    this->renderPrompt("Play a card");
                }
                break;

            case GameState::Game_EndOfTrick:
                {
                    uint8_t winner = this->gameStatus.whoWon();
                    this->renderFinalBid(positions);
                    this->renderSoreboard(winner, Constants::AllWinners, PC::frameCount % 32 < 16, true);
                    this->renderTrumps(this->gameStatus.getTrumps(), topCalled);
                    this->renderTrickOver(positions, winner);
                    this->counter = 1;
                }
                break;

            case GameState::Game_EndOfHand:
            case GameState::GameOver:
                {
                    uint8_t pointsWinner = 0;
                    uint8_t trickWinner = this->gameStatus.whoWon();

                    if (this->bidWinner() == 0 || this->bidWinner() == 2) {

                        pointsWinner = this->gameStatus.getTricks0and2() <= 2 ? 1 : 0;

                    }

                    if (this->bidWinner() == 1 || this->bidWinner() == 3) {

                        pointsWinner = this->gameStatus.getTricks1and3() <= 2 ? 0 : 1;

                    }

                    this->renderSoreboard(trickWinner, pointsWinner, PC::frameCount % 32 < 16, PC::frameCount % 32 < 16);
                    this->renderTrumps(this->gameStatus.getTrumps());

                    if (this->gameState == GameState::Game_EndOfHand) {
                        this->renderHandOver(pointsWinner);
                    }
                    else {
                        this->renderGameOver(pointsWinner);
                    }

                }
                break;

            default: break;

        }

    }

}

void Game::renderPlayedCard(int16_t x, int16_t y, uint8_t position) {

    if (this->gameStatus.getCurrentHand(position).getNumber() != Cards::NoCard) {
        this->renderCard(Orientation::Bottom, this->gameStatus.getCurrentHand(position), x, y, false, true, !(this->gameStatus.isPlayerWinning(position) && this->cookie->getShowWinner()) ? CardMode::Normal : CardMode::Highlighted);
    }

}


// ----------------------------------------------------------------------------
//  The score, top left: each team's tricks this hand (red) and points (gold).
//  The winner's flash, as the original's did.
//
void Game::renderSoreboard(uint8_t tricksWinner, uint8_t pointsWinner, bool showTrick, bool showHand) {

    const bool alphaTricks = tricksWinner == Constants::AllWinners || ((tricksWinner == 0 || tricksWinner == 2) && showTrick) || tricksWinner == 1 || tricksWinner == 3;
    const bool alphaPoints = pointsWinner == Constants::AllWinners || ((pointsWinner == 0 || pointsWinner == 2) && showHand)  || pointsWinner == 1 || pointsWinner == 3;
    const bool betaTricks  = tricksWinner == Constants::AllWinners || ((tricksWinner == 1 || tricksWinner == 3) && showTrick) || tricksWinner == 0 || tricksWinner == 2;
    const bool betaPoints  = pointsWinner == Constants::AllWinners || ((pointsWinner == 1 || pointsWinner == 3) && showHand)  || pointsWinner == 0 || pointsWinner == 2;

    PD::print(1, 2, "Alpha", 7);
    PD::print(1, 10, "Beta", 7);

    if (alphaTricks) this->renderToken(21, 1, Images::Token_Tricks, this->gameStatus.getTricks0and2());
    if (alphaPoints) this->renderToken(29, 1, Images::Token_Points, this->gameStatus.getPoints0and2());
    if (betaTricks)  this->renderToken(21, 9, Images::Token_Tricks, this->gameStatus.getTricks1and3());
    if (betaPoints)  this->renderToken(29, 9, Images::Token_Points, this->gameStatus.getPoints1and3());

}

void Game::renderTrumps(CardSuit trumps, bool bottom) {

    // Top right, or bottom right when the top hand's call is up there.

    const int16_t y = bottom ? 109 : 2;

    PD::print(103, y, "Trumps", 7);
    PD::drawBitmap(110, y + 7, Images::Trumps_Disc);
    this->renderSuit(113, y + 9, trumps);

}


// ----------------------------------------------------------------------------
//  Speech: the original's bubbles, with the words written in.
//
void Game::renderBubble(uint8_t seat, const char *line1, const char *line2) {

    const uint8_t *bubble = bubbles[seat];
    const int16_t x = Bubble_X[seat];
    const int16_t y = Bubble_Y[seat];

    // Every bubble has the same 36 x 17 body (a 1 px edge round 34 x 15);
    // only the tail differs. The left bubble's tail pushes its body 3 px
    // right, the top one's 3 px down.

    constexpr int16_t Body_Width = 36;
    constexpr int16_t Inside_Height = 15;
    constexpr int16_t Line_Height = 5;
    constexpr int16_t Line_Step = Line_Height + 2;

    const int16_t cx = x + (seat == 1 ? 3 : 0) + Body_Width / 2;
    const int16_t top = y + (seat == 2 ? 3 : 0) + 1;

    PD::drawBitmap(x, y, bubble);

    if (line2 == nullptr) {
        PD::printCentred(cx, top + (Inside_Height - Line_Height) / 2, line1, 0);
    }
    else {
        const int16_t y1 = top + (Inside_Height - Line_Height - Line_Step) / 2;
        PD::printCentred(cx, y1, line1, 0);
        PD::printCentred(cx, y1 + Line_Step, line2, 0);
    }

}

void Game::renderBids(uint8_t positions[4]) {

    for (uint8_t i = 0; i < 4; i++) {

        Hand &hand = this->hands[positions[i]];

        if (hand.showCallStatus()) {

            const char *suit = suitNames[static_cast<uint8_t>(this->gameStatus.getTrumps()) % 4];

            switch (hand.getCallStatus()) {

                case CallStatus::Pass:
                    this->renderBubble(i, "Pass", nullptr);
                    break;

                case CallStatus::FirstRound:
                    this->renderBubble(i, this->gameStatus.getPlayAlone() ? "I'll go" : "I'll take", this->gameStatus.getPlayAlone() ? "alone!" : "it!");
                    break;

                case CallStatus::SecondRound:
                    this->renderBubble(i, suit, this->gameStatus.getPlayAlone() ? "alone!" : "please!");
                    break;

                default: break;

            }

        }

    }

}


// ----------------------------------------------------------------------------
//  Who called trumps, and whether alone, beside their hand.
//
void Game::renderFinalBid(uint8_t positions[4]) {

    for (uint8_t i = 0; i < 4; i++) {

        if (this->hands[positions[i]].isBidWinner()) {

            // The pill is art (Bid_Called, Bid_Alone); the suit and word go on it.

            const bool alone = this->gameStatus.getPlayAlone();
            const char *label = alone ? "Alone" : "Called";
            const uint8_t *pill = alone ? Images::Bid_Alone : Images::Bid_Called;
            const int16_t w = PD::width(pill);
            int16_t x = (i == 0 || i == 3) ? Bid_X[i] + (30 - w) : Bid_X[i];
            int16_t y = Bid_Y[i];

            // The top hand's in the top right corner (Trumps moves down).

            if (i == 2) {
                x = 127 - w;
                y = 1;
            }

            // The side hands': turned to face them (Bid_*_Side, the word drawn
            // in), lying over the middle of their cards. The right's is the
            // left's turned round.

            if (i == 1 || i == 3) {

                const uint8_t *side = alone ? Images::Bid_Alone_Side : Images::Bid_Called_Side;
                const int16_t h = PD::height(side);
                const uint8_t flip = i == 3 ? SPR_FLIP_V | SPR_FLIP_H : 0;

                x = i == 1 ? 15 : 113 - PD::width(side);
                y = Layout::Side_Y - h / 2;

                PD::drawBitmap(x, y, side, flip);
                this->renderSuit(x + 2, i == 1 ? y + 2 : y + h - 7, this->gameStatus.getTrumps(), true, flip);
                continue;

            }

            PD::drawBitmap(x, y, pill);
            this->renderSuit(x + 2, y + 2, this->gameStatus.getTrumps());
            PD::print(x + 9, y + 2, label, 5);

        }

    }

}


// ----------------------------------------------------------------------------
//  The player's bids.
//
void Game::renderPlayerBid() {

    if (this->counter == 0) {

        constexpr int16_t y = Layout::Prompt_Y - 9;

        this->renderButton(22, y, 26, "Pass", this->dialogCursor == 0);
        this->renderButton(51, y, 26, "Go", this->dialogCursor == 1);
        this->renderButton(80, y, 26, "Alone", this->dialogCursor == 2);

    }

}

void Game::renderPlayerSecondBid() {

    // Pass, then a row for each suit: go with a partner, or alone.

    constexpr int16_t x = 30;
    constexpr int16_t y = 26;
    constexpr int16_t w = 68;

    const bool stickIt = this->cookie->getStickIt() && (this->gameState == GameState::Game_Open_Bid_03);

    fillRound(x, y, w, 63, 3, 1);
    roundRect(x, y, w, 63, 3, 7);
    PD::printCentred(x + w / 2, y + 3, "Name trumps", 7);

    this->renderButton(x + 4, y + 11, w - 8, stickIt ? "Stick the dealer" : "Pass", this->dialogCursor == 0, !stickIt);

    for (uint8_t suit = 0; suit < 4; suit++) {

        const int16_t rowY = y + 22 + (suit * 10);         // a pixel between rows

        fillRound(x + 4, rowY, 9, 9, 2, 7);
        this->renderSuit(x + 6, rowY + 2, static_cast<CardSuit>(suit));
        this->renderButton(x + 15, rowY, 22, "Go", this->dialogCursor == (suit * 2) + 1);
        this->renderButton(x + 39, rowY, 25, "Alone", this->dialogCursor == (suit * 2) + 2);

    }

}

void Game::renderPrompt(const char *prompt) {

    const int16_t w = PD::textWidth(prompt) + 6;
    fillRound(64 - w / 2, Layout::Prompt_Y - 9, w, 9, 2, 1);
    PD::printCentred(64, Layout::Prompt_Y - 7, prompt, 7);

}


// ----------------------------------------------------------------------------
//  The end of a trick: the winner has their say.
//
void Game::renderTrickOver(uint8_t positions[4], uint8_t winner) {

    if ((this->gameStatus.getTrumps() != this->gameStatus.getSuitLed()) &&
        (this->gameStatus.getTrumps() == this->gameStatus.getCurrentHand(this->gameStatus.whoWon()).getSuit(this->gameStatus.getTrumps()))) {

        if (this->gameStatus.isPlayerWinning((this->gameStatus.whoWon() + 2) % 4, this->gameStatus.whoWon())) {

            text = "Sorry!";
            if (this->counter == 0) this->playSpeech(static_cast<Speech>(static_cast<uint8_t>(Speech::Sorry) + this->gameStatus.whoWon()));

        }
        else {

            text = "Trumped!";
            if (this->counter == 0) this->playSpeech(static_cast<Speech>(static_cast<uint8_t>(Speech::Trumped) + this->gameStatus.whoWon()));

        }

    }
    else {

        if (this->text == nullptr) {

            switch (rnd(0, 3)) {

                case 0:
                    text = "Mine!";
                    if (this->counter == 0) this->playSpeech(static_cast<Speech>(static_cast<uint8_t>(Speech::Mine) + this->gameStatus.whoWon()));
                    break;

                case 1:
                    text = "Winner!";
                    if (this->counter == 0) this->playSpeech(static_cast<Speech>(static_cast<uint8_t>(Speech::Winner) + this->gameStatus.whoWon()));
                    break;

                default:
                    text = "Woo hoo!";
                    if (this->counter == 0) this->playSpeech(static_cast<Speech>(static_cast<uint8_t>(Speech::WooHoo) + this->gameStatus.whoWon()));
                    break;

            }

        }

    }

    for (uint8_t i = 0; i < 4; i++) {

        if (winner == positions[i]) {

            this->renderBubble(i, this->text, nullptr);

        }

    }

}


// ----------------------------------------------------------------------------
//  The end of a hand: who scores, and how many. Euchred or marched, the
//  original's lettering; the points grow in, as its frames did.
//
void Game::renderHandOver(uint8_t winner) {

    bool alpha = false;
    uint8_t points = 0;
    bool euchred = false;
    bool march = false;

    const uint8_t bidder = this->bidWinner();
    const uint8_t tricks = (bidder == 0 || bidder == 2) ? this->gameStatus.getTricks0and2() : this->gameStatus.getTricks1and3();
    const bool bidderAlpha = (bidder == 0 || bidder == 2);

    switch (tricks) {

        case 0 ... 2:
            alpha = !bidderAlpha;
            points = 2;
            euchred = true;
            break;

        case 3 ... 4:
            alpha = bidderAlpha;
            points = 1;
            break;

        default:
            alpha = bidderAlpha;
            points = this->gameStatus.getPlayAlone() ? 4 : 2;
            march = this->gameStatus.getPlayAlone();
            break;

    }

    if (this->eog == 0) {

        static const Speech speech[2][3] = {
            { Speech::TeamBetaPlus1, Speech::TeamBetaPlus2, Speech::TeamBetaPlus4 },
            { Speech::TeamAlphaPlus1, Speech::TeamAlphaPlus2, Speech::TeamAlphaPlus4 },
        };

        this->playSpeech(speech[alpha ? 1 : 0][points == 1 ? 0 : (points == 2 ? 1 : 2)]);

    }


    // EUCHRE! or MARCH! across the table ..

    if (euchred) PD::drawBitmap(3, 34, Images::Title);
    if (march)   PD::drawBitmap(3, 34, Images::March);


    // Team Alpha scores 2 points ..

    {
        const char *line = alpha ? (points == 1 ? "Team Alpha scores 1 point" : "Team Alpha scores ~ points")
                                 : (points == 1 ? "Team Beta scores 1 point"  : "Team Beta scores ~ points");

        char buffer[28];
        uint8_t i = 0;

        for (; line[i] != 0 && i < sizeof(buffer) - 1; i++) {
            buffer[i] = line[i] == '~' ? '0' + points : line[i];
        }

        buffer[i] = 0;

        const int16_t w = PD::textWidth(buffer) + 8;
        fillRound(64 - w / 2, 108, w, 11, 3, 1);
        PD::printCentred(64, 111, buffer, 7);

        if (PC::frameCount % 32 < 20) PD::printCentred(64, 121, "Press A", 7);

    }


    // .. and the points, growing in.

    if (this->eog < 60) {      // on screen for 2 seconds

        const uint8_t *number = points == 1 ? Images::Big_One : (points == 2 ? Images::Big_Two : Images::Big_Four);
        const uint8_t *sign = euchred ? Images::Big_Minus : Images::Big_Plus;
        const int16_t scale = this->eog >= 11 ? 256 : (this->eog + 1) * 21;     // full size in 12 frames

        const int16_t numberW = (PD::width(number) * scale) >> 8;
        const int16_t signW = (PD::width(sign) * scale) >> 8;

        // The sign (plus or minus, the same place) sits 14 px below the digits'
        // middle and 4 px to the right (scaled with them as they grow).

        const int16_t signX = 4;
        const int16_t signY = 14;

        PD::drawScaled(Points_X - numberW / 2 - 1 + ((signX * scale) >> 8), Points_Y + ((signY * scale) >> 8), sign, scale);
        // The number 2 px left and 3 px up; the 2 a further 2 px left and 4 px
        // down, the 1 a further 4 px down.

        const int16_t numberX = number == Images::Big_Two ? -4 : -2;
        const int16_t numberY = number == Images::Big_Two ? 1 : (number == Images::Big_One ? 1 : -3);

        PD::drawScaled(Points_X + signW / 2 + 1 + ((numberX * scale) >> 8), Points_Y + ((numberY * scale) >> 8), number, scale);

    }

    // Sparks off the points: a burst as they start to appear, and a second
    // as they finish growing.

    {
        const int16_t w = PD::width(Images::Big_Plus) + PD::width(Images::Big_Two) + 2;

        if (this->eog == 0)  this->launchParticles(Points_X, Points_Y, w, 20, 0, 24);
        if (this->eog == 8)  this->launchParticles(Points_X, Points_Y, w, 20, 24, Particle_Count);
    }

    this->renderParticles();

    if (this->eog < 500) this->eog++;

}


// ----------------------------------------------------------------------------
//  The end of the game: TEAM ALPHA (or BETA) WINS, faded in over the table.
//
void Game::renderGameOver(uint8_t winner) {

    const bool alpha = this->gameStatus.getPoints0and2() >= Constants::WinningPoints;

    if (this->eog == 0) {

        this->playSpeech(alpha ? Speech::TeamAlphaWins : Speech::TeamBetaWins);

    }
    else {

        const uint8_t *team = alpha ? Images::EOG_Alpha : Images::EOG_Beta;

        PD::drawBitmap(64 - PD::width(Images::EOG_Team) / 2, 19, Images::EOG_Team);
        PD::drawBitmap(64 - PD::width(team) / 2, 55, team);
        PD::drawBitmap(64 - PD::width(Images::EOG_Wins) / 2, 91, Images::EOG_Wins);

        if (this->eog < 16) {
            PD::fade(0, 19, 128, 106, 16 - this->eog, this->gameStatus.getPlayerView() == 0 ? 3 : 1);
        }

    }

    if (this->eog < 500) this->eog++;

}


// ----------------------------------------------------------------------------
//  Sparks: particles[from .. to - 1] thrown up and out from a w x h area
//  centred on (x, y), then falling. White, yellow and orange, a pixel each, 2 x 2 while fresh.
//
void Game::launchParticles(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t from, uint8_t to) {

    static const uint8_t colours[3] = { 7, 10, 9 };

    for (uint8_t i = from; i < to; i++) {

        Particle &p = this->particles[i];
        const int16_t dx = rnd(-w / 2, w / 2 + 1);

        p.x = (x + dx) * 16;
        p.y = (y + rnd(-h / 2, h / 2 + 1)) * 16;
        p.vx = (dx * 3) + rnd(-14, 15);
        p.vy = rnd(-64, -20);
        p.life = rnd(24, 52);
        p.colour = colours[rnd(0, 3)];

    }

}

void Game::renderParticles() {

    for (Particle &p : this->particles) {

        if (p.life == 0) continue;

        p.x = p.x + p.vx;
        p.y = p.y + p.vy;
        if (p.vy < 40) p.vy = p.vy + 3;
        p.life--;

        const int16_t x = p.x / 16;
        const int16_t y = p.y / 16;

        if (x < 0 || x >= 128 || y < 0 || y >= 128) { p.life = 0; continue; }

        const uint8_t size = p.life > 12 ? 2 : 1;
        PD::fillRect(x, y, size, size, p.colour);

    }

}

