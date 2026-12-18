# Euchre for CHGame

Euchre is a trick-taking card game for four players in two teams. Partners sit opposite each other. Call trumps, win tricks, and euchre the other team when they call. The first team to reach 10 points wins. You can play against three computer players, or two people can share one console and pass it between turns.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto project is kept unchanged in [original/](original/). The rules, the computer players and the order of play are the original's. The Arduboy version (Euchre_Arduboy) was used only as a reference.

## Controls

| Button | Title | Options | Playing |
|---|---|---|---|
| LEFT / RIGHT | Play Game, sound, Instructions | Move | Choose a card or a bid |
| UP / DOWN | On the sound icon: music, effects, both or none | Move | Second round of bids: choose a suit |
| A | Choose | Choose, or tick a box | Play the card, make the bid, or continue |
| B | | Back to the title | |
| START / SELECT | Skips the splash | | Pause |

- **Pause:** LEFT / RIGHT turn the tapes, and A plays the tape in front (there are three tunes). START or SELECT goes back to the game. Hold START or SELECT for half a second to go back to the title. Holding START for 3 s goes to the CHGame menu, as in every game.
- **Instructions:** LEFT / RIGHT turn the pages. B goes back to the title.

## Options

- **One Player / Two Players.** In a two-player game, the second player sits opposite as your partner, or on your left or right as an opponent. The table turns from green to blue while player 2 is playing. A handover screen shows whose turn it is, what they need to do, and the last trick.
- **Stick the dealer.** If everyone passes twice, the dealer must name trumps instead of redealing.
- **Show the winner.** Puts an orange edge on the card that is winning the trick.
- **Highlight playable.** Greys out the cards you cannot play, and the cursor skips them.
- **Show all hands.** Plays with every hand face up.

These settings, the sound setting and the chosen tape are saved.

## Screen layout

The Pokitto's screen is 220 × 176, and its table does not fit on 128 × 128 when shrunk: the ranks and suits would be lost. So the table is laid out again at CHGame's own size, with cards 20 × 28:

- **Your hand** is along the bottom. The card under the cursor rises.
- **The other three hands** sit at the screen's edges: the top hand, and the left and right hands turned sideways. Only the edge of each card shows, with its corner index when Show all hands is on.
- **Played cards** form a diamond in the middle, each in front of the player who played it.
- **The score** is at the top left: each team's tricks this hand (red) and points (gold). **Trumps** are at the top right.
- **Each hand** has a gold dealer chip (D) and a red trick count beside it. The player who called trumps has a tag showing the suit, and "Alone" if they went alone.
- **Bids and trick wins** are shown in speech bubbles, as in the original.

All the positions are in [src/utils/Enums.h](src/utils/Enums.h) (`Layout`) and at the top of [src/Euchre_GameRender.cpp](src/Euchre_GameRender.cpp).

The original used pictures for every word on screen: the bubbles' words, buttons, prompts, captions and the instruction pages. These are now written in the 3 × 5 font, which saves flash and makes them easy to change. The big lettering (EUCHRE, MARCH!, TEAM ALPHA WINS) is still the original art.

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes [src/images/Sprites.h](src/images/Sprites.h) and [Sprites.cpp](src/images/Sprites.cpp), plus `art/sheet.png` (every sprite, 4×) so you can check the result.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** the PNGs are indexed in the game's 15 colours, the Pokitto's palette (`PAL` in `scripts/make_art.py`). Any other colour becomes the nearest of those. If an editor saves the PNG with its own colour profile (for example "Generic RGB", which darkens every colour slightly), `make_art.py` converts it back to sRGB first, so each colour still matches the one you picked. To pick them in an editor, use [art/palette/Euchre.clr](art/palette/) (the Mac colour picker: Colour Palettes tab, then the menu > Open..., or copy it to `~/Library/Colors`) or `Euchre.ase` (Photoshop, Aseprite, Affinity, Pixelmator). `Euchre_Splash.*` hold the splash screen's colours. If you change `PAL`, run `python3 scripts/make_swatches.py` to remake them.
- **Cards:** `Card_Front.png` (with `_Disabled` and `_Highlight`), `Card_Back.png` and their `_Side` versions (turned a quarter) are blank cards. The game draws the corner index on them from `Rank_*.png` and `Suit_*.png`. It draws the opposite corner turned round, and uses the `_Side` glyphs for the sideways hands. Ranks are drawn in black, and the game turns them red for hearts and diamonds.
- **Tokens:** `Token_Tricks`, `Token_Points` and `Dealer` are the chips. The game writes the number on them.
- **Animation frames:** `Suit_Turn_<suit><frame>.png` are the title's turning suits, and `Big_*.png` are the end-of-hand points, which grow in. The sets the game picks from are listed in [src/images/Images.cpp](src/images/Images.cpp).
- **Splash screen:** the `Splash_*` images and their animation are Scramble_CH's Press Play On Tape splash. They have their own palette, `SPLASH_PAL`.

