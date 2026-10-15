#include "tc_rt.h"

static u32 call_r1(u32 target, u32 a0)
{
    TcArgs args = { { a0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

static u32 call_r2(u32 target, u32 a0, u32 a1)
{
    TcArgs args = { { a0, a1, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

static f32 callf_r1(u32 target, u32 a0)
{
    TcArgs args = { { a0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_callf(target, &args);
}

u32 fn_8c01d070(u32 param_1)
{
    u32 r0;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 key;
    u32 v;
    f32 fr0;
    f32 fr3;

    /* mov.l r13..r8,@-r15 ; sts.l PR,@-r15 */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff8, sh4_r(12));
    wr32(0x8cffdff4, sh4_r(11));
    wr32(0x8cffdff0, sh4_r(10));
    wr32(0x8cffdfec, sh4_r(9));
    wr32(0x8cffdfe8, sh4_r(8));
    wr32(0x8cffdfe4, 0);

    r9 = sh4_r(9);
    r10 = sh4_r(10);

    r0 = call_r1(0x8c01be88, param_1);
    r12 = (u32)(s32)(s16)r0;
    r0 = call_r1(0x8c01be88, param_1);
    key = (u32)(s32)(s16)r0;

    if (key == 167) {
        r8 = call_r1(0x8c01ca2c, param_1);
        r5 = call_r1(0x8c01ca2c, param_1);
        r0 = call_r2(0x8c0268ca, r8, r5);
        if (r12 == 196) {
            r10 = r0;
        } else {
            r9 = r0;
        }
    } else if (key == 168) {
        r8 = call_r1(0x8c01ca2c, param_1);
        r5 = call_r1(0x8c01ca2c, param_1);
        r0 = call_r2(0x8c0268a8, r8, r5);
        if (r12 == 196) {
            r10 = r0;
        } else {
            r9 = r0;
        }
    } else if (key == 170) {
        r0 = call_r1(0x8c01ca2c, param_1);
        if (r12 == 196) {
            r10 = call_r1(0x8c0268ec, r0);
        } else {
            r9 = call_r1(0x8c0268ec, r0);
        }
    }

    if (r12 == 196) {
        r0 = call_r1(0x8c01ca2c, param_1);
        v = rd32(r10);
        wr32(r10, r0 * v);
    } else {
        fr0 = callf_r1(0x8c01c0e8, param_1);
        fr3 = rdf32(r9);
        fr3 = fr3 * fr0;
        wrf32(r9, fr3);
    }

    return 0;
}
