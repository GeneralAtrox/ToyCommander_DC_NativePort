/* Widescreen (Hor+, the kit's port_widescreen): the frame is wider than 4:3 and the 640x480 screen is its middle, so
 * a full-screen view sees further to each side with the same vertical field of view. The game's projection and its
 * mesh triangle test run here as native code that takes the frame's shape as a parameter; nothing is patched into
 * the game's memory and put back. A view that fills the screen's width gets a frustum whose horizontal slope is
 * widened by the frame's width over a 4:3 frame's (a split-screen viewport keeps its 4:3 frustum). The screen mapping
 * (centre, scale) is unchanged, so what the 4:3 picture showed is drawn in the same place. At 4:3 (checks,
 * --widescreen off) both compute exactly what the game's own functions do.
 *
 * The frustum only culls drawing: Camera_UpdateFrustum turns the slope into the planes that Grid_VisitVisibleCells,
 * Occluder_InFrustum and MeshNode_CullToFrustum test, and those only pick what is drawn (each visible entity's
 * frame_fn is a draw function). The grid stamp that the walk bumps is bumped again by every gameplay walk before use. */
#include "game.h"
#include "platform.h"

/* Projection_Apply (8c060f04) with the horizontal frustum slope multiplied by wide (1: the game's own). */
static void Projection_ApplyWide(Projection *p, f32 wide)
{
    f32 inv;

    p->size = PROJECTION_SIZE;
    p->offset_x = -((f32)p->width * 0.5f);
    p->offset_y = -((f32)p->height * 0.5f);

    g_curProjection = p;
    g_screenCenterX = (f32)p->x - p->offset_x - 0.5f;
    g_screenCenterY = (f32)p->y - p->offset_y - 0.5f;

    g_screenScaleX = (f32)p->width / p->scale_x;
    g_screenScaleY = (f32)p->height / p->scale_y;
    g_invScreenScaleX = 1.0f / g_screenScaleX;
    g_invScreenScaleY = 1.0f / g_screenScaleY;

    g_farZ = p->far_z;
    g_nearZ = p->near_z;
    g_invNearZ = 1.0f / p->near_z;

    g_frustumSlopeX = p->scale_x * 0.5f;
    if (wide != 1.0f) {
        g_frustumSlopeX *= wide;
    }
    g_frustumSlopeY = p->scale_y * 0.5f;

    /* The edge directions, normalised as the game's Vec2_Normalize does. */
    inv = sh4_fsrra(sh4_fmac(g_frustumSlopeX, g_frustumSlopeX, 1.0f * 1.0f));
    g_frustumEdgeX.x = 1.0f * inv;
    g_frustumEdgeX.y = g_frustumSlopeX * inv;

    inv = sh4_fsrra(sh4_fmac(g_frustumSlopeY, g_frustumSlopeY, 1.0f * 1.0f));
    g_frustumEdgeY.x = 1.0f * inv;
    g_frustumEdgeY.y = g_frustumSlopeY * inv;

    /* The original leaves these addresses in r4..r6. */
    sh4_set_r(4, (u32)(uintptr_t)&g_frustumEdgeY.y);
    sh4_set_r(5, (u32)(uintptr_t)&g_frustumEdgeY.y);
    sh4_set_r(6, (u32)(uintptr_t)&g_frustumSlopeY);
}

void Widescreen_ApplyProjection(Projection *p)
{
    f32 k = port_widescreen();

    Projection_ApplyWide(p, (k > 1.0f && p->x == 0 && p->width == 640) ? k : 1.0f);
}

static u32 f32_bits(f32 f)
{
    union { f32 f; u32 u; } v;
    v.f = f;
    return v.u;
}

/* Lib_MeshTriTest0 (8c070ac0) with the frame's left edge as a parameter: a triangle is skipped when its three screen
 * x are all left of left (0: the game's own test, the sign bits of x) or its three y all negative, and otherwise
 * classified by the sign of its cross product, from the triangle's own x. */
static s32 Lib_MeshTriTestFrom(s32 flip, const f32 *v0, const f32 *v1, const f32 *v2, f32 left)
{
    u32 xSignAll;
    u32 ySignAll;
    f32 leftTerm;
    f32 rightTerm;
    f32 cross;
    f32 eps;

    if (left == 0.0f) {
        xSignAll = f32_bits(v0[1]) & f32_bits(v1[1]) & f32_bits(v2[1]);
    } else {
        xSignAll = f32_bits(v0[1] - left) & f32_bits(v1[1] - left) & f32_bits(v2[1] - left);
    }
    ySignAll = f32_bits(v0[2]) & f32_bits(v1[2]) & f32_bits(v2[2]);
    if (((xSignAll | ySignAll) & 0x80000000u) != 0u) {
        return LIB_TRI_SKIP;
    }

    /* Term by term as the original, so the compiler rounds each product the same way. */
    leftTerm = (v1[1] - v0[1]) * (v2[2] - v0[2]);
    rightTerm = (v1[2] - v0[2]) * (v2[1] - v0[1]);
    cross = leftTerm - rightTerm;
    eps = g_meshCullEpsilon;
    if (cross > eps) {
        return flip != 0 ? LIB_TRI_BACK : LIB_TRI_FRONT;
    }
    if (-eps > cross) {
        return flip != 0 ? LIB_TRI_FRONT : LIB_TRI_BACK;
    }
    return LIB_TRI_SKIP;
}

