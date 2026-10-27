#include "game.h"

/* A value item shows pressed while its target bits are set (inverted by LIB_ITEM_STYLE_INVERT_VALUE). The colours
 * are swapped each time the pressed bit changes. */
static void windowItemSyncPressed(LibWinItem *item)
{
    u32 targetBits;
    u32 wantPressed;

    targetBits = *(u32 *)item->target & item->mask;
    wantPressed = (targetBits != 0) != ((item->style & LIB_ITEM_STYLE_INVERT_VALUE) != 0);
    if (wantPressed) {
        if ((item->style & LIB_ITEM_STYLE_PRESSED) == 0) {
            Lib_WinItemSwapColors(item);
            item->style |= LIB_ITEM_STYLE_PRESSED;
        }
    } else {
        if ((item->style & LIB_ITEM_STYLE_PRESSED) != 0) {
            Lib_WinItemSwapColors(item);
            item->style &= ~LIB_ITEM_STYLE_PRESSED;
        }
    }
}

/* Draws the bevel of an item: an arrow, a diamond (with its dot), a half box or a box. */
static void windowItemDrawBevel(LibWinItem *item, u32 style)
{
    if (item->style & LIB_ITEM_STYLE_ARROW) {
        PvrHeader_Submit(&g_pvrHeaders[4]);
        Lib_DrawBevelArrow(style, item->color,
            item->rect[0] + 1.0f, item->rect[1] + 1.0f, item->rect[2] - 1.0f, item->rect[3] - 1.0f);
        return;
    }
    if (item->style & LIB_ITEM_STYLE_DIAMOND) {
        PvrHeader_Submit(&g_pvrHeaders[4]);
        Lib_DrawBevelDiamond(style, item->color,
            item->rect[0] + 1.0f, item->rect[1] + 1.0f, item->rect[2] - 1.0f, item->rect[3] - 1.0f);
        if ((item->style & LIB_ITEM_STYLE_PRESSED) != 0 && (item->style & LIB_ITEM_STYLE_DIAMOND_DOT) != 0) {
            PvrHeader_Submit(&g_pvrHeaders[4]);
            Lib_DrawDiamond(item->color2_normal,
                item->rect[0] + 3.0f, item->rect[1] + 2.5f, item->rect[2] - 3.0f, item->rect[3] - 2.5f);
        }
        return;
    }
    if ((style & LIB_BEVEL_GRADIENT) == 0) {
        PvrHeader_Submit(&g_pvrHeaders[4]);
    }
    if (style & LIB_ITEM_STYLE_HALF_BOX) {
        Lib_DrawBevelHalfBox(style, item->color,
            item->rect[0], item->rect[1], item->rect[2], item->rect[3]);
        return;
    }
    Lib_DrawBevelBox(style & LIB_BEVEL_STYLE_MASK, item->color,
        item->rect[0], item->rect[1], item->rect[2], item->rect[3]);
}

/* Draws the frame of a window item (unless it has LIB_ITEM_STYLE_NO_FRAME) and its focus rectangle. Returns 1 when
 * a frame was drawn, 0 when the item is clipped away or drew nothing. */
u32 Lib_WindowDrawItemFrame(LibWinItem *item, u32 extraStyle)
{
    u32 drawStyle;
    u32 drawn = 0;

    if (item->rect[0] > g_clipMaxX) {
        return 0;
    }
    if (g_clipMinX > item->rect[2]) {
        return 0;
    }
    if (item->rect[1] > g_clipMaxY) {
        return 0;
    }
    if (g_clipMinY > item->rect[3]) {
        return 0;
    }

    if (item->type == LIB_ITEM_VALUE) {
        windowItemSyncPressed(item);
    }

    if ((item->style & LIB_ITEM_STYLE_NO_FRAME) == 0) {
        drawStyle = extraStyle | item->style;
        if (item->style & LIB_ITEM_STYLE_FORCE_PRESSED) {
            drawStyle |= LIB_BEVEL_SUNKEN;
        }
        if (item->style & LIB_ITEM_STYLE_INVERT) {
            drawStyle ^= LIB_BEVEL_SUNKEN;
        }
        windowItemDrawBevel(item, drawStyle);
        drawn = 1;
    }

    if (item->style & LIB_ITEM_STYLE_FOCUS_FRAME) {
        g_spriteDepthNoAlpha = sh4_fmac(0.5f, g_libWindowDepthStep, g_spriteDepthNoAlpha);
        PvrHeader_Submit(&g_pvrHeaders[4]);
        Lib_DrawRectFrame(0xff000000u, item->rect[0], item->rect[1], item->rect[2], item->rect[3], 0.9999999f);
        g_spriteDepthNoAlpha = g_spriteDepthNoAlpha - 0.5f * g_libWindowDepthStep;
        return 1;
    }
    return drawn;
}
