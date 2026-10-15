#include "tc_rt.h"

/* Calls with integer arguments in r4 (and r5). Other argument registers are not used by these callees. */
static u32 call_r4(u32 target, u32 r4v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    return tc_call(target, &a);
}

static u32 call_r4_r5(u32 target, u32 r4v, u32 r5v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    return tc_call(target, &a);
}

static f32 callf_r4(u32 target, u32 r4v)
{
    TcArgs a = {{0}};
    a.r[0] = r4v;
    return tc_callf(target, &a);
}

u32 fn_8c01ceaa(u32 param_1)
{
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r4;
    u32 r5;
    u32 r3;
    s32 sel1;
    s32 sel2;
    f32 fr0;
    f32 fr3;

    /* r12 and r0 (sign-extended words) from two calls to 0x8c01be88 */
    sel1 = (s16)(u16)call_r4(0x8c01be88, param_1);
    sel2 = (s16)(u16)call_r4(0x8c01be88, param_1);

    if (sel2 == 167) {
        r8 = call_r4(0x8c01ca2c, param_1);
        r5 = call_r4(0x8c01ca2c, param_1);
        if (sel1 == 196) {
            r10 = call_r4_r5(0x8c0268ca, r8, r5);
        } else {
            r9 = call_r4_r5(0x8c0268ca, r8, r5);
        }
    } else if (sel2 == 168) {
        r8 = call_r4(0x8c01ca2c, param_1);
        r5 = call_r4(0x8c01ca2c, param_1);
        if (sel1 == 196) {
            r10 = call_r4_r5(0x8c0268a8, r8, r5);
        } else {
            r9 = call_r4_r5(0x8c0268a8, r8, r5);
        }
    } else if (sel2 == 170) {
        r4 = call_r4(0x8c01ca2c, param_1);
        if (sel1 == 196) {
            r10 = call_r4(0x8c0268ec, r4);
        } else {
            r9 = call_r4(0x8c0268ec, r4);
        }
    }

    if (sel1 == 196) {
        r3 = call_r4(0x8c01ca2c, param_1);
        r3 = rd32(r10) + r3;
        wr32(r10, r3);
    } else {
        fr0 = callf_r4(0x8c01c0e8, param_1);
        fr3 = rdf32(r9);
        fr3 = fr3 + fr0;
        wrf32(r9, fr3);
    }

    return 0;
}
