#include "game.h"

/* Scales the matrix at param_2 into param_1, then copies the Vec3 at offset 0x24 across. */
Transform *Transform_ScaleRot(Transform *out, const Transform *xf, f32 scale)
{
    s32 param_1 = (s32)(uintptr_t)out;
    s32 param_2 = (s32)(uintptr_t)xf;
    Mat3 *dst = (Mat3 *)(uintptr_t)param_1;
    Mat3 *src = (Mat3 *)(uintptr_t)param_2;
    u32 *srcVec = (u32 *)((u8 *)src + 0x24);
    u32 *dstVec = (u32 *)((u8 *)dst + 0x24);
    u32 first;
    u32 second;

    Mat3_Scale(dst, src, scale);

    first = srcVec[0];
    second = srcVec[1];
    dstVec[0] = first;
    dstVec[1] = second;
    dstVec[2] = srcVec[2];

    return (Transform *)(uintptr_t)param_1;
}
