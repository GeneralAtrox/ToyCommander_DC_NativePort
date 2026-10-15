#include "game.h"

/* Scales the aspect of every viewport in use: its main projection and its inset projection. */
void Viewports_ScaleAspect(f32 scale)
{
    s32 i;
    Viewport *vp;

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        vp = &g_viewports[i];
        if ((vp->flags & VIEWPORT_IN_USE) != 0u) {
            VIEWPORT_PROJ(vp)->scale_x = VIEWPORT_PROJ(vp)->scale_x * scale;
            vp->inset.scale_x = vp->inset.scale_x * scale;
        }
    }
}
