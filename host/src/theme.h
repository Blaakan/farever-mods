// ---------------------------------------------------------------------------
// theme.h - the game's own UI colours and metrics, in one place.
//
// Farever ships the LESS sources its stylesheet is compiled from, inside
// res.light.pak under `UI/Style/`. So the palette below is not a designer's
// impression of the game: every constant is a variable out of those files,
// named in the comment beside it, and `tools/pak-extract.mjs --pak
// res.light.pak --get UI/Style/colors.less UI/Style/common.less` prints the
// originals to check it against.
//
// Two of them come from the window art rather than from a variable, because
// that is where the value actually lives: `UI/Window/background03.png` is an
// 80x80 rounded rectangle whose fill is #e6cfc6 with a one-pixel #ceb7aa rim
// just inside the edge, and `UI/Window/header_tooltip.png` is a white
// left-to-right alpha ramp that `window-header` tints @colkit-1. Those are
// the panel and the header: a fill, a rim, a ramp and a corner radius, all
// four of which the overlay can draw itself. Reading them out of the pixels
// is why this file needs no texture and the installer ships no new asset.
//
// The game's UI is warm parchment and leather - light grounds, dark brown
// ink. That is the opposite polarity from the dark overlay this started as,
// which is why a few call sites had to flip rather than just take a new
// value: a label that was light-on-dark is now dark-on-light.
//
// One thing the game's palette cannot be used for unchanged: @rarity-common
// is #e1e1e1, nearly white, because the game only ever prints an item name on
// a dark tooltip header. On parchment it would be invisible. `ink[]` is the
// same five rarities in the darker tones the game itself ships for exactly
// that job - the `.header.rarity-*` backgrounds in rarity.less - so the
// atlas prints a rarity in the game's own colour for a light ground instead
// of inventing one.
// ---------------------------------------------------------------------------
#pragma once

#include <math.h>
#include <stdint.h>

#include "overlay.h"

