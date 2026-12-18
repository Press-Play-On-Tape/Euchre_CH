// Plays Euchre on this computer (not the board): an autopilot through the
// splash, the title, the instructions, the options, one-player games and a
// two-player game, saving a frame of each screen to shots/*.ppm (run.sh). It
// checks every card the computer players lay is one they may play, and that
// every game ends. UBSan stops it on any undefined behaviour.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <set>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#include "src/Euchre.h"
#undef private
#include "src/utils/Palettes.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0; bool audio::music_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }

Game game;
GameCookie cookie;

// --- the framebuffer --------------------------------------------------------------

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) { gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c); }
void gfx_circle(int, int, int, uint8_t) {}
void gfx_fillCircle(int, int, int, uint8_t) {}

// As CHGame's Draw.cpp: the flips only at 1:1, a scaled row covering
// [j * scale, (j + 1) * scale) >> 8.
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int scale, uint8_t flip) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    bool mirror = (flip & SPR_FLIP_H) && scale == 256;
    for (int jj = 0; jj < h; jj++) {
        int j = (flip & SPR_FLIP_V) ? h - 1 - jj : jj;
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) {
                int cc = remap ? remap[c] : c;
                if (scale == 256) {
                    for (int i = 0; i < len; i++) gfx_pixel(mirror ? x + w - 1 - (col + i) : x + col + i, y + j, cc);
                }
                else {
                    for (int yy = y + ((j * scale) >> 8); yy < y + (((j + 1) * scale) >> 8); yy++) {
                        int a = x + ((col * scale) >> 8), e = x + (((col + len) * scale) >> 8);
                        for (int xx = a; xx < e; xx++) gfx_pixel(xx, yy, cc);
                    }
                }
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", j, col, w); abort(); }
    }
}
void gfx_sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int scale) { sprite4(spr, x, y, remap, scale, 0); }

static const uint8_t INSET[4][4] = { {1}, {2, 1}, {3, 2, 1}, {4, 3, 2, 1} };
void fillRound(int x, int y, int w, int h, uint8_t r, uint8_t c) {
    if (r > 4) r = 4;
    if (r * 2 > h) r = (uint8_t)(h / 2);
    const uint8_t *in = INSET[r ? r - 1 : 0];
    for (int i = 0; i < r; i++) { gfx_hline(x + in[i], y + i, w - 2 * in[i], c); gfx_hline(x + in[i], y + h - 1 - i, w - 2 * in[i], c); }
    gfx_fillRect(x, y + r, w, h - 2 * r, c);
}
void roundRect(int x, int y, int w, int h, uint8_t r, uint8_t c) {
    if (r > 4) r = 4;
    if (r * 2 > h) r = (uint8_t)(h / 2);
    if (!r) { gfx_rect(x, y, w, h, c); return; }
    const uint8_t *in = INSET[r - 1];
    gfx_hline(x + in[0], y, w - 2 * in[0], c);
    gfx_hline(x + in[0], y + h - 1, w - 2 * in[0], c);
    for (uint8_t i = 1; i < r; i++) {
        int len = in[i - 1] - in[i]; if (len < 1) len = 1;
        gfx_hline(x + in[i], y + i, len, c); gfx_hline(x + w - in[i] - len, y + i, len, c);
        gfx_hline(x + in[i], y + h - 1 - i, len, c); gfx_hline(x + w - in[i] - len, y + h - 1 - i, len, c);
    }
    gfx_vline(x, y + r, h - 2 * r, c);
    gfx_vline(x + w - 1, y + r, h - 2 * r, c);
}

