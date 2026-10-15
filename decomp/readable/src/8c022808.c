#include "game.h"

/* Adds a text element to the overlay. Does nothing when the list is full or the text id has no string;
 * text_id OVERLAY_NO_TEXT adds a text without a string. The new element becomes the last overlay element. */
static u32 Overlay_TextFlagsFromStyle(s32 style)
{
    if (style == 1) {
        return OVERLAY_TEXT_STYLE_1;
    }
    if (style == 2) {
        return OVERLAY_TEXT_STYLE_2;
    }
    return 0u;
}

void Overlay_AddText(s32 text_id, s32 x, s32 y, u32 value_20, u32 value_28, s32 style, f32 param_a, f32 param_b)
{
    s32 count;
    OverlayText *text;

    count = g_overlayTextCount;
    if (count >= OVERLAY_TEXT_MAX) {
        return;
    }
    if (text_id != OVERLAY_NO_TEXT) {
        if (text_id >= TEXT_STRING_COUNT) {
            return;
        }
        if (g_textStrings[text_id] == NULL) {
            return;
        }
    }

    text = &g_overlayTexts[count];
    text->text_id = text_id;
    text->x = (f32)x;
    text->y = (f32)y;
    text->param_a = param_a;
    text->param_b = param_b;
    text->color = g_overlayTextColor;
    text->color_b = g_overlayTextColorB;
    text->flags = Overlay_TextFlagsFromStyle(style);
    text->value_20 = value_20;
    text->anim = OVERLAY_NO_ANIM;
    text->value_28 = value_28;

    g_overlayLastKind = OVERLAY_KIND_TEXT;
    g_overlayLastIndex = count;
    g_overlayTextCount = count + 1;
}
