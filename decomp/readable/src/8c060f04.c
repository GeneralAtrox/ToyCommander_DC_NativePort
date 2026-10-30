#include "game.h"

/* Scales a 2D vector to unit length. */
static void Vec2_Normalize(Vec2 *v)
{
    f32 lengthSq = sh4_fmac(v->y, v->y, v->x * v->x);
    f32 invLength = sh4_fsrra(lengthSq);

    v->x = v->x * invLength;
    v->y = v->y * invLength;
}

/* Makes p the current projection and derives the screen mapping and frustum edge directions from it.
 * Leaves the addresses of the last edge's y and the frustum slope y in r4..r6, as the original does. */
void Projection_Apply(Projection *p)
{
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
    g_frustumSlopeY = p->scale_y * 0.5f;

    g_frustumEdgeX.x = 1.0f;
    g_frustumEdgeX.y = g_frustumSlopeX;
    Vec2_Normalize(&g_frustumEdgeX);

    g_frustumEdgeY.x = 1.0f;
    g_frustumEdgeY.y = g_frustumSlopeY;
    Vec2_Normalize(&g_frustumEdgeY);

    sh4_set_r(4, (u32)(uintptr_t)&g_frustumEdgeY.y);
    sh4_set_r(5, (u32)(uintptr_t)&g_frustumEdgeY.y);
    sh4_set_r(6, (u32)(uintptr_t)&g_frustumSlopeY);
}
