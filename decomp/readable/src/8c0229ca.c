#include "game.h"

/* Appends a button to g_overlayButtons. The highlight sprite is optional (highlight_texture_id 0). Does nothing
 * when the button table is full or a sprite fails to load. */
void Overlay_AddButton(s32 texture_id, s32 highlight_texture_id, s32 x, s32 y, f32 depth, f32 scale)
{
    s32 index;
    OverlayButton *button;
    SpriteTexture *texture;

    index = g_overlayButtonCount;
    if (index >= OVERLAY_BUTTON_MAX) {
        return;
    }
    button = &g_overlayButtons[index];

    if (OverlaySprite_Init(&button->sprite, texture_id) == 0) {
        return;
    }

    if (highlight_texture_id != 0) {
        if (OverlaySprite_Init(&button->highlight, highlight_texture_id) == 0) {
            return;
        }
    } else {
        button->highlight.texture = 0;
    }

    /* The button is as large as its sprite texture. */
    texture = button->sprite.texture;
    if (texture != 0) {
        button->width = texture->width;
        button->height = texture->height;
    } else {
        button->width = 0.0f;
        button->height = 0.0f;
    }

    button->x = (f32)x;
    button->y = (f32)y;
    button->depth = depth;
    button->scale = scale;
    button->base_scale = scale;
    button->anim = OVERLAY_NO_ANIM;
    button->value_4c = 0;
    button->value_50 = 0;
    button->value_54 = 0;

    g_overlayLastKind = OVERLAY_KIND_BUTTON;
    g_overlayLastIndex = g_overlayButtonCount;
    g_overlayButtonCount++;
}
