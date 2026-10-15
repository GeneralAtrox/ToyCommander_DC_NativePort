#include "game.h"

/* Centre of a viewport along one axis: (2 * origin + size) / 2. The sum is unsigned, then converted to float. */
static f32 SpareViewport_CentreAxis(s32 origin, s32 size)
{
    u32 doubled_sum = (u32)origin + (u32)origin + (u32)size;

    return (f32)(s32)doubled_sum * 0.5f;
}

/* Draws the spare HUD marker at the centre of the one viewport that is not in use. Does nothing unless the
 * scene is in group 9 and exactly three viewports are in use. */
void Hud_DrawSpareViewport(void)
{
    Viewport *spare = 0;
    u32 active_count = 0;
    s32 i;
    s32 left;
    s32 top;
    s32 width;
    s32 height;
    f32 center[2];
    SpriteTexture *tex;

    if (g_sceneIsGroup9 == 0) {
        return;
    }

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *vp = &g_viewports[i];

        if ((vp->flags & VIEWPORT_ACTIVE_MASK) == 0) {
            spare = vp;
        } else {
            active_count++;
        }
    }
    if (active_count != VIEWPORT_COUNT - 1) {
        return;
    }

    left = VIEWPORT_SCREEN_X(spare);
    top = VIEWPORT_SCREEN_Y(spare);
    width = VIEWPORT_SCREEN_W(spare);
    height = VIEWPORT_SCREEN_H(spare);
    Pvr_SetClipRect(left, top, left + width, top + height);

    /* center[0] and center[1] are passed to Draw_DiscOpaque by address. */
    center[0] = SpareViewport_CentreAxis(left, width);
    center[1] = SpareViewport_CentreAxis(top, height);
    Draw_DiscOpaque((const Vec2 *)center, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f, 200.0f);

    tex = Texture_Get(0x4000000au);
    Sprite_DrawCentered(&g_hudHeader, tex, center[0], center[1], 0.1002f);
}
