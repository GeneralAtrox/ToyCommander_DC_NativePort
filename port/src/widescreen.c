/* Widescreen (Hor+, the kit's port_widescreen): the frame is wider than 4:3 and the 640x480 screen is its middle, so
 * a full-screen view sees further to each side with the same vertical field of view. Projection_Apply derives the
 * frustum the game culls with from the projection; the wrapper widens its horizontal slope by the frame's width over
 * a 4:3 frame's, for views that fill the screen's width (a split-screen viewport keeps its 4:3 frustum). The screen
 * mapping (centre, scale) is unchanged, so what the 4:3 picture showed is drawn in the same place. With widescreen
 * off (checks, --widescreen off) the wrapper changes nothing. */
#include "game.h"
#include "platform.h"

void Widescreen_ApplyProjection(Projection *p)
{
    f32 k = port_widescreen();
    f32 inv;
    Projection_Apply(p);
    if (k <= 1.0f || p->x != 0 || p->width != 640) {
        return;
    }
    g_frustumSlopeX *= k;
    inv = sh4_fsrra(1.0f + g_frustumSlopeX * g_frustumSlopeX);
    g_frustumEdgeX.x = inv;
    g_frustumEdgeX.y = g_frustumSlopeX * inv;
}