// CHGame's PPOT 3 x 5 font ('!' .. 'z'), as Draw.cpp has it.
static const uint8_t FONT35[][3] = {
    {0x00,0x17,0x00},{0x03,0x00,0x03},{0x1F,0x0A,0x1F},{0x12,0x1F,0x09},{0x19,0x04,0x13},{0x0A,0x15,0x1A},{0x00,0x03,0x00},{0x00,0x0E,0x11},
    {0x11,0x0E,0x00},{0x0A,0x04,0x0A},{0x04,0x0E,0x04},{0x20,0x10,0x00},{0x04,0x04,0x04},{0x00,0x10,0x00},{0x18,0x06,0x01},{0x1F,0x11,0x1F},
    {0x12,0x1F,0x10},{0x1D,0x15,0x17},{0x11,0x15,0x1F},{0x07,0x04,0x1F},{0x17,0x15,0x1D},{0x1F,0x15,0x1D},{0x01,0x01,0x1F},{0x1F,0x15,0x1F},
    {0x17,0x15,0x1F},{0x0A,0x00,0x00},{0x20,0x1A,0x00},{0x04,0x0A,0x11},{0x0A,0x0A,0x0A},{0x11,0x0A,0x04},{0x02,0x29,0x06},{0x00,0x00,0x00},
    {0x1F,0x05,0x1F},{0x1F,0x15,0x1B},{0x1F,0x11,0x11},{0x1F,0x11,0x0E},{0x1F,0x15,0x11},{0x1F,0x05,0x01},{0x1F,0x11,0x1D},{0x1F,0x04,0x1F},
    {0x00,0x1F,0x00},{0x10,0x10,0x1F},{0x1F,0x04,0x1B},{0x1F,0x10,0x10},{0x1F,0x06,0x1F},{0x1F,0x01,0x1F},{0x1F,0x11,0x1F},{0x1F,0x05,0x07},
    {0x1F,0x31,0x1F},{0x1F,0x05,0x1B},{0x17,0x15,0x1D},{0x01,0x1F,0x01},{0x1F,0x10,0x1F},{0x0F,0x10,0x0F},{0x1F,0x0C,0x1F},{0x1B,0x04,0x1B},
    {0x07,0x1C,0x07},{0x19,0x15,0x13},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x10,0x10,0x10},{0x00,0x00,0x00},
    {0x0C,0x12,0x1E},{0x1F,0x12,0x0C},{0x1E,0x12,0x12},{0x0C,0x12,0x1F},{0x0C,0x1A,0x14},{0x04,0x1F,0x05},{0x2E,0x2A,0x1E},{0x1F,0x02,0x1C},
    {0x00,0x1D,0x00},{0x20,0x1D,0x00},{0x1F,0x04,0x1A},{0x01,0x1F,0x00},{0x1E,0x04,0x1E},{0x1E,0x02,0x1E},{0x1E,0x12,0x1E},{0x3E,0x12,0x0C},
    {0x0C,0x12,0x3E},{0x1E,0x02,0x06},{0x14,0x12,0x0A},{0x02,0x0F,0x12},{0x1E,0x10,0x1E},{0x0E,0x10,0x0E},{0x1E,0x08,0x1E},{0x1A,0x04,0x1A},
    {0x2E,0x28,0x1E},{0x1A,0x12,0x16},
};
int text35(int x, int y, const char *s, uint8_t c) {
    int x0 = x;
    for (; *s; s++) {
        char ch = *s;
        if (ch == '\n') { x = x0; y += 7; continue; }
        if (ch == '~') { x += 2; continue; }
        if (ch >= '!' && ch <= 'z')
            for (int i = 0; i < 3; i++) for (int r = 0; r < 6; r++) if (FONT35[ch - '!'][i] >> r & 1) gfx_pixel(x + i, y + r, c);
        x += 4;
    }
    return x - x0;
}
int text35Width(const char *s) {
    int w = 0, best = 0;
    for (; *s; s++) { if (*s == '\n') { if (w > best) best = w; w = 0; } else w += (*s == '~') ? 2 : 4; }
    if (w > best) best = w;
    return best ? best - 1 : 0;
}

static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (taken.count(name)) return;
    taken.insert(name);
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

// --- the autopilot ------------------------------------------------------------------

static uint8_t tap = 0;
static long frame = 0;

static void step(uint8_t held = 0) {
    chgame.now = held | tap;
    tap = 0;
    chgame.frameCount++;
    frame++;
    game.loop();
    cookie.flush();
}

static void press(uint8_t b) { tap = b; step(); step(); }

static int illegal = 0, played = 0;

// Which card the AI player is about to lose, to check it was one they could play.
struct Before { GameState state; uint8_t player; CardSuit led; CardSuit trumps; Hand hand; };

static bool playable(Hand &hand, Card card, CardSuit led, CardSuit trumps) {
    if (led == CardSuit::None) return true;
    if (card.getSuit(trumps) == led) return true;
    for (uint8_t i = 0; i < hand.getCardsInHand(); i++) if (hand.getCard(i).getSuit(trumps) == led) return false;
    return true;
}

