/* S41: engine library system (project.json extra_functions); designed by its designer.
 * Window drawing (Lib_WindowDraw and its item drawers), the clip rectangle stack and the bevel primitives
 * (Lib_DrawBevel*: flat-shaded TA strips written at r14). */
#ifndef S41_H
#define S41_H

/* Lib_DrawBevel* style bits (also the low bits of a window or item style passed through). */
#define LIB_BEVEL_SUNKEN 0x1          /* swap the light and dark edges (pressed) */
#define LIB_BEVEL_DIR_LEFT 0x4        /* Lib_DrawBevelHalfBox / Lib_DrawBevelArrow direction */
#define LIB_BEVEL_DIR_RIGHT 0x8
#define LIB_BEVEL_DIR_UP 0x10
#define LIB_BEVEL_DIR_DOWN 0x20
#define LIB_BEVEL_DIR_MASK 0x3c
#define LIB_BEVEL_GRADIENT 0x80000    /* gradient fill instead of a flat face */
#define LIB_BEVEL_STYLE_MASK (LIB_BEVEL_SUNKEN | LIB_BEVEL_GRADIENT)
#define LIB_BEVEL_LIGHT_DELTA 30      /* added to each colour channel for the light edge */
#define LIB_BEVEL_DARK_DELTA (-50)    /* added to each colour channel for the dark edge */

/* LibWindow.style bits read by Lib_WindowDraw (s39.h and sdk_lib.h have the others). */
#define LIB_WINDOW_STYLE_NO_BOX 0x1000      /* no bevel box behind the items */
#define LIB_WINDOW_STYLE_NO_HEADER 0x80000  /* the box is drawn without submitting g_pvrHeaders[4] first */
#define LIB_WINDOW_STYLE_INVERT 0x200000    /* the box is drawn with LIB_BEVEL_SUNKEN toggled */

/* LibWinItem.style bits read by Lib_WindowDrawItemFrame / Lib_WindowDrawItemBar. */
#define LIB_ITEM_STYLE_INVERT_VALUE 0x800    /* a value item shows pressed while its bits are clear */
#define LIB_ITEM_STYLE_NO_FRAME 0x1000
#define LIB_ITEM_STYLE_FOCUS_FRAME 0x2000
#define LIB_ITEM_STYLE_GRADIENT LIB_BEVEL_GRADIENT
#define LIB_ITEM_STYLE_FORCE_PRESSED 0x100000
#define LIB_ITEM_STYLE_INVERT 0x200000       /* LIB_BEVEL_SUNKEN toggled */
#define LIB_ITEM_STYLE_BAR_BOX 0x01000000    /* Lib_WindowDrawItemBar: inner bevel box */
#define LIB_ITEM_STYLE_ARROW 0x04000000      /* Lib_DrawBevelArrow (direction in LIB_BEVEL_DIR_*) */
#define LIB_ITEM_STYLE_HALF_BOX 0x08000000   /* Lib_DrawBevelHalfBox */
#define LIB_ITEM_STYLE_DIAMOND 0x10000000    /* Lib_DrawBevelDiamond (radio button) */
#define LIB_ITEM_STYLE_DIAMOND_DOT 0x40000000 /* with DIAMOND: a Lib_DrawDiamond dot in color2_normal; on a
                                               * bar item: the bar rectangle is written back to the rect */

/* Item types drawn by Lib_WindowDrawItemBar (sdk_lib.h has SCROLLBAR 0x800). */
#define LIB_ITEM_BAR_SLIDER 0x10
#define LIB_ITEM_BAR_GAUGE 0x100
#define LIB_ITEM_BAR_PROGRESS 0x8000

/* A bevel primitive as Lib_WindowDrawItemFrame picks it (Lib_DrawBevelBox, HalfBox, Diamond, Arrow). */
typedef void (*LibBevelDrawFn)(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1);

/* LibWinItem.unknown_48: drawn by Lib_WindowDrawItemCustom with the clip set to the item's rectangle. */
typedef void (*LibWinItemDrawFn)(LibWindow *window, s32 itemId);

#endif