s32 Widescreen_MeshTriTest0(s32 flip, const f32 *v0, const f32 *v1, const f32 *v2)
{
    f32 side = 320.0f * (port_widescreen() - 1.0f);

    return Lib_MeshTriTestFrom(flip, v0, v1, v2, side > 0.0f ? -side : 0.0f);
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

/* Full-screen menu backgrounds stop at the 4:3 screen's edges, leaving bars at a wider or taller frame. The menus'
 * blue gradient (main menu, options, level select, the briefing: Menu_DrawGradient) and the overlay's fade-in of it
 * (Draw_GouraudRectAlpha) run from top to bottom only, so a rectangle that spans the screen's width is drawn out to
 * the frame's sides as it is; at a taller frame the top and bottom colours carry on flat above and below, so the
 * gradient keeps its height. Nothing in the picture moves or changes size. A check at 4:3 draws the game's own. */
typedef void (*WideRectFn)(u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1, f32 z);

static s32 wide_rect(WideRectFn draw, u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1,
                     f32 z)
{
    f32 side = 320.0f * port_widescreen();
    f32 over = 240.0f * port_tallscreen();
    if (!port_shape_chosen() || (side <= 320.0f && over <= 240.0f) || x0 > 0.0f || x1 < g_screenWidth - 1.0f) {
        return 0;
    }
    x0 = 320.0f - side;
    x1 = 320.0f + side;
    if (over > 240.0f && y0 <= 0.0f) {
        draw(argb_tl, argb_tr, argb_tr, argb_tl, x0, 240.0f - over, x1, y0, z);
    }
    if (y1 >= g_screenHeight - 1.0f) { /* the game stops a row short of the bottom (479): the frame's last row too */
        if (over > 240.0f) {
            draw(argb_bl, argb_br, argb_br, argb_bl, x0, y1, x1, 240.0f + over, z);
        } else {
            y1 = 240.0f + over;
        }
    }
    draw(argb_tl, argb_tr, argb_br, argb_bl, x0, y0, x1, y1, z);
    return 1;
}

void Widescreen_DrawGradient(u32 argb_top, u32 argb_mid, u32 argb_bottom, f32 split_y)
{
    if (!wide_rect(Draw_GouraudRect, argb_top, argb_top, argb_mid, argb_mid, 0.0f, 0.0f, g_screenWidth - 1.0f, split_y,
                   1e-5f)) {
        Menu_DrawGradient(argb_top, argb_mid, argb_bottom, split_y);
        return;
    }
    wide_rect(Draw_GouraudRect, argb_mid, argb_mid, argb_bottom, argb_bottom, 0.0f, split_y, g_screenWidth - 1.0f,
              g_screenHeight - 1.0f, 1e-5f);
}

void Widescreen_GouraudRectAlpha(u32 argb_tl, u32 argb_tr, u32 argb_br, u32 argb_bl, f32 x0, f32 y0, f32 x1, f32 y1, f32 z)
{
    if (!wide_rect(Draw_GouraudRectAlpha, argb_tl, argb_tr, argb_br, argb_bl, x0, y0, x1, y1, z)) {
        Draw_GouraudRectAlpha(argb_tl, argb_tr, argb_br, argb_bl, x0, y0, x1, y1, z);
    }
}

/* A full-screen picture behind a menu (the orange main menu, level select's glow): an opaque overlay image covering
 * the 640x480 screen, unturned. The wrapper draws it once across the whole frame at the same scale and place, with the
 * texture clamped past its edges (the PVR's clamp mode), so each edge's colours carry on into the sides: the picture
 * itself is neither stretched nor repeated. The sprite's header gets the same changes Menu_DrawSprite makes; the clamp
 * bits go only on the copy sent. Anything else (a picture with alpha, turned, smaller, or flipped) is the game's own. */
#define WIDE_TSP_CLAMP_U 0x00010000u
#define WIDE_TSP_CLAMP_V 0x00008000u

void Widescreen_DrawSprite(OverlaySprite *sprite, SpriteTexture *texture, u32 argb, s32 angle, f32 x0, f32 y0, f32 x1,
                           f32 y1, f32 depth)
{
    f32 side = 320.0f * port_widescreen();
    f32 over = 240.0f * port_tallscreen();
    f32 left = x0, right = x1, top = y0, bottom = y1;
    f32 u0, u1, v0, v1;
    PvrPolyHeader header;
    if (!port_shape_chosen() || (side <= 320.0f && over <= 240.0f) || texture == NULL || texture->has_alpha != 0u ||
        angle != 0 || x0 > 0.0f || y0 > 0.0f || x1 < 640.0f || y1 < 480.0f ||
        (sprite->header.tsp & (PVR_TSP_FLIP_U | PVR_TSP_FLIP_V)) != 0u) {
        Menu_DrawSprite(sprite, texture, argb, angle, x0, y0, x1, y1, depth);
        return;
    }
    sprite->header.pcw |= PVR_PCW_TEXTURE;
    sprite->header.texture = texture;
    sprite->header.tsp |= PVR_TSP_IGNORE_TEX_ALPHA;
    header = sprite->header;
    if (320.0f - side < left) {
        left = 320.0f - side;
        right = 320.0f + side;
        header.tsp |= WIDE_TSP_CLAMP_U;
    }
    if (240.0f - over < top) {
        top = 240.0f - over;
        bottom = 240.0f + over;
        header.tsp |= WIDE_TSP_CLAMP_V;
    }
    u0 = (left - x0) / (x1 - x0);
    u1 = (right - x0) / (x1 - x0);
    v0 = (top - y0) / (y1 - y0);
    v1 = (bottom - y0) / (y1 - y0);
    PvrHeader_Submit(&header);
    Menu_WriteTexVertex(left, top, depth, u0, v0, argb, 0xff000000u);
    Menu_WriteTexVertex(right, top, depth, u1, v0, argb, 0xff000000u);
    Menu_WriteTexVertex(left, bottom, depth, u0, v1, argb, 0xff000000u);
    Menu_WriteTexVertexEnd(right, bottom, depth, u1, v1, argb, 0xff000000u);
}

/* The backdrop of the VM menu's screens is a repeating pattern (2.67 by 2 repeats over the screen). The wrapper draws
 * the same quad out to the frame's edges with its texture coordinates carried on at the same rate, so the pattern
 * continues at its own size, to the frame's last row (the game's quad stops a row short). */
#define BACKDROP_U_PER_X (2.6699998f / 639.0f)
#define BACKDROP_V_PER_Y (2.0f / 479.0f)

void Widescreen_DrawBackdrop(void)
{
    f32 side = 320.0f * port_widescreen();
    f32 over = 240.0f * port_tallscreen();
    f32 left = 320.0f - side, right = 320.0f + side, top = 240.0f - over, bottom = 240.0f + over;
    if (!port_shape_chosen() || (side <= 320.0f && over <= 240.0f)) {
        Menu_DrawBackdrop();
        return;
    }
    PvrHeader_Submit(&g_menuBackdropSprite.header);
    Menu_WriteTexVertex(left, top, 1e-05f, left * BACKDROP_U_PER_X, top * BACKDROP_V_PER_Y, 0xffffffffu, 0xff000000u);
    Menu_WriteTexVertex(right, top, 1e-05f, right * BACKDROP_U_PER_X, top * BACKDROP_V_PER_Y, 0xffffffffu, 0xff000000u);
    Menu_WriteTexVertex(left, bottom, 1e-05f, left * BACKDROP_U_PER_X, bottom * BACKDROP_V_PER_Y, 0xffffffffu,
                        0xff000000u);
    Menu_WriteTexVertexEnd(right, bottom, 1e-05f, right * BACKDROP_U_PER_X, bottom * BACKDROP_V_PER_Y, 0xffffffffu,
                           0xff000000u);
}

/* The game's vertical-blank callback (Debug_SetBorderColorForState) paints the border a debug colour every blank: pale
 * yellow, or red or green in two states. On the console nobody saw it, as the 640x480 picture filled a 60 Hz screen. In
 * a wider or taller frame the kit shows the border around a picture that draws nothing past the screen, so the movies
 * had yellow bars. Here the border keeps the colour the game's display set-up gives it (Display_InitHardware: black).
 * The game reads nothing back, so nothing else changes. --border-debug on keeps the debug colours. */
void Widescreen_DebugBorder(const s32 *state)
{
    static int keep = -1;
    if (keep < 0) {
        const char *v = host_arg("--border-debug");
        keep = v != NULL && v[0] == 'o' && v[1] == 'n';
    }
    if (keep) {
        Debug_SetBorderColorForState(state);
    }
}
