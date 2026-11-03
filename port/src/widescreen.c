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

/* Draw_Disc, the blue circle behind the title, the help page, player select, the loading screen and the pause menu. Its 36 steps of
 * 0x71c stop 16 fsca units short of a full turn, so a sliver of the radius to the right stays undrawn: less than a pixel
 * at 640x480, a black line at a larger frame. And its rim, at 400, only just reaches a 4:3 screen's corners. The wrapper
 * draws the same fan closed, in steps small enough that an enlarged circle stays round, and scales a circle that filled
 * the screen (radius_b 400 and up) from its centre, its fade too, so its rim passes the frame's farthest corner at any
 * shape and that corner falls where 4:3 shows the fade starting. A small one keeps its size. It only draws: no state of
 * the game changes. A check at its original 4:3 (port_shape_chosen) draws the game's own. */
#define DISC_STEPS 144
#define DISC_RIM_PAST_CORNER 1.25f

static void disc_vertex(f32 x, f32 y, u32 argb, u32 pcw)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = 1e-5f;
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

void Widescreen_DrawDisc(const Vec2 *center, u32 center_argb, u32 mid_argb, u32 rim_argb, f32 radius_a, f32 radius_b)
{
    f32 first_a, first_b, prev_a_x, prev_a_y, prev_b_x, prev_b_y;
    s32 step;
    if (!port_shape_chosen()) {
        Draw_Disc(center, center_argb, mid_argb, rim_argb, radius_a, radius_b);
        return;
    }
    if (radius_b >= 400.0f) {
        f32 dx = center->x - 320.0f;
        f32 dy = center->y - 240.0f;
        f32 corner_x = (dx < 0.0f ? -dx : dx) + 320.0f * port_widescreen();
        f32 corner_y = (dy < 0.0f ? -dy : dy) + 240.0f * port_tallscreen();
        f32 scale = DISC_RIM_PAST_CORNER / (sh4_fsrra(corner_x * corner_x + corner_y * corner_y) * radius_b);
        radius_a *= scale;
        radius_b *= scale;
    }
    first_a = radius_a + center->x;
    first_b = radius_b + center->x;
    prev_a_x = first_a;
    prev_a_y = center->y;
    prev_b_x = first_b;
    prev_b_y = center->y;
    for (step = 1; step <= DISC_STEPS; step++) {
        f32 cur_a_x = first_a;
        f32 cur_a_y = center->y;
        f32 cur_b_x = first_b;
        f32 cur_b_y = center->y;
        if (step < DISC_STEPS) { /* the last step ends exactly on the first point */
            f32 sin_v;
            f32 cos_v;
            sh4_fsca((u32)step * 0x10000u / DISC_STEPS, &sin_v, &cos_v);
            cur_a_x = cos_v * radius_a + center->x;
            cur_a_y = sin_v * radius_a + center->y;
            cur_b_x = cos_v * radius_b + center->x;
            cur_b_y = sin_v * radius_b + center->y;
        }
        disc_vertex(center->x, center->y, center_argb, 0xe0000000u);
        disc_vertex(prev_a_x, prev_a_y, mid_argb, 0xe0000000u);
        disc_vertex(cur_a_x, cur_a_y, mid_argb, 0xe0000000u);
        disc_vertex(prev_b_x, prev_b_y, rim_argb, 0xe0000000u);
        disc_vertex(cur_b_x, cur_b_y, rim_argb, 0xf0000000u);
        prev_a_x = cur_a_x;
        prev_a_y = cur_a_y;
        prev_b_x = cur_b_x;
        prev_b_y = cur_b_y;
    }
}

/* The pause menu draws a snapshot of the last frame behind it. At a frame wider or taller than 4:3 the snapshot holds the
 * whole frame, squeezed to the game's 640x480, and is drawn back over the whole frame, so the world behind the menu does
 * not stop at the 4:3 screen's edges. At 4:3 the whole frame is the screen, and these are the game's own. */
SpriteTexture *Widescreen_SnapshotCapture(void)
{
    SpriteTexture *tex;
    port_read_whole_frame(port_widescreen() > 1.0f || port_tallscreen() > 1.0f);
    tex = Snapshot_Capture();
    port_read_whole_frame(0);
    return tex;
}

s32 Widescreen_FrameBeginWithSnapshot(void)
{
    f32 side = 320.0f * port_widescreen();
    f32 over = 240.0f * port_tallscreen();
    f32 saved_depth;
    if (side <= 320.0f && over <= 240.0f) {
        return Frame_BeginWithSnapshot();
    }
    if (g_frameBeginFn() == 0) {
        return 0;
    }
    if (g_snapshot == NULL) {
        return 1;
    }
    saved_depth = g_spriteDepthNoAlpha;
    g_spriteDepthNoAlpha = SNAPSHOT_DEPTH;
    if (g_snapshotUploadPending != 0u) {
        while (Pvr_TextureQueueBusy() != 0u) {
        }
        g_snapshotUploadPending = 0u;
    }
    Draw_TexturedRectNoDepth(g_snapshot, 320.0f - side, 240.0f - over, 320.0f + side, 240.0f + over,
                             0.0f, 0.0f, g_snapshotUMax, g_snapshotVMax);
    g_spriteDepthNoAlpha = saved_depth;
    return 1;
}
