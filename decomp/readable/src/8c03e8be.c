#include "game.h"

/* Sets the viewport's main projection over its screen rectangle, then the inset projection: a VIEW_INSET_SIZE
 * square centred horizontally on the screen, its top at the HUD rectangle's y. */
void Viewport_SetupProjections(Viewport *vp, s32 fov)
{
    s32 inset_top;
    s32 inset_x;

    Projection_SetPerspective(g_pixelAspect, PROJ_DEFAULT_NEAR, PROJ_DEFAULT_FAR, VIEWPORT_PROJ(vp),
                              vp->screen_x, vp->screen_y, vp->screen_w, vp->screen_h, fov);

    inset_top = sh4_ftrc(vp->hud_rect[1]);
    inset_x = vp->screen_x + vp->screen_w / 2 - VIEW_INSET_SIZE / 2;
    Projection_SetPerspective(g_pixelAspect, 1.0f, PROJ_DEFAULT_FAR, &vp->inset,
                              inset_x, inset_top, VIEW_INSET_SIZE, VIEW_INSET_SIZE, fov);
}