`scripts/convert_pokitto_art.py` made the first PNGs. It read the Pokitto's image data, shrank the lettering, title and tapes, and drew the cards, glyphs, chips and bubbles at the new size. It never overwrites a PNG already in art/ unless you name it or pass `--force`, so your edits are safe.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto streamed its music and 40 spoken phrases from the SD card. Here:

- **The speech** ("Pass", "I'll take it", "Sorry partner", "Team Alpha plus two"...) becomes short effects with the same shape: a shrug for a pass, a rise for a call, a whoop for a win. The four players' voices differ in pitch. The words still appear in the speech bubbles.
- **The three tapes** on the pause screen are three new melodies written for the buzzer: a reel, a blues shuffle and a rag.
- The spoken instructions are not included.

They are all in [src/sounds/Sounds.h](src/sounds/Sounds.h). On the title, UP / DOWN on the sound icon choose music, effects, both or none.

## Changes from the Pokitto version

These are bug fixes. None of them changes the rules.

- **The computer players could play a card they were not allowed to.** When none of its rules applied, the follow logic returned "no card", and the game played whatever lay past the end of that hand. It now plays the first card it is allowed to.
- **Leading the Left Bower.** A computer player that had made trumps was meant to lead the Left Bower once the Right Bower had gone. The check looked for the Right Bower twice, so it never did.
- **The highest trump played so far** was worked out from the second player's card each time, rather than each player's card in turn. This affected how the computer players followed.
- **Playing a lower card to beat a higher one.** The "smallest card that still beats ..." rules compared a card's number with a card's value, so they could pick a card that lost. They now compare values.
- **Watching the next opponent.** One computer-player rule checked the same opponent twice for trumps, rather than each opponent once.
- **Bids** summed a hand's strength in 8 bits, so a very strong hand could wrap round and look weak. It now uses 16 bits.
- **The cursor:** pressing LEFT with Highlight playable on stepped the wrong way through the hand, past its end. It now finds the nearest playable card to the left.
- **After the game over screen,** the game now returns to the title properly, and the music restarts.

## Building

Open `Euchre_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
```

This uses the board package's own compiler and settings. It writes `build/rev0/Euchre_CH.bin` and `build/rev1/Euchre_CH.bin`. A build uses about 45.6 KB of the 50.9 KB of flash, and 12.8 KB of the 18.4 KB of RAM.

To pack both into `build/Euchre_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

The menu picture is [docs/cart.png](docs/cart.png). The Pokitto original had no LICENSE file. If you add one at the top of the sketch, `make_chgame.py` includes it in the package.

## Test switches

To check the end screens without playing a whole game, set one of these to `1` at the top of `src/utils/Enums.h` and rebuild. The game skips the splash and title and opens on that screen. Press A to carry on as usual.

| Switch | Opens on |
| --- | --- |
| `DEBUG_ALPHA_WINS` | TEAM ALPHA WINS (Alpha 10, Beta 6) |
| `DEBUG_BETA_WINS` | TEAM BETA WINS (Alpha 6, Beta 10) |
| `DEBUG_MARCH` | MARCH!: you went alone and took all five tricks (Alpha scores 4) |
| `DEBUG_ONE_POINT` | You called and took three tricks (Alpha scores 1) |

Set them back to `0` before building a release. On the computer, `EXTRA=-DDEBUG_MARCH=1 sh scripts/host_test/run.sh` saves the screen as `shots/Jump*.png` without editing the file.

## Testing on a computer

```
sh scripts/host_test/run.sh [games]
```

This plays the game on a Mac with stand-ins for the CHGame library. An autopilot runs through the splash, title, instructions and options, one-player games, the pause screen, a two-player game, and then more one-player games (20 by default). It saves a frame of each screen to `scripts/host_test/shots/`. It checks that every card a computer player plays is allowed and that every game ends, and it stops on any undefined behaviour. `python3 scripts/make_cart.py` remakes `docs/cart.png` from those frames.
