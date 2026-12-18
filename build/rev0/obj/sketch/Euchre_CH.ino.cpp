#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/Euchre_CH/Euchre_CH.ino"
// Euchre, for CHGame.
//
// The card game for four, in two teams: you and the player opposite against
// the two either side, first to 10 points. Play against three computer
// players, or two of you on one console, handing it over between turns. The
// original is Press Play On Tape's Pokitto game (its files are kept in
// original/).
//
// The Pokitto's 220 x 176 table is laid out again for CHGame's 128 x 128
// (Layout in src/utils/Enums.h); the rules, the computer players and the
// order of play are the original's.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*. The colours
// are in art/palette/Euchre.clr (and .ase) for drawing them.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Euchre.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("EUCH 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(30);            // the Pokitto's rate: the game counts frames

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    gfx_flushAsync();

}
