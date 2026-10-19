/* Widescreen (Hor+, the kit's port_widescreen): the frame is wider than 4:3 and the 640x480 screen is its middle, so
 * a full-screen view sees further to each side with the same vertical field of view. Projection_Apply derives the
 * frustum the game culls with from the projection; the wrapper widens its horizontal slope by the frame's width over
 * a 4:3 frame's, for views that fill the screen's width (a split-screen viewport keeps its 4:3 frustum). The screen
 * mapping (centre, scale) is unchanged, so what the 4:3 picture showed is drawn in the same place. With widescreen
 * off (checks, --widescreen off) the wrappers change nothing. */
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

/* Lib_MeshTriTest0 skips a mesh triangle whose three screen x are all negative: wholly left of the 640-pixel screen.
 * Widescreen draws left of it, so the wrapper moves the test to the frame's left edge: the three points' x move
 * right by the side's width for the call (the facing test, a cross product, does not change) and get their own
 * values back after it. */
s32 Widescreen_MeshTriTest0(s32 flip, const f32 *v0, const f32 *v1, const f32 *v2)
{
    f32 side = 320.0f * (port_widescreen() - 1.0f);
    f32 *v[3];
    f32 x[3];
    s32 result;
    s32 i;
    if (side <= 0.0f) {
        return Lib_MeshTriTest0(flip, v0, v1, v2);
    }
    v[0] = (f32 *)v0;
    v[1] = (f32 *)v1;
    v[2] = (f32 *)v2;
    for (i = 0; i < 3; i++) {
        x[i] = v[i][1];
    }
    for (i = 0; i < 3; i++) {
        v[i][1] = x[i] + side;
    }
    result = Lib_MeshTriTest0(flip, v0, v1, v2);
    for (i = 2; i >= 0; i--) {
        v[i][1] = x[i];
    }
    return result;
}
