#include "tc_rt.h"

/* Loads fr4..fr9 into the call's float argument registers. fr10 and fr11 are not written by this
   function, so they are passed as zero. */
static void fill_fr(TcArgs *args, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9)
{
    args->fr[0] = f4;
    args->fr[1] = f5;
    args->fr[2] = f6;
    args->fr[3] = f7;
    args->fr[4] = f8;
    args->fr[5] = f9;
    args->fr[6] = 0.0f;
    args->fr[7] = 0.0f;
}

f32 fn_8c05fe5c(s32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, f32 param_5, f32 param_6, f32 param_7, u32 param_8)
{
    /* sp_arg is the caller's stack pointer at entry (param_5..param_8 live there).
       frame is r15 after the prologue: 7 pushes plus add #-0x14 gives entry sp - 0x30. */
    u32 sp_arg = 0x8cffe000u;
    u32 frame = sp_arg - 0x30u;
    u32 p;
    u32 q = param_r7;
    u32 r10 = param_r5;
    u32 r8 = (u32)param_r6;
    u32 r9 = param_8;
    u32 t;
    u32 t1;
    u32 t2;
    u32 t3;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    TcArgs args;

    wr32(frame + 4u, (u32)param_r4);
    f3 = rdf32(0x8c0a0ee4u);
    wrf32(frame, f3);
    p = rd32(frame + 4u);

    f9 = rdf32(p + 0x24u);
    f7 = param_5 - f9;
    f8 = rdf32(p + 0x28u);
    f5 = param_6 - f8;
    f4 = rdf32(p + 0x2cu);
    f6 = param_7 - f4;
    wrf32(sp_arg + 8u, f6);
    wrf32(sp_arg + 4u, f5);
    wrf32(sp_arg, f7);

    args.r[0] = q;
    args.r[1] = sp_arg;
    args.r[2] = r9;
    args.r[3] = r10;
    fill_fr(&args, f4, f5, f6, f7, f8, f9);
    f4 = tc_callf(0x8c05dd10u, &args);

    if (r8 == 0u) {
        wrf32(frame, f4);
    }

    f2 = rdf32(q);
    f3 = rdf32(0x8c0a0ee4u);
    if (f2 == f3) {
        return rdf32(frame);
    }

    while (r8 != 0u) {
        r8 = r8 - 1u;

        args.r[0] = r10;
        args.r[1] = sp_arg;
        args.r[2] = r9;
        args.r[3] = r10;
        fill_fr(&args, f4, f5, f6, f7, f8, f9);
        t = tc_call(0x8c05b424u, &args);
        r10 = t;

        args.r[0] = frame + 8u;
        args.r[1] = sp_arg;
        args.r[2] = r9;
        args.r[3] = t;
        fill_fr(&args, f4, f5, f6, f7, f8, f9);
        f4 = tc_callf(0x8c05dd10u, &args);

        f3 = rdf32(frame);
        if (f3 > f4) {
            wrf32(frame, f4);
            t1 = rd32(frame + 8u);
            t2 = rd32(frame + 0xcu);
            wr32(q, t1);
            wr32(q + 4u, t2);
            t3 = rd32(frame + 0x10u);
            wr32(q + 8u, t3);
        }
    }

    p = rd32(frame + 4u);
    f7 = rdf32(q);
    f9 = rdf32(p + 0x24u);
    f6 = rdf32(q + 4u);
    f8 = rdf32(p + 0x28u);
    f7 = f7 + f9;
    f5 = rdf32(q + 8u);
    f4 = rdf32(p + 0x2cu);
    f6 = f6 + f8;
    f5 = f5 + f4;
    wrf32(q + 8u, f5);
    wrf32(q + 4u, f6);
    wrf32(q, f7);

    return rdf32(frame);
}
