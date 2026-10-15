#include "game.h"

/* Attaches an animation to the element the script added last and starts it in the next free g_overlayAnims slot.
 * Does nothing when the slots are full, animations are off, or the last element has no animation. */
void Overlay_AddAnim(s32 x, s32 y, u32 color, u32 duration, s32 mode, f32 param_a, f32 param_b)
{
    s32 count = g_overlayAnimCount;
    s32 kind = g_overlayLastKind;
    s32 index;
    OverlayAnim *anim;

    if (count >= OVERLAY_ANIM_MAX) {
        return;
    }
    if (!g_overlayAnimsEnabled) {
        return;
    }
    if (kind == OVERLAY_KIND_NONE) {
        return;
    }

    index = g_overlayLastIndex;
    if (kind == OVERLAY_KIND_TEXT) {
        g_overlayTexts[index].anim = count;
    } else if (kind == OVERLAY_KIND_IMAGE) {
        g_overlayImages[index].anim = count;
    } else if (kind == OVERLAY_KIND_BUTTON) {
        g_overlayButtons[index].anim = count;
    }

    anim = &g_overlayAnims[count];
    anim->start_time = g_gameTime;
    anim->duration = duration;
    anim->phase = 1u;
    anim->x = (f32)x;
    anim->start_x = anim->x;
    anim->y = (f32)y;
    anim->start_y = anim->y;
    anim->param_a = param_a;
    anim->start_param_a = param_a;
    anim->param_b = param_b;
    anim->start_param_b = param_b;
    anim->color = color;
    anim->start_color = color;
    anim->mode = mode;

    g_overlayLastKind = OVERLAY_KIND_NONE;
    g_overlayAnimCount = count + 1;
}