// Plays the game until it is back at the title: the human's choices made
// from 'seed', shots named with 'tag'.
static bool playGame(const char *tag, uint32_t seed, bool shots, long limit) {
    srand(seed);
    long start = frame;
    GameState last = GameState::None; long since = 0;
    int hands = 0;
    while (frame - start < limit) {
        GameState s = game.gameState;
        if (s != last) { since = 0; last = s; } else since++;
        std::string t = tag;

        Before before = { s, game.gameStatus.getCurrentPlayer(), game.gameStatus.getSuitLed(), game.gameStatus.getTrumps(), game.hands[game.gameStatus.getCurrentPlayer()] };
        uint8_t before0 = before.hand.getCardsInHand();

        // You as dealer: the chip by your hand, then above your trick count.
        if (shots && game.gameStatus.getDealer() == 0 && game.gameStatus.getPlayerView() == 0) {
            if (s == GameState::Game_DealerCard) shot(t + "You_Deal");
            if (s == GameState::Game_EndOfTrick && since == 15) shot(t + "You_Deal_Tricks");
        }

        // The top hand called: its call top right, Trumps bottom right.
        if (shots && game.gameStatus.getPlayerView() == 0 && game.hands[2].isBidWinner() &&
            (s == GameState::Game_EndOfTrick) && since == 15) shot(t + "Top_Called");

        switch (s) {

            case GameState::Game_NewHand_08:
                if (shots) shot(t + "Deal");
                break;

            case GameState::Game_Bid_00 ... GameState::Game_Bid_03:
                if (game.counter == 0 && game.isHuman((game.gameStatus.getDealer() + (int)s - (int)GameState::Game_Bid_00 + 1) % 4)) {
                    // Pass half the time, else go, else alone.
                    static int choice = 0;
                    if (since == 15) choice = rand() % 6;
                    if (since == 20 && choice >= 3) tap = RIGHT_BUTTON;
                    if (since == 25 && shots && choice >= 3) shot(t + "Bid_Player");
                    if (since == 30) tap = choice == 5 ? RIGHT_BUTTON : A_BUTTON;
                    if (since == 35) tap = A_BUTTON;
                }
                else if (shots && game.counter == 20) shot(t + "Bid_Computer");
                break;

            case GameState::Game_Open_Bid_00 ... GameState::Game_Open_Bid_03:
                if (game.isHuman((game.gameStatus.getDealer() + (int)s - (int)GameState::Game_Open_Bid_00 + 1) % 4)) {
                    // Now and then stay on Pass (a third of the time), else go to a suit.
                    static bool stay = false;
                    if (since == 1) stay = rand() % 3 == 0;
                    if (since == 10 && !stay) tap = (rand() % 2) ? DOWN_BUTTON : RIGHT_BUTTON;
                    if (since == 15 && !stay) tap = RIGHT_BUTTON;
                    if (since == 20 && shots) shot(t + "Bid_Second_Round");
                    if (since == 25 && game.counter == 0) tap = (rand() % 3) ? A_BUTTON : 0;
                    if (since == 30 && game.counter == 0) tap = A_BUTTON;
                    if (game.counter == 8 && shots) shot(t + "Bid_Second_Round_Passed");
                }
                break;

            case GameState::Game_DealerExtraCard:
                if (game.isHuman(game.gameStatus.getDealer())) {
                    if (since == 10) tap = RIGHT_BUTTON;
                    if (since == 15 && shots) shot(t + "Discard");
                    if (since == 20) tap = A_BUTTON;
                }
                break;

            case GameState::Game_LeadCard ... GameState::Game_Follow_03:
                if (game.isHuman(game.gameStatus.getCurrentPlayer()) && game.counter == 0) {
                    if (since == 10 && rand() % 2) tap = RIGHT_BUTTON;
                    if (since == 15 && shots) shot(t + (s == GameState::Game_LeadCard ? "Lead" : "Follow"));
                    if (since >= 20 && since % 5 == 0) tap = (since % 10 == 0) ? A_BUTTON : RIGHT_BUTTON;
                    if (since > 300) { fprintf(stderr, "stuck choosing a card\n"); return false; }
                }
                else if (shots && game.gameStatus.getSuitLed() != CardSuit::None && game.counter == 5) shot(t + "Play");
                break;

            case GameState::Game_EndOfTrick:
                if (since == 15 && shots) shot(t + "Trick_Over");
                if (since == 30) tap = A_BUTTON;
                break;

            case GameState::Game_EndOfHand:
                if (since == 8 && shots) {
                    uint8_t b = game.bidWinner();
                    uint8_t tricks = (b == 0 || b == 2) ? game.gameStatus.getTricks0and2() : game.gameStatus.getTricks1and3();
                    shot(t + (tricks <= 2 ? "Hand_Over_Euchre" : (tricks == 5 ? (game.gameStatus.getPlayAlone() ? "Hand_Over_March" : "Hand_Over_All_5") : "Hand_Over")));
                    if (since == 8) shot(t + "Hand_Over_Growing");
                }
                if (since == 60 && shots) {
                    uint8_t b = game.bidWinner();
                    uint8_t tricks = (b == 0 || b == 2) ? game.gameStatus.getTricks0and2() : game.gameStatus.getTricks1and3();
                    shot(t + (tricks <= 2 ? "Hand_Over_Euchre_Later" : "Hand_Over_Later"));
                }
                if (since == 70) { tap = A_BUTTON; hands++; }
                break;

            case GameState::GameOver:
                if (since == 8 && shots) shot(t + "Game_Over_Fading");
                if (since == 40 && shots) shot(t + "Game_Over");
                if (since == 50) tap = A_BUTTON;
                break;

            case GameState::Swap:
                if (since == 10 && shots) shot(t + "Swap");
                if (since == 15) tap = A_BUTTON;
                break;

            case GameState::Title:
                printf("  %s game over after %d hands: Alpha %d, Beta %d\n", tag, hands, game.gameStatus.getPoints0and2(), game.gameStatus.getPoints1and3());
                return true;

            default: break;

        }

        step();

        // A computer player's card: was it one they could play?
        if ((s >= GameState::Game_LeadCard && s <= GameState::Game_Follow_03) && !game.isHuman(before.player)) {
            Hand &after = game.hands[before.player];
            if (after.getCardsInHand() == before0 - 1) {
                played++;
                Card card = game.gameStatus.getCurrentHand(before.player);
                if (s != GameState::Game_LeadCard && !playable(before.hand, card, before.led, before.trumps)) {
                    illegal++;
                    printf("    player %d played %c%c on %d led, holding the suit\n", before.player, card.getNumberAsChar(), card.getSuitAsChar(), (int)before.led);
                }
            }
        }
    }
    fprintf(stderr, "%s: the game did not end in %ld frames (state %d)\n", tag, limit, (int)game.gameState);
    return false;
}

