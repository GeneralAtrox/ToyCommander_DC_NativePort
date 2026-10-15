#include "game.h"

/* Multiplies two transforms through the FPU matrix unit (XMTRX) and stores the result in out. */
Transform *Transform_Mul(Transform *out, const Transform *a, const Transform *b)
{
    f32 saved_fr[4];
    s32 i;
    u32 load_mat3_addr;

    /* The original jumps to the address Xmtrx_LoadTransform leaves in r0. */
    load_mat3_addr = ((u32 (*)(const Transform *))Xmtrx_LoadTransform)(b);

    /* The matrix code uses fr12..fr15 as scratch: keep the caller's values. */
    for (i = 0; i < 4; i++) {
        saved_fr[i] = sh4_fr(12 + i);
    }

    sh4_frchg();
    ((void (*)(const Mat3 *))(uintptr_t)load_mat3_addr)(&a->rot);

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);

    sh4_frchg();
    Xmtrx_StoreTransform(out);

    for (i = 3; i >= 0; i--) {
        sh4_set_fr(12 + i, saved_fr[i]);
    }

    return out;
}