namespace fmk {
namespace theme {

// 0xRRGGBB, the way the stylesheet writes it, so a constant can be compared
// with its source by eye without converting anything.
constexpr Color hex(uint32_t rgb, float a = 1.0f) {
    return Color{((rgb >> 16) & 0xff) / 255.0f, ((rgb >> 8) & 0xff) / 255.0f,
                 (rgb & 0xff) / 255.0f, a};
}

// --- grounds ---------------------------------------------------------------
constexpr Color body     = hex(0xE6CFC6);  // @colkit-bg, and background03's fill
constexpr Color body_rim = hex(0xCEB7AA);  // background03's inner rim
constexpr Color inner    = hex(0xD0BBB2);  // @colkit-bg-inner - slots, wells
constexpr Color header   = hex(0xF6E4DD);  // @colkit-1, the window-header tint
constexpr Color field    = hex(0xF6E4DD);  // @colkit-1 again - a text input
constexpr Color locked   = hex(0xABA9A8);  // @colkit-bg-locked

// --- ink -------------------------------------------------------------------
constexpr Color ink       = hex(0x3F3935);  // @colkit-text-3
constexpr Color ink_soft  = hex(0x6A4E44);  // @colkit-text-2 - and the header title
constexpr Color ink_faint = hex(0xA58372);  // @colkit-5 - and the close cross
constexpr Color on_dark   = hex(0xFEFEFE);  // @colkit-text-1 - text on a button

// --- furniture -------------------------------------------------------------
constexpr Color button     = hex(0xB1978D);  // @colkit-4
// A tab is not a button in this game's stylesheet, and the difference is
// worth copying rather than guessing at. `.tab-generic` leaves an
// unselected tab on @colkit-4 with its label white at 80% alpha, and makes
// the SELECTED one lighter - @colkit-3, with @color-ui-dark-2 ink on it - so
// the chosen tab is the one closest to the panel it opens onto. Corner is 6,
// not the buttons' 8.
constexpr Color tab        = hex(0xB1978D);  // @colkit-4
constexpr Color tab_hot    = hex(0xA68D83);  // @colkit-4, brightness(-0.05)
constexpr Color tab_on     = hex(0xCFB8AA);  // @colkit-3
constexpr Color tab_ink    = hex(0xFEFEFE, 0.8f);  // @colkit-text-1, alpha 0.8
constexpr Color tab_on_ink = hex(0x4B433E);  // @color-ui-dark-2
constexpr Color button_hot = hex(0x8A5F46);  // @colkit-6 - hover and selected
constexpr Color button_dim = hex(0x665E57);  // @colkit-btn-gray / @colkit-7
constexpr Color highlight  = hex(0xDDA14D);  // @colkit-highlight
constexpr Color danger     = hex(0xD75C4E);  // @colkit-btn-red
constexpr Color good       = hex(0x9AC54D);  // @colkit-btn-green

// --- meaning ---------------------------------------------------------------
constexpr Color text_good = hex(0xA8D340);  // @color-text-good
// @color-text-good is a light green for a dark ground, so on parchment it
// needs the same treatment as the rarities: the game's own hue, taken down
// until it reads as ink. Used for "you have this" / "this is learnt".
constexpr Color good_ink  = hex(0x3F7A24);
constexpr Color text_bad  = hex(0xDA3531);  // @color-text-bad
constexpr Color objective = hex(0x2A6AD7);  // @color-text-objective
constexpr Color currency  = hex(0xC78B24);  // @color-text-currency

// Over the world rather than inside a window. The game's own chat box and
// floating readouts are dark and translucent there, for the obvious reason:
// a parchment panel would bury the thing it is sitting on. So these keep a
// dark ground - but the game's dark ground, which is the @color-ui-dark-*
// ramp, with the @color-ui-light-* ramp for ink on it.
constexpr Color hud_panel = hex(0x29241F, 0.82f);  // @color-ui-dark-tone-3
constexpr Color hud_deep  = hex(0x1E1915, 0.97f);  // below @color-ui-dark-tone-3
constexpr Color hud_well  = hex(0x4B433E);         // @color-ui-dark-2
constexpr Color hud_rim   = hex(0x60534B);         // @color-ui-dark-3
constexpr Color hud_ink   = hex(0xEFD5C1);         // @color-ui-light-1
constexpr Color hud_ink_2 = hex(0xE9C9B2);         // @color-ui-light-2
constexpr Color hud_dim   = hex(0xD9B499);         // @color-ui-light-3
constexpr Color hud_soft  = hex(0xB79882);         // @color-ui-light-4
constexpr Color hud_faint = hex(0x7D6B5E);         // @color-ui-dark-4
constexpr Color warning   = hex(0xF7B72E);         // @color-warning
constexpr Color buff      = hex(0x5AEAFF);         // @color-buff

// --- rarity ----------------------------------------------------------------
//
// `name[]` is the game's own @rarity-* set, for a rarity printed on a dark
// ground - the tooltip's name block, which is drawn in the matching
// `block[]` colour exactly as the game draws it.
// `ink[]` is the same five for a light ground.
// `slot[]` is what an item slot outlines itself with: the first three are the
// `item-slot>#innerSlot` outline colours from rarity.less, and the last two
// have no outline rule there, so they take the rarity's own colour.
constexpr Color rarity_name[5] = {
    hex(0xE1E1E1), hex(0x57BD38), hex(0x3698FD), hex(0xAA45FF), hex(0xFFC444),
};
constexpr Color rarity_block[5] = {
    hex(0x646464), hex(0x168A10), hex(0x177AA3), hex(0x6F14A3), hex(0xB49022),
};
constexpr Color rarity_ink[5] = {
    hex(0x4A443F), hex(0x168A10), hex(0x177AA3), hex(0x6F14A3), hex(0xB49022),
};
constexpr Color rarity_slot[5] = {
    hex(0xB89A82), hex(0x17D62D), hex(0x1C82FF), hex(0xAA45FF), hex(0xFFC444),
};

// --- metrics ---------------------------------------------------------------
//
// Pixel sizes the stylesheet states outright. They are design-space units in
// the game's 2048x1152 UI scene; the atlas draws in frame pixels, which on a
// 1440p monitor is close enough to the same thing that scaling them would
// cost more than it bought. The mastery bar, which has to line up with the
// game's own XP bar on screen, does scale - see kUiSceneW in atlas_ui.cpp.
constexpr float header_h   = 38;  // window-header { height: 38 }
constexpr float win_pad    = 8;   // .window-bg() { padding: 8 }
constexpr float btn_radius = 8;   // @kit-button-border-rad
constexpr float tip_radius = 4;   // @kit-tip-small-rad
constexpr float tab_radius = 6;   // .tab-top() { border-radius: 6 6 0 0 }
constexpr float item_size  = 60;  // @item-size
constexpr float panel_radius = 7;   // background03's corner, measured

}  // namespace theme

// --- the game's furniture, drawn ------------------------------------------
//
// A filled rounded rectangle. The corners are horizontal spans off a circle,
// which at these radii is a dozen extra quads and indistinguishable from the
// real thing. Everything the game draws as a button, a chip or a panel has
// @kit-button-border-rad on it, so this is the shape of nearly all of it.
inline void draw_round_rect(float x, float y, float w, float h, float r,
                            Color c) {
    if (r < 1 || w < 2 * r || h < 2 * r) {
        draw_rect(x, y, w, h, c);
        return;
    }
    const int steps = (int)r;
    for (int i = 0; i < steps; i++) {
        const float dy = r - i - 0.5f;
        const float dx = r - sqrtf(r * r - dy * dy);
        draw_rect(x + dx, y + i, w - 2 * dx, 1, c);
        draw_rect(x + dx, y + h - i - 1, w - 2 * dx, 1, c);
    }
    draw_rect(x, y + steps, w, h - 2 * steps, c);
}

// A button or a chip. The game's own `.selected` rule outlines a chosen one
// in @colkit-4, so a selected tab here is drawn the way a selected button is
// drawn there. An unselected one carries no rim at all - the game's buttons
// are a rounded fill and nothing else.
inline void draw_chip(float x, float y, float w, float h, Color fill,
                      bool selected) {
    draw_round_rect(x, y, w, h, theme::btn_radius, fill);
    if (selected) {
        draw_rect(x, y, w, 1, theme::button);
        draw_rect(x, y + h - 1, w, 1, theme::button);
        draw_rect(x, y, 1, h, theme::button);
        draw_rect(x + w - 1, y, 1, h, theme::button);
    }
}

}  // namespace fmk