int main(int argc, char **argv) {
    int games = argc > 1 ? atoi(argv[1]) : 20;
    pal::init(Palettes::Splash);
    cookie.load();
    game.setup(&cookie);

    #if DEBUG_JUMP
    // A test switch is on (src/utils/Enums.h, or -D via run.sh): the screen
    // it opens on, a moment later, and after A.
    for (int i = 0; i < 3; i++) step();
    shot("Jump");
    for (int i = 0; i < 6; i++) step();
    shot("Jump_Growing");
    for (int i = 0; i < 19; i++) step();
    shot("Jump_Grown");
    for (int i = 0; i < 35; i++) step();
    shot("Jump_Later");
    press(A_BUTTON);
    for (int i = 0; i < 10; i++) step();
    shot("Jump_After_A");
    return 0;
    #endif

    // Splash, title, instructions.
    for (int i = 0; i < 30; i++) step();
    shot("Splash");
    press(A_BUTTON);
    for (int i = 0; i < 40; i++) step();
    shot("Title");
    press(RIGHT_BUTTON); press(RIGHT_BUTTON); for (int i = 0; i < 3; i++) step();
    shot("Title_Instructions");
    press(A_BUTTON);
    for (int p = 1; p <= 6; p++) { step(); shot("Instructions_" + std::to_string(p)); press(RIGHT_BUTTON); }
    press(B_BUTTON);
    for (int i = 0; i < 3; i++) step();
    press(LEFT_BUTTON); press(LEFT_BUTTON);

    // The options, then a game for one with every help on.
    press(A_BUTTON); step();
    shot("Options");
    press(DOWN_BUTTON); press(A_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); press(DOWN_BUTTON); press(A_BUTTON);    // stick the dealer, show all hands
    step(); shot("Options_Changed");
    press(UP_BUTTON); press(UP_BUTTON); press(UP_BUTTON); press(UP_BUTTON);
    press(A_BUTTON);
    if (!playGame("1P_", 1, true, 200000)) return 1;

    // Pause, in the next game.
    press(A_BUTTON); step(); press(A_BUTTON);
    for (int i = 0; i < 400; i++) step();
    press(START_BUTTON); step();
    shot("Pause");
    press(RIGHT_BUTTON); for (int i = 0; i < 12; i++) step();
    shot("Pause_Turning");
    for (int i = 0; i < 30; i++) step();
    press(A_BUTTON);
    if (!playGame("1P_", 2, true, 200000)) return 1;

    // Two players, the second opposite.
    press(A_BUTTON); step();
    press(RIGHT_BUTTON); press(DOWN_BUTTON); step();
    shot("Options_Two_Players");
    press(UP_BUTTON); press(A_BUTTON);
    if (!playGame("2P_", 3, true, 200000)) return 1;

    // And more one-player games, for the rules and the computer players.
    press(A_BUTTON); step();
    press(LEFT_BUTTON); press(UP_BUTTON); press(UP_BUTTON);
    int ok = 0;
    for (int g = 0; g < games; g++) {
        press(A_BUTTON); step(); press(A_BUTTON);
        if (!playGame("1P_", 100 + g, true, 200000)) return 1;
        ok++;
    }

    printf("%d games played; %d computer cards, %d not allowed; %d effects, %d melodies, %d saves\n",
           ok + 3, played, illegal, audio::sfxCount, audio::melodies, save::stores);
    return illegal ? 1 : 0;
}
