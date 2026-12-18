#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images/).

    python3 scripts/convert_pokitto_art.py            (from anywhere)
    python3 scripts/convert_pokitto_art.py --force    (redo every PNG)
    python3 scripts/convert_pokitto_art.py Title Dealer (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto drew on 220 x 176; CHGame has 128 x 128, and the table is laid
out afresh for it (Layout in src/utils/Enums.h). So the art comes three ways:

  - SCALED: the big lettering (EUCHRE, MARCH!, TEAM ALPHA WINS ...), the
    tapes, the swap arrows, the seats and the table's watermark are shrunk
    from the Pokitto's: each new pixel takes the colour that covers most of
    it, clear if half or more of it is clear.
  - NATIVE: pieces that already fit (the title's suits and their turning
    frames, the sound icons, the tape arrows) are copied at their own size.
  - MADE: the cards, their ranks and suits (Press Play On Tape's 5 x 7 and
    5 x 6 glyphs, as the CHGame casino games have them), the tokens, the
    speech bubbles, the check boxes and the border are drawn here in the
    original's colours, at a size the 128 x 128 table can hold.

The Pokitto images are read from their headers (original/src/images/**/*.h),
so the colours are its palette indices exactly. The PNGs are indexed in
CHGame's palette (make_art.py's PAL), index 15 clear.
"""

import argparse
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src"
ART = ROOT / "art"

sys.path.insert(0, str(ROOT / "scripts"))
from make_art import PAL  # noqa: E402

CLEAR = 15


def to_ch(c):
    """A Pokitto colour index to CHGame's: its 14 (clear) and 15 change places."""
    return 15 if c == 14 else (14 if c == 15 else c)


# --- the Pokitto images ------------------------------------------------------

