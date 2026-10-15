#include "tc_rt.h"

void fn_8c03c9da(f32 param_1, s32 param_2, s32 param_3)
{
    u32 r13 = (u32)param_2;
    f32 local = param_1;
    f32 k;
    f32 ret;
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    if (param_3 != 0) {
        /* 0x8c03c9e8: copy the float at +0x13c to +0x140 */
        wrf32(r13 + 0x140u, rdf32(r13 + 0x13cu));
        return;
    }

    /* 0x8c03c9f2: local = min(param_1, *(f32 *)0x8c03caa4) */
    k = rdf32(0x8c03caa4u);
    if (!(k > param_1)) {
        local = k;
    }

    /* 0x8c03ca0a: call 0x8c04f16c(fr4 = 0, fr5 = +0x130, fr6 = k, fr7 = local) */
    args.r[0] = (u32)param_2;
    args.r[1] = (u32)param_3;
    args.fr[0] = 0.0f;
    args.fr[1] = rdf32(r13 + 0x130u);
    args.fr[2] = k;
    args.fr[3] = local;
    ret = tc_callf(0x8c04f16cu, &args);

    /* 0x8c03ca0e: store the returned fr0 at +0x140 */
    wrf32(r13 + 0x140u, ret);
}
