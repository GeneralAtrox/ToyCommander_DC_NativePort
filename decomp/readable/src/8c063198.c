#include "game.h"

/* Transforms v by xf into out and returns out. */
Vec3 *Vec3_Transform(Vec3 *out, const Transform *xf, const Vec3 *v)
{
    /* game.h declares Xmtrx_LoadTransform(void), but the raw code passes xf, xf and v in r4..r6. */
    ((f32 (*)(u32, u32, u32))Xmtrx_LoadTransform)((u32)(uintptr_t)xf, (u32)(uintptr_t)xf, (u32)(uintptr_t)v);
    Xmtrx_TransformPoint(out, v);
    return out;
}
