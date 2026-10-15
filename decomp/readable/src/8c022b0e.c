#include "game.h"

/* Starts the overlay animations on the first call (they all end at the longest duration that is not a scroll),
 * then reports whether they are still running, or a choice was made before they ended. */
s32 Menu_WaitOverlayAnims(void)
{
    s32 count;
    s32 remaining;
    OverlayAnim *anim;
    u32 longest;

    g_menuFlags |= MENU_FLAG_OVERLAY;
    count = g_overlayAnimCount;
    if (count < 1) {
        return MENU_ANIMS_DONE;
    }

    if ((g_menuFlags & MENU_FLAG_ANIMS_WAITING) == 0) {
        longest = 0;
        anim = g_overlayAnims;
        for (remaining = count; remaining > 0; remaining--) {
            if (anim->duration > longest && anim->mode != OVERLAY_ANIM_SCROLL) {
                longest = anim->duration;
            }
            anim->start_time = g_gameTime;
            anim++;
        }

        if (longest == 0) {
            return MENU_ANIMS_DONE;
        }
        g_overlayAnimsEndTime = longest + g_gameTime;
        g_menuFlags |= MENU_FLAG_ANIMS_WAITING;
        return MENU_ANIMS_WAITING;
    }

    if (g_gameTime < g_overlayAnimsEndTime) {
        if (g_menuChoice == MENU_CHOICE_NONE) {
            return MENU_ANIMS_WAITING;
        }
        g_menuFlags &= ~MENU_FLAG_ANIMS_WAITING;
        return MENU_ANIMS_CHOICE;
    }

    g_menuFlags &= ~MENU_FLAG_ANIMS_WAITING;
    return MENU_ANIMS_DONE;
}
