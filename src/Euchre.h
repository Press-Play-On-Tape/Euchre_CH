#pragma once

#include "platform/CHGamePlatform.h"
#include "utils/Enums.h"
#include "entities/Entities.h"
#include "images/Images.h"
#include "utils/GameCookie.h"


class Game {

    private:

        SplashScreenVariables splashScreenVariables;
        TitleScreenVariables titleScreenVariables;

        GameState gameState = GameState::Splash_Init;
        GameState nextState = GameState::None;
        GameState savedState = GameState::None;
        GameCookie *cookie;
        Deck deck;
        Hand hands[4];
        GameStatus gameStatus;
        SwapCaption swapCaption;

        uint8_t counter;
        uint8_t deal;
        uint8_t upperThreshold;
        uint8_t threshold;
        uint8_t bidCursor;
        uint8_t dialogCursor;
        uint8_t tapeCursor;
        uint8_t page;
        uint16_t eog;
        Card dealerCard;

        // Sparks thrown off the points as they land (renderHandOver). Position
        // in 1/16 px, speed in 1/16 px a frame; life 0 = unused.
        struct Particle { int16_t x, y; int8_t vx, vy; uint8_t life, colour; };
        static constexpr uint8_t Particle_Count = 40;
        Particle particles[Particle_Count];

        const char *text = nullptr;         // the trick winner's words (the original's Text_* images)

    public:

        void setup(GameCookie *cookie);
        void loop();

    private:

        void splashScreen_Init();
        void splashScreen();
        void title_Init();
        void title();
        void game_Init();
        void game();
        void selection_Init();
        void selection();
        void swap_Init();
        void swap();
        void pause_Init();
        void pause();
        void instructions_Init();
        void instructions();

        void incMode(bool ignoreCounter = false, bool increasePlayer = true);
        void print();
        bool handlePlayerBid(uint8_t playerIdx);
        void handlePlayerSecondBid(uint8_t playerIdx);
        uint8_t handleDiscardACard(uint8_t playerIdx);
        uint8_t handlePlayACard(uint8_t playerIdx, CardSuit suitLed = CardSuit::None);
        uint8_t bidWinner();
        bool isPlayingThisHand(uint8_t playerIdx);
        bool isHuman(uint8_t playerIdx);

        void renderGame(bool pause);
        void renderPlayedCard(int16_t x, int16_t y, uint8_t position);
        void renderBids(uint8_t positions[4]);
        void renderBubble(uint8_t seat, const char *line1, const char *line2);
        void renderPlayerBid();
        void renderPlayerSecondBid();
        void renderPrompt(const char *prompt);
        void renderSoreboard(uint8_t tricksWinner, uint8_t pointsWinner, bool showTrick, bool showHand);
        void renderTrumps(CardSuit trumps, bool bottom = false);
        void renderToken(int16_t x, int16_t y, const uint8_t *token, uint8_t value);
        void renderButton(int16_t x, int16_t y, int16_t w, const char *label, bool selected, bool enabled = true);

        bool doSecondBid(uint8_t handNumber);
        void renderTrickOver(uint8_t positions[4], uint8_t winner);
        void renderHandOver(uint8_t winner);
        void renderGameOver(uint8_t winner);
        void launchParticles(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t from, uint8_t to);
        void renderParticles();
        void renderFinalBid(uint8_t positions[4]);
        void renderCard(Orientation orientation, Card card, int16_t x, int16_t y, bool raise, bool showCards, CardMode cardMode);
        void renderSuit(int16_t x, int16_t y, CardSuit suit, bool side = false, uint8_t flip = 0);
        void playSpeech(Speech speech);
        void playTheme(uint8_t themeNumber);
        void muteTheme();
        void getSwapCaption(GameState gameState);
        void firstValidCard(uint8_t playerIdx);
};
