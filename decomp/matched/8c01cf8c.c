#include "tc_rt.h"

/* One integer argument in r4; returns the callee's r0. */
static u32 call_r1(u32 target, u32 a0)
{
    TcArgs args = {0};
    args.r[0] = a0;
    return tc_call(target, &args);
}

/* Two integer arguments in r4 and r5; returns the callee's r0. */
static u32 call_r2(u32 target, u32 a0, u32 a1)
{
    TcArgs args = {0};
    args.r[0] = a0;
    args.r[1] = a1;
    return tc_call(target, &args);
}

/* One integer argument in r4; returns the callee's fr0. */
static f32 call_f1(u32 target, u32 a0)
{
    TcArgs args = {0};
    args.r[0] = a0;
    return tc_callf(target, &args);
}

u32 fn_8c01cf8c(u32 param_1)
{
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r0;
    s32 r11 = 196;
    s32 r12;
    s32 r0s;
    f32 fr0;
    f32 fr3;

    r12 = (s16)call_r1(0x8c01be88, param_1);
    r0s = (s16)call_r1(0x8c01be88, param_1);

    if (r0s == 167) {
        r8 = call_r1(0x8c01ca2c, param_1);
        r0 = call_r1(0x8c01ca2c, param_1);
        if (r12 == r11) {
            r10 = call_r2(0x8c0268ca, r8, r0);
        } else {
            r9 = call_r2(0x8c0268ca, r8, r0);
        }
    } else if (r0s == 168) {
        r8 = call_r1(0x8c01ca2c, param_1);
        r0 = call_r1(0x8c01ca2c, param_1);
        if (r12 == r11) {
            r10 = call_r2(0x8c0268a8, r8, r0);
        } else {
            r9 = call_r2(0x8c0268a8, r8, r0);
        }
    } else if (r0s == 170) {
        r0 = call_r1(0x8c01ca2c, param_1);
        if (r12 == r11) {
            r10 = call_r1(0x8c0268ec, r0);
        } else {
            r9 = call_r1(0x8c0268ec, r0);
        }
    }

    if (r12 == r11) {
        r0 = call_r1(0x8c01ca2c, param_1);
        wr32(r10, rd32(r10) - r0);
    } else {
        fr0 = call_f1(0x8c01c0e8, param_1);
        fr3 = rdf32(r9);
        fr3 = fr3 - fr0;
        wrf32(r9, fr3);
    }

    return 0;
}
