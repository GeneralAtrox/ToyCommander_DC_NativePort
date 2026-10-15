#include "game.h"

/* FPSCR.DN: a denormal fcmp operand counts as a zero of the same sign. */
static f32 dn_flush(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0u) {
        v.u &= 0x80000000u;
    }
    return v.f;
}

static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

/* Projects the point in the accumulator to the screen: x and y are divided by depth
 * when it is in front of the near plane, else left undivided and w is marked behind. */
u64 VecAcc_ProjectToScreen(void)
{
    f32 depth = sh4_fr(12);
    f32 pointX = sh4_fr(14);
    f32 pointY = sh4_fr(13);
    f32 invDepth;
    f32 scaledX;
    f32 scaledY;
    u32 inFront;

    inFront = (dn_flush(depth) > dn_flush(g_nearZ)) ? 1u : 0u;

    scaledX = g_screenScaleX * pointX;
    scaledY = g_screenScaleY * pointY;
    pointX = g_screenCenterX * depth - scaledX;
    pointY = g_screenCenterY * depth - scaledY;

    if (inFront) {
        invDepth = 1.0f / depth;
        pointX = pointX * invDepth;
        pointY = pointY * invDepth;
    } else {
        invDepth = bits_to_f32(SCREEN_POINT_BEHIND);
    }

    sh4_set_fr(13, pointY);
    sh4_set_fr(14, pointX);
    sh4_set_fr(15, invDepth);
    return ((u64)SCREEN_POINT_BEHIND << 32) | (u64)inFront;
}
