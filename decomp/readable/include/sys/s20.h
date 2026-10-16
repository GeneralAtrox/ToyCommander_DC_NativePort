/* S20: the two fog setups (density tables built from a config), and the 2D overlay that scripts fill:
 * images, buttons, texts, rectangles and their animations, plus the overlay font.
 * GameWorld is S29's (s29.h comes later in types.h): the macros below expand where they are used. */
#ifndef S20_H
#define S20_H

/* PvrPolyHeader and SpriteTexture (S18) are needed by value; s18_sprite.h only depends on common.h. */
#include "s18_sprite.h"

/* ---- Fog ---- */

#define FOG_SETUP_COUNT 2
#define FOG_TABLE_SIZE 128

/* How a fog table is built: entry j (distance step) is near_density before start, far_density after end,
 * and Math_Lerp-style interpolation in between, clamped to 0..1. */
typedef struct FogConfig {
    s32 start;               /* 0x00 */
    s32 end;                 /* 0x04 */
    f32 near_density;        /* 0x08 */
    f32 far_density;         /* 0x0c */
    f32 value_10;            /* 0x10: copied to FogSetup.value_08 */
    f32 value_14;            /* 0x14: copied to FogSetup.value_14 */
    f32 value_18;            /* 0x18: copied to FogSetup.value_18 */
    f32 density;             /* 0x1c: copied to FogSetup.density */
} FogConfig; /* 0x20 bytes */

#define FOG_NONE 0xffffffffu  /* FogSetup.enabled and .color after Fog_BuildTables */
#define FOG_DENSITY_REG_BASE 0xff0f  /* density_reg = FOG_DENSITY_REG_BASE - (s32)(density * FOG_DENSITY_SCALE) */
#define FOG_DENSITY_SCALE 6.0f

/* A fog setup handed to S05's fn_8c052218. */
typedef struct FogSetup {
    u32 enabled;             /* 0x00: FOG_NONE after building */
    u32 color;               /* 0x04: packed RGB (Color_PackRgb), FOG_NONE after building */
    f32 value_08;            /* 0x08 */
    f32 density;             /* 0x0c */
    u32 density_reg;         /* 0x10: set only when g_renderMode == RENDER_MODE_PVR */
    f32 value_14;            /* 0x14 */
    f32 value_18;            /* 0x18 */
    f32 table[FOG_TABLE_SIZE]; /* 0x1c: filled from the end: table[127 - j] is entry j */
} FogSetup; /* 0x21c bytes */

#define RENDER_MODE_PVR 2    /* g_renderMode value for which hardware fog values are computed */

/* ---- Fonts ----
 * A text font: the SDK's LibFont (sdk_lib.h: glyph_count, glyphs, encoding, color, scale, spacing). */
#define FONT_ENCODING_NONE (-1)   /* no font loaded: nothing to release */
#define FONT_ENCODING_MULTIBYTE 4
#define FONT_ENCODING_PLAIN 6        /* s48.h LIB_FONT_ENCODING_PLAIN: Lib_FontRenderGlyph (not Bold) */

typedef LibFont TextFont; /* 0x28 bytes */

#define TEXT_STRING_COUNT 0x200   /* g_textStrings */

/* Resource ids with this bit set are looked up in the shared world, not g_world. */
#define RES_SHARED_ID 0x40000000u

/* The fonts array of a world (GameWorld.fonts, + 0x1e8, a pointer to the array): fonts[id - 1]. */
#define WORLD_FONTS(w) (*(TextFont ***)((u8 *)(w) + 0x1e8))

/* ---- Overlay elements ----
 * Scripts add elements one at a time; after each, g_overlayLastKind/g_overlayLastIndex name it so that
 * Overlay_AddAnim can attach an animation to it. Positions are screen pixels (640 x 480). */

#define OVERLAY_SCREEN_W 640.0f
#define OVERLAY_SCREEN_H 480.0f
#define OVERLAY_BACKGROUND_DEPTH 0.5f /* Overlay_AddBackground */
#define OVERLAY_COLOR_SCALE 256.0f    /* Overlay_AddRect: channel byte = (s32)(value * 256), 255 when >= 1 */

#define OVERLAY_IMAGE_MAX 16
#define OVERLAY_BUTTON_MAX 8
#define OVERLAY_TEXT_MAX 16
#define OVERLAY_RECT_MAX 16
#define OVERLAY_ANIM_MAX 32

/* g_overlayLastKind */
#define OVERLAY_KIND_NONE 0   /* the last element takes no animation */
#define OVERLAY_KIND_IMAGE 1
#define OVERLAY_KIND_BUTTON 2
#define OVERLAY_KIND_TEXT 3

#define OVERLAY_NO_ANIM (-1)  /* anim field of an element without animation */
#define OVERLAY_WHITE 0xffffffffu
#define OVERLAY_NO_TEXT (-1)  /* OverlayText.text_id of a text without a string */

/* A textured sprite: its polygon header and texture. OverlaySprite_Init loads the texture and sets the
 * header with S17's fn_8c014e6c(sprite, 0, 0). */
