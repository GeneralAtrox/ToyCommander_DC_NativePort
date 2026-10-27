#include "game.h"

/* Moves a point that is behind the near plane onto the near plane, along the segment toward the front point. */
static void Clip_BehindPointToNearPlane(ScreenPoint *behind, const ScreenPoint *front)
{
    f32 nearZ = g_nearZ;
    f32 invNearZ = g_invNearZ;
    f32 depthDelta = behind->depth - front->depth;
    f32 s = 1.0f;
    f32 frontXDepth;
    f32 frontYDepth;
    f32 xStep;
    f32 yStep;
    f32 newX;
    f32 newY;

    if ((depthDelta < 0.0f ? -depthDelta : depthDelta) > 1e-6f) {
        s = (behind->depth - nearZ) / depthDelta;
    }

    frontXDepth = front->x * front->depth;
    frontYDepth = front->y * front->depth;
    xStep = frontXDepth - behind->x;
    yStep = frontYDepth - behind->y;
    newX = sh4_fmac(s, xStep, behind->x);
    newY = sh4_fmac(s, yStep, behind->y);

    behind->depth = nearZ;
    behind->w.inv_depth = invNearZ;
    behind->x = newX * invNearZ;
    behind->y = newY * invNearZ;
}

/* Projects both ends of a 3D segment to the screen and draws it as a 2D line.
 * An end behind the near plane is clipped onto the near plane; a segment with both ends behind is skipped. */
void Draw_Line3D(const Vec3 *a, const Vec3 *b, u32 color)
{
    ScreenPoint pa;
    ScreenPoint pb;
    s32 aBehind;
    s32 bBehind;

    Camera_ProjectPoint(&pa, a);
    Camera_ProjectPoint(&pb, b);

    aBehind = (s32)pa.w.bits < 0;
    bBehind = (s32)pb.w.bits < 0;
    if (aBehind && bBehind) {
        return;
    }
    if (aBehind) {
        Clip_BehindPointToNearPlane(&pa, &pb);
    } else if (bBehind) {
        Clip_BehindPointToNearPlane(&pb, &pa);
    }

    Draw_LineProjected(&pa, &pb, color);
}
