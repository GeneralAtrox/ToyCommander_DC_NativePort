#include "game.h"

/* Draws the menu overlay: the clock fade or gradient, the two discs, the text box, then the images, the buttons,
 * the texts and the flat rectangles. The animation outputs and the disc centre share one set of locals. */
void Menu_DrawOverlay(void)
{
    Vec2 center;
    u32 elapsed;
    f32 fade;
    u32 alpha_bits;
    u32 argb_top;
    u32 argb_mid;
    u32 argb_bottom;
    u32 center_argb;
    u32 mid_argb;
    u32 rim_argb;
    f32 radius;
    s32 remaining;
    s32 index;
    OverlayImage *image;
    OverlayButton *button;
    OverlayText *text;
    OverlayRect *rect;
    char line[0x400];
    char *text_str;
    char *line_start;
    char *line_end;
    f32 anim_x;
    f32 anim_y;
    f32 anim_depth;
    f32 anim_scale;
    u32 anim_angle;
    u32 anim_done;
    f32 pen_y;
    f32 offset;
    f32 text_width;
    f32 x1;
    f32 y1;
    f32 shrink;
    s32 visible;

    if ((g_menuFlags & 0x10000000u) != 0u) {
        g_menuFlags &= 0xefffffffu;
        if (g_overlayClockStart != 0u) {
            elapsed = g_gameTime - g_overlayClockStart;
            fade = (f32)(s32)elapsed;
            if ((s32)elapsed < 0) {
                fade = fade + 4294967296.0f;
            }
            fade = fade * 0.0009999999f;
            if (fade > 1.0f) {
                g_overlayClockStart = 0u;
                fade = 1.0f;
            }
            alpha_bits = ((u32)sh4_ftrc(fade * 255.0f)) << 24;
            argb_top = 0x00b9bcdcu | alpha_bits;
            argb_mid = 0x001031c9u | alpha_bits;
            argb_bottom = 0x0004192eu | alpha_bits;
            Draw_GouraudRectAlpha(argb_top, argb_top, argb_mid, argb_mid,
                                  0.0f, 0.0f, g_screenWidth - 1.0f, 150.0f, 1e-5f);
            Draw_GouraudRectAlpha(argb_mid, argb_mid, argb_bottom, argb_bottom,
                                  0.0f, 150.0f, g_screenWidth - 1.0f,
                                  *(f32 *)((u8 *)&g_screenWidth + 4) - 1.0f, 1e-5f);
        } else {
            Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
        }
    }

    /* Opaque disc, pulsing with the game clock; cleared once drawn. */
    if (g_overlayDrawDiscA != 0u) {
        center = g_overlayDiscCenterA;
        g_overlayDrawDiscA = 0u;
        radius = sh4_fmac(100.0f, Math_Cos((s32)(g_gameTime * 50u)), 200.0f);
        Draw_DiscOpaque(&center, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, radius, 400.0f);
    }

    /* Translucent disc; the flag value above 1 selects the other palette. */
    if (g_overlayDrawDiscB != 0u) {
        center = g_overlayDiscCenterB;
        if ((s32)g_overlayDrawDiscB > 1) {
            center_argb = 0x00b41e00u;
            mid_argb = 0xdcb41e00u;
            rim_argb = 0xffb41e00u;
        } else {
            center_argb = 0x0011429eu;
            mid_argb = 0xdc11429eu;
            rim_argb = 0xff11429eu;
        }
        Draw_DiscAlpha(&center, center_argb, mid_argb, rim_argb, 300.0f, 400.0f);
        g_overlayDrawDiscB = 0u;
    }

    if ((g_menuFlags & 0x0000c050u) == 0u) {
        TextBox_Draw();
    }

    for (remaining = g_overlayImageCount, image = g_overlayImages; remaining > 0; remaining--, image++) {
        anim_x = image->x;
        anim_y = image->y;
        anim_depth = image->depth;
        anim_scale = image->scale;
        anim_angle = image->color;
        visible = OverlayAnim_Step(image->anim, &anim_x, &anim_y, &anim_depth, &anim_scale,
                                   &anim_angle, &anim_done, image->width);
        if (visible == 0) {
            continue;
        }
        x1 = sh4_fmac(anim_scale, image->width, anim_x);
        y1 = sh4_fmac(anim_scale, image->height, anim_y);
        Menu_DrawSprite(&image->sprite, image->sprite.texture, image->tint, (s32)anim_angle,
                        anim_x, anim_y, x1, y1, anim_depth);
    }

    /* Buttons that are not visible do not advance the index the selected button is compared with. */
    if ((g_menuFlags & 0xc010c050u) == 0u) {
        index = 0;
        for (remaining = g_overlayButtonCount, button = g_overlayButtons; remaining > 0; remaining--, button++) {
            anim_x = button->x;
            anim_y = button->y;
            anim_depth = button->depth;
            anim_scale = button->scale;
            anim_angle = button->unknown_44;
            visible = OverlayAnim_Step(button->anim, &anim_x, &anim_y, &anim_depth, &anim_scale,
                                       &anim_angle, &anim_done, button->width);
            if (visible == 0) {
                continue;
            }
            x1 = sh4_fmac(anim_scale, button->width, anim_x);
            y1 = sh4_fmac(anim_scale, button->height, anim_y);
            if (g_overlaySelectedButton != index) {
                Menu_DrawSprite(&button->sprite, button->sprite.texture, OVERLAY_WHITE, (s32)anim_angle,
                                anim_x, anim_y, x1, y1, anim_depth);
            } else if (button->highlight.texture != 0) {
                Menu_DrawSprite(&button->highlight, button->highlight.texture, OVERLAY_WHITE, (s32)anim_angle,
                                anim_x, anim_y, x1, y1, anim_depth);
            } else {
                /* The selected button has no highlight: its base sprite is drawn shrunk to the base scale. */
                shrink = (button->width * button->base_scale - button->width * button->scale) * 0.5f;
                anim_x = anim_x - shrink;
                anim_y = anim_y - shrink;
                x1 = sh4_fmac(button->base_scale, button->width, anim_x);
                y1 = sh4_fmac(button->base_scale, button->height, anim_y);
                Menu_DrawSprite(&button->sprite, button->sprite.texture, OVERLAY_WHITE, 0,
                                anim_x, anim_y, x1, y1, anim_depth + 0.0009999999f);
            }
            index++;
        }
    }

    for (remaining = g_overlayTextCount, text = g_overlayTexts; remaining > 0; remaining--, text++) {
        anim_x = text->x;
        anim_y = text->y;
        anim_depth = text->param_a;
        anim_scale = text->param_b;
        anim_angle = text->value_20;

        if (text->text_id < 0) {
            /* No string: the level time text, drawn twice (a shadow offset copy, then the text). */
            text_width = Font_GetTextWidth(g_levelTimeText);
            visible = OverlayAnim_Step(text->anim, &anim_x, &anim_y, &anim_depth, &anim_scale,
                                       &anim_angle, &anim_done, text_width);
            if (visible == 0) {
                continue;
            }
            Font_Select(g_overlayFont, anim_scale, 0.0f, 0.0f);
            offset = anim_scale * 2.0f;
            Font_SetColor(g_overlayFont, text->color_b);
            Font_DrawTextRotated((s32)anim_angle, text->flags, g_levelTimeText,
                                 anim_x - offset, anim_y + offset, anim_depth - 0.01f);
            Font_SetColor(g_overlayFont, text->color);
            Font_DrawTextRotated((s32)anim_angle, text->flags, g_levelTimeText,
                                 anim_x, anim_y, anim_depth);
            continue;
        }

        /* The pen starts at the y from before the animation step. */
        pen_y = anim_y;
        text_str = (char *)g_textStrings[text->text_id];
        if (strlen(text_str) > 0x3ffu) {
            text_str[0x3ff] = 0;
        }
        text_width = Font_GetTextWidth(text_str);
        visible = OverlayAnim_Step(text->anim, &anim_x, &anim_y, &anim_depth, &anim_scale,
                                   &anim_angle, &anim_done, text_width);
        if (visible == 0) {
            continue;
        }

        Shc_StrCpyUnaligned(line, text_str, 0u);
        line_start = line;
        for (;;) {
            line_end = strchr(line_start, '\r');
            if (line_end != 0) {
                *line_end = 0;
            }
            Menu_DrawShadowText(line_start, (s32)anim_angle, text->flags, text->color, text->color_b,
                                (s32)anim_done, anim_scale, anim_x, pen_y, anim_depth);
            pen_y = sh4_fmac(38.0f, anim_scale, pen_y);
            if (line_end == 0) {
                break;
            }
            line_start = line_end + 1;
        }
    }

    for (remaining = g_overlayRectCount, rect = g_overlayRects; remaining > 0; remaining--, rect++) {
        if (rect->translucent != 0u) {
            Draw_BeginFlatAlpha();
        } else {
            Draw_BeginFlat();
        }
        Draw_FlatRect(rect->argb, rect->x, rect->y, rect->width, rect->height, rect->depth);
    }
}