def load_all():
    """name -> rows of CHGame colour indices, from every header under original/src."""
    images = {}
    for f in sorted(SRC.rglob("*.h")):
        m = re.search(r"uint8_t\s+(\w+)\[\]\s*=\s*\{(.*?)\}", f.read_text(errors="ignore"), re.S)
        if not m:
            continue
        n = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(2))]
        w, h, d = n[0], n[1], n[2:]
        bpr = (w + 1) // 2
        if len(d) != bpr * h:
            continue
        images[m.group(1)] = [[to_ch((d[y * bpr + x // 2] >> 4) if x % 2 == 0 else (d[y * bpr + x // 2] & 15))
                               for x in range(w)] for y in range(h)]
    return images


def scale(px, factor, outline_weight=0.55):
    """Each new pixel takes the colour covering most of its area (clear if half or more is clear);
    black (the outline) counts for outline_weight of its area against the colours."""
    h, w = len(px), len(px[0])
    tw, th = max(1, round(w * factor)), max(1, round(h * factor))
    out = []
    for ty in range(th):
        y0, y1 = ty * h / th, (ty + 1) * h / th
        row = []
        for tx in range(tw):
            x0, x1 = tx * w / tw, (tx + 1) * w / tw
            area = {}
            for sy in range(int(y0), min(h, int(y1 + 0.999))):
                oy = min(y1, sy + 1) - max(y0, sy)
                if oy <= 0:
                    continue
                for sx in range(int(x0), min(w, int(x1 + 0.999))):
                    ox = min(x1, sx + 1) - max(x0, sx)
                    if ox > 0:
                        c = px[sy][sx]
                        area[c] = area.get(c, 0) + ox * oy
            total = sum(area.values())
            if area.get(CLEAR, 0) >= total / 2:
                row.append(CLEAR)
                continue
            area.pop(CLEAR, None)
            row.append(max(area, key=lambda c: area[c] * (outline_weight if c == 0 else 1)))
        out.append(row)
    return out


def trim(px):
    """Drop clear rows and columns round the edge."""
    rows = [i for i, r in enumerate(px) if any(c != CLEAR for c in r)]
    cols = [i for i in range(len(px[0])) if any(r[i] != CLEAR for r in px)]
    return [r[cols[0]:cols[-1] + 1] for r in px[rows[0]:rows[-1] + 1]]


# name in art/ -> (Pokitto image, scale)
SCALED = {
    "Title": ("Title", 0.58),               # EUCHRE, on the title and over a Euchre (a hand lost)
    "Title_Card": ("Card_Blue", 0.58),      # the cards behind the title
    "March": ("March", 0.58),               # MARCH! (all five tricks alone)
    "Watermark": ("Background", 0.58),      # EUCHRE on the felt
    "EOG_Team": ("EOG_Team", 0.66),         # TEAM / ALPHA or BETA / WINS
    "EOG_Alpha": ("EOG_Alpha", 0.66),
    "EOG_Beta": ("EOG_Beta", 0.66),
    "EOG_Wins": ("EOG_Wins", 0.66),
    "Big_One": ("One_04", 0.58),            # the points at the end of a hand (grown by the game)
    "Big_Two": ("Two_04", 0.58),
    "Big_Four": ("Four_04", 0.58),
    "Big_Plus": ("Plus_04", 0.58),
    "Big_Minus": ("Minus_04", 0.58),
    "Swap_00": ("Swap_00", 0.58),           # the arrow between two players' turns
    "Swap_01": ("Swap_01", 0.58),
    "Tape_Green": ("GreenTape_Shadow", 0.58),   # the music, on the pause screen
    "Tape_Red": ("RedTape_Shadow", 0.58),
    "Tape_Blue": ("BlueTape_Shadow", 0.58),
    "Seat_Bot": ("Seat_Bot", 0.58),         # the table on the options screen
    "Seat_Top": ("Seat_Top", 0.58),
    "Seat_Left": ("Seat_Left", 0.58),
    "Seat_Right": ("Seat_Right", 0.58),
    "Seat_Bot_Disabled": ("Seat_Bot_Disabled", 0.58),
    "Seat_Top_Disabled": ("Seat_Top_Disabled", 0.58),
    "Seat_Left_Disabled": ("Seat_Left_Disabled", 0.58),
    "Seat_Right_Disabled": ("Seat_Right_Disabled", 0.58),
}

# name in art/ -> Pokitto image, copied at its own size.
NATIVE = {
    "Title_Suits": "Suits",
    "Sound_Both": "Sound_Both_White",
    "Sound_Music": "Sound_Music_White",
    "Sound_SFX": "Sound_SFX_White",
    "Sound_None": "Sound_None_White",
    "Arrow_Left": "ArrowLeft",
    "Arrow_Right": "ArrowRight",
}
for s in range(4):
    for f in range(5):
        NATIVE[f"Suit_Turn_{s}{f}"] = f"Suits_{s:02d}_{f:02d}"


# --- drawn here ---------------------------------------------------------------

BLACK, NAVY, BURGUNDY, GREEN, DARK_GREEN, DARK_GREY, LIGHT_GREY, WHITE, RED, ORANGE, YELLOW, \
    BRIGHT_GREEN, BLUE, LAVENDER, PALE_GREY = range(15)

CARD_W, CARD_H = 20, 28

# Press Play On Tape's glyphs (as CHSolitaire / CHBlackjack have them): columns, bit 0 the top row.
SUIT_GLYPH = {      # 5 x 6
    "Clubs": (0x0C, 0x2F, 0x37, 0x2F, 0x0C), "Diamonds": (0x0C, 0x1E, 0x3F, 0x1E, 0x0C),
    "Spades": (0x0C, 0x2E, 0x3F, 0x2E, 0x0C), "Hearts": (0x0E, 0x1F, 0x3E, 0x1F, 0x0E),
}
SUIT_COLOUR = {"Clubs": BLACK, "Spades": BLACK, "Diamonds": RED, "Hearts": RED}
RANK_GLYPH = {      # 5 x 7 (10: 7 x 7)
    "9": (0x06, 0x4F, 0x49, 0x7F, 0x3E), "10": (0x42, 0x7F, 0x40, 0x3E, 0x41, 0x41, 0x3E),
    "J": (0x20, 0x60, 0x41, 0x7F, 0x3F), "Q": (0x3E, 0x7F, 0x41, 0x3F, 0x5E),
    "K": (0x7F, 0x7F, 0x1C, 0x36, 0x63), "A": (0x7E, 0x7F, 0x09, 0x7F, 0x7E),
}
# The 3 x 5 lettering (CHGame's text35): columns, bit 0 the top row.
FONT35 = {"D": (0x1F, 0x11, 0x0E), "E": (0x1F, 0x15, 0x11), "U": (0x1F, 0x10, 0x1F), "C": (0x1F, 0x11, 0x11),
          "H": (0x1F, 0x04, 0x1F), "R": (0x1F, 0x05, 0x1B)}


def blank(w, h, c=CLEAR):
    return [[c] * w for _ in range(h)]


def glyph(px, x, y, cols, c, rows=8):
    for i, bits in enumerate(cols):
        for r in range(rows):
            if bits >> r & 1:
                px[y + r][x + i] = c


def rect(px, x, y, w, h, c):
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            px[yy][xx] = c


INSET = {1: (1,), 2: (2, 1), 3: (3, 1, 1)}


def round_rect(w, h, r, fill, edge):
    """A filled rounded rectangle with a 1 px edge, pixel-art corners (CHGame's fillRound style)."""
    px = blank(w, h)
    ins = INSET.get(r, ())
    for y in range(h):
        k = ins[y] if y < len(ins) else (ins[h - 1 - y] if h - 1 - y < len(ins) else 0)
        for x in range(k, w - k):
            px[y][x] = fill
    # The edge: every filled pixel next to a clear one (or the border).
    out = [row[:] for row in px]
    for y in range(h):
        for x in range(w):
            if px[y][x] == CLEAR:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not (0 <= nx < w and 0 <= ny < h) or px[ny][nx] == CLEAR:
                    out[y][x] = edge
    return out


def rot90(px):
    """Turned a quarter clockwise."""
    h, w = len(px), len(px[0])
    return [[px[h - 1 - x][y] for x in range(h)] for y in range(w)]


def card_front(edge=DARK_GREY, face=WHITE, double=False):
    px = round_rect(CARD_W, CARD_H, 3, face, edge)
    if double:      # the highlighted card: a second ring inside the first
        inner = round_rect(CARD_W - 2, CARD_H - 2, 2, face, edge)
        for y in range(CARD_H - 2):
            for x in range(CARD_W - 2):
                if inner[y][x] == edge:
                    px[y + 1][x + 1] = edge
    return px


def card_back():
    """The Pokitto's red back: a white rim, then red with a burgundy lattice."""
    px = round_rect(CARD_W, CARD_H, 3, WHITE, DARK_GREY)
    for y in range(2, CARD_H - 2):
        for x in range(2, CARD_W - 2):
            px[y][x] = RED
    for y in range(3, CARD_H - 3):
        for x in range(3, CARD_W - 3):
            if (x + y) % 4 == 0 or (x - y) % 4 == 0:
                px[y][x] = BURGUNDY
    # A white diamond in the middle, as the original's centre medallion.
    cx, cy = CARD_W // 2, CARD_H // 2
    for i in range(4):
        for x in range(cx - i - 1, cx + i + 1):
            px[cy - 3 + i][x] = WHITE
            px[cy + 3 - i][x] = WHITE
    for x in range(cx - 4, cx + 4):
        px[cy][x] = WHITE
    return px


def rank(name):
    cols = RANK_GLYPH[name]
    px = blank(len(cols), 7)
    glyph(px, 0, 0, cols, BLACK, 7)
    return px


def suit(name):
    px = blank(5, 6)
    glyph(px, 0, 0, SUIT_GLYPH[name], SUIT_COLOUR[name], 6)
    return px


def token(w, fill, letter=None):
    """A round token 7 high (the Pokitto's tricks and points markers), with a dark rim below."""
    px = round_rect(w, 7, 2, fill, fill)
    for x in range(2, w - 2):
        px[6][x] = DARK_GREY if fill == ORANGE else BLACK
    px[5][1] = px[5][w - 2] = DARK_GREY if fill == ORANGE else BLACK
    if letter:
        glyph(px, (w - 3) // 2, 1, FONT35[letter], WHITE, 5)
    return px


def bubble(direction):
    """A speech bubble: a 36 x 15 body (two lines of the 3 x 5 font) and a tail toward the speaker."""
    bw, bh = 36, 15
    body = round_rect(bw, bh, 3, WHITE, LIGHT_GREY)
    if direction == "Bottom":           # the speaker is below: the tail points down
        px = blank(bw, bh + 3)
        for y in range(bh):
            px[y] = body[y][:]
        for i, (a, b) in enumerate(((7, 12), (7, 10), (7, 8))):
            for x in range(a, b):
                px[bh - 1 + i][x] = WHITE
            px[bh - 1 + i][a - 1 if i else a - 1] = LIGHT_GREY
            px[bh - 1 + i][b] = LIGHT_GREY
        return px
    if direction == "Top":
        return [row[:] for row in reversed(bubble("Bottom"))]
    if direction == "Left":             # the speaker is to the left: the tail points left
        px = blank(bw + 3, bh)
        for y in range(bh):
            px[y][3:] = body[y][:]
        for i, (a, b) in enumerate(((5, 10), (6, 9), (7, 8))):
            x = 2 - i
            for y in range(a, b):
                px[y][x] = WHITE
            px[a - 1][x] = LIGHT_GREY
            px[b][x] = LIGHT_GREY
        return px
    if direction == "Right":
        return [list(reversed(row)) for row in bubble("Left")]
    raise ValueError(direction)


def checkbox(checked):
    px = blank(7, 7, LIGHT_GREY)
    rect(px, 1, 1, 5, 5, DARK_GREY if checked else WHITE)
    if not checked:
        rect(px, 1, 1, 5, 1, PALE_GREY)
    return px


def border(src):
    """The options and rules screens' left edge: the Pokitto's EUCHRE strip (32 x 176) shrunk by
    the height it has to fill, 128 / 176."""
    return scale(src, 128 / 176)


def made(name, images):
    if name == "Card_Front":
        return card_front()
    if name == "Card_Front_Highlight":
        return card_front(ORANGE, WHITE, double=False)
    if name == "Card_Front_Disabled":
        return card_front(DARK_GREY, PALE_GREY)
    if name == "Card_Back":
        return card_back()
    if name == "Card_Front_Side":
        return rot90(card_front())
    if name == "Card_Back_Side":
        return rot90(card_back())
    if name.startswith("Rank_"):
        r = name.split("_")[1]
        return rot90(rank(r)) if name.endswith("_Side") else rank(r)
    if name.startswith("Suit_") and not name.startswith("Suit_Turn"):
        s = name.split("_")[1]
        return rot90(suit(s)) if name.endswith("_Side") else suit(s)
    if name == "Dealer":
        return token(7, ORANGE, "D")
    if name == "Token_Tricks":
        return token(7, BURGUNDY)
    if name == "Token_Points":
        return token(9, ORANGE)
    if name.startswith("Bubble_"):
        return bubble(name.split("_")[1])
    if name == "Checkbox_Empty":
        return checkbox(False)
    if name == "Checkbox_Checked":
        return checkbox(True)
    if name == "Border":
        return border(images["LeftBorder"])
    raise KeyError(name)


MADE = ["Card_Front", "Card_Front_Highlight", "Card_Front_Disabled", "Card_Back", "Card_Front_Side", "Card_Back_Side"] + \
       [f"Rank_{r}{s}" for s in ("", "_Side") for r in ("9", "10", "J", "Q", "K", "A")] + \
       [f"Suit_{n}{s}" for s in ("", "_Side") for n in ("Spades", "Clubs", "Diamonds", "Hearts")] + \
       ["Dealer", "Token_Tricks", "Token_Points", "Bubble_Bottom", "Bubble_Left", "Bubble_Top", "Bubble_Right",
        "Checkbox_Empty", "Checkbox_Checked", "Border"]


# --- out -----------------------------------------------------------------------

def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = []
    for c in PAL:
        flat += c
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="only these (default: those not yet in art/)")
    ap.add_argument("--force", action="store_true", help="redo every PNG, even ones already in art/")
    a = ap.parse_args()

    images = load_all()
    ART.mkdir(exist_ok=True)
    wanted = set(a.names)
    made_n = 0
    for name in list(SCALED) + list(NATIVE) + MADE:
        if wanted and name not in wanted:
            continue
        if not wanted and not a.force and (ART / f"{name}.png").exists():
            continue
        if name in SCALED:
            src, factor = SCALED[name]
            px = trim(scale(images[src], factor))
        elif name in NATIVE:
            px = images[NATIVE[name]]         # not trimmed: the turning suits' frames stay in register
        else:
            px = made(name, images)
        save(name, px)
        made_n += 1
    print(f"{made_n} PNGs written to {ART.relative_to(ROOT)}/")


if __name__ == "__main__":
    main()