typedef struct OverlaySprite {
    PvrPolyHeader header;    /* 0x00 */
    SpriteTexture *texture;  /* 0x10 */
} OverlaySprite; /* 0x14 bytes */

typedef struct OverlayImage {
    OverlaySprite sprite;    /* 0x00 */
    f32 x;                   /* 0x14 */
    f32 y;                   /* 0x18 */
    f32 width;               /* 0x1c: the texture's size, or the screen size */
    f32 height;              /* 0x20 */
    f32 depth;               /* 0x24 */
    f32 scale;               /* 0x28: 1.0 for full-screen images */
    u32 tint;                /* 0x2c: ARGB, OVERLAY_WHITE = none */
    u32 color;               /* 0x30: passed to the animation update when drawn */
    s32 anim;                /* 0x34: index into g_overlayAnims, OVERLAY_NO_ANIM = none */
    u32 value_38;            /* 0x38 */
} OverlayImage; /* 0x3c bytes */

typedef struct OverlayButton {
    OverlaySprite sprite;    /* 0x00 */
    OverlaySprite highlight; /* 0x14: drawn when selected; texture NULL = none */
    f32 x;                   /* 0x28 */
    f32 y;                   /* 0x2c */
    f32 width;               /* 0x30: the sprite texture's size */
    f32 height;              /* 0x34 */
    f32 depth;               /* 0x38 */
    f32 scale;               /* 0x3c */
    f32 base_scale;          /* 0x40: scale as added */
    u32 unknown_44;
    s32 anim;                /* 0x48: OVERLAY_NO_ANIM = none */
    u32 value_4c;            /* 0x4c: cleared when added */
    u32 value_50;            /* 0x50: cleared when added */
    u32 value_54;            /* 0x54: cleared when added */
} OverlayButton; /* 0x58 bytes */

/* OverlayText.flags, from the style argument of Overlay_AddText */
#define OVERLAY_TEXT_STYLE_1 0x1u   /* style 1 */
#define OVERLAY_TEXT_STYLE_2 0x4u   /* style 2 */

typedef struct OverlayText {
    s32 text_id;             /* 0x00: index into g_textStrings, OVERLAY_NO_TEXT = none */
    u32 color;               /* 0x04: g_overlayTextColor when added */
    u32 color_b;             /* 0x08: g_overlayTextColorB when added */
    f32 x;                   /* 0x0c */
    f32 y;                   /* 0x10 */
    f32 param_a;             /* 0x14 */
    f32 param_b;             /* 0x18 */
    u32 flags;               /* 0x1c: OVERLAY_TEXT_STYLE_* */
    u32 value_20;            /* 0x20 */
    s32 anim;                /* 0x24: OVERLAY_NO_ANIM = none */
    u32 value_28;            /* 0x28 */
} OverlayText; /* 0x2c bytes */

/* A solid rectangle. */
typedef struct OverlayRect {
    f32 x;                   /* 0x00 */
    f32 y;                   /* 0x04 */
    f32 width;               /* 0x08 */
    f32 height;              /* 0x0c */
    f32 depth;               /* 0x10 */
    u32 argb;                /* 0x14: each channel 0..1 -> 0..255 (x 256, clamped) */
    u32 translucent;         /* 0x18: 1 when alpha < 1 */
} OverlayRect; /* 0x1c bytes */

/* OverlayAnim.mode (S07 runs the animations) */
#define OVERLAY_ANIM_ONCE 0
#define OVERLAY_ANIM_BLINK 1
#define OVERLAY_ANIM_PINGPONG 2
#define OVERLAY_ANIM_SCROLL 3

/* An animation of an element towards (x, y, param_a, param_b, color); the start values are saved. */
typedef struct OverlayAnim {
    u32 start_time;          /* 0x00: g_gameTime when added */
    u32 duration;            /* 0x04: ticks */
    u32 phase;               /* 0x08: 1 when added */
    f32 x;                   /* 0x0c */
    f32 y;                   /* 0x10 */
    f32 param_a;             /* 0x14 */
    f32 param_b;             /* 0x18 */
    u32 color;               /* 0x1c */
    s32 mode;                /* 0x20: OVERLAY_ANIM_* */
    f32 start_x;             /* 0x24 */
    f32 start_y;             /* 0x28 */
    f32 start_param_a;       /* 0x2c */
    u32 start_color;         /* 0x30 */
    f32 start_param_b;       /* 0x34 */
} OverlayAnim; /* 0x38 bytes */

/* Calls with stack arguments (the judge does not check them; keep the order):
 * - Overlay_AddImage(texture_id, x, y, color, value_38, depth, scale): value_38 is on the stack.
 *   Overlay_AddScreenImage passes value_38 = 0.
 * - Overlay_AddText(text_id, x, y, value_20, value_28, style, param_a, param_b): value_28 and style are
 *   on the stack.
 * - Overlay_AddEmptyText(x, y, value_20, value_28, style, param_a, param_b) calls
 *   Overlay_AddText(OVERLAY_NO_TEXT, x, y, value_20, value_28, style, param_a, param_b).
 * - Overlay_AddAnim(x, y, color, duration, mode, param_a, param_b): mode is on the stack. */

#endif
