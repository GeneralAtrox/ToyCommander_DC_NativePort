#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs args = {0};
    args.r[0] = r4;
    return tc_call(target, &args);
}

static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    return tc_call(target, &args);
}

u32 fn_8c01d156(u32 param_1)
{
    s32 iVar6;
    s32 iVar4;
    u32 r8;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 ret;
    u32 uVar2;

    iVar6 = (s16)call_r4(0x8c01be88u, param_1);
    iVar4 = (s16)call_r4(0x8c01be88u, param_1);

    if (iVar4 == 167) {
        r8 = call_r4(0x8c01ca2c, param_1);
        uVar2 = call_r4(0x8c01ca2c, param_1);
        ret = call_r4_r5(0x8c0268ca, r8, uVar2);
        if (iVar6 == 196) {
            r10 = ret;
        } else {
            r9 = ret;
        }
    } else if (iVar4 == 168) {
        r8 = call_r4(0x8c01ca2c, param_1);
        uVar2 = call_r4(0x8c01ca2c, param_1);
        ret = call_r4_r5(0x8c0268a8, r8, uVar2);
        if (iVar6 == 196) {
            r10 = ret;
        } else {
            r9 = ret;
        }
    } else if (iVar4 == 170) {
        ret = call_r4(0x8c01ca2c, param_1);
        ret = call_r4(0x8c0268ec, ret);
        if (iVar6 == 196) {
            r10 = ret;
        } else {
            r9 = ret;
        }
    }

    if (iVar6 == 196) {
        TcArgs args = {0};
        ret = call_r4(0x8c01ca2c, param_1);
        args.r[0] = param_1;
        args.rlo[0] = ret;
        args.rlo[1] = rd32(r10);
        ret = tc_call(0x8c067c64u, &args);
        wr32(r10, ret);
    } else {
        TcArgs args = {0};
        f32 fr0;
        f32 fr3;
        args.r[0] = param_1;
        fr0 = tc_callf(0x8c01c0e8u, &args);
        fr3 = rdf32(r9);
        fr3 = fr3 / fr0;
        wrf32(r9, fr3);
    }

    return 0;
}
