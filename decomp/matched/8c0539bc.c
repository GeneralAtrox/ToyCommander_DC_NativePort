#include "tc_rt.h"

s32 fn_8c0539bc(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args = { 0 };
    u32 r13;
    u32 r12;
    u32 target;
    s32 fpul;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* Spill of the arguments into the frame at r15 = 0x8cffe000 - 24. */
    wr32(0x8cffdfec, param_r4);
    wr32(0x8cffdfe8, param_r5);
    wr32(0x8cffdff0, param_r6);

    args.r[0] = param_r4;
    args.r[1] = param_r5;
    args.r[2] = param_r6;
    if (tc_call(0x8c053948, &args) == 0) {
        return 0;
    }

    wr32(0x8c0dfc5c, 0x8c0537f4);
    if (rd32(0x8c0a7788) == 2) {
        tc_call(0x8c075490, &args);
    }

    args.r[1] = rd32(0x8cffdfe8);
    args.r[2] = rd32(0x8cffdff0);
    target = rd32(0x8c0fc458);
    args.r[0] = rd32(0x8cffdfec);
    r13 = tc_call(target, &args);

    if (r13 != 0) {
        fr4 = 1.0f;
        fr7 = rdf32(0x8c0fc434);
        fr4 = -fr4;
        fr7 = fr7 + fr4;
        fr6 = rdf32(0x8c0fc430);
        fr6 = fr6 + fr4;
        fr4 = 0.0f;
        fr3 = fr7;
        fpul = sh4_ftrc(fr3);
        fr5 = fr4;
        args.r[3] = (u32)fpul;
        wrf32(0x8c110dfc, fr5);
        wrf32(0x8c110e00, fr5);
        wrf32(0x8c110e04, fr6);
        wrf32(0x8c110e08, fr7);
        fr3 = rdf32(0x8c110e04);
        fpul = sh4_ftrc(fr3);
        target = rd32(0x8c110df8);
        fr3 = rdf32(0x8c110e00);
        args.r[2] = (u32)fpul;
        fpul = sh4_ftrc(fr3);
        fr3 = rdf32(0x8c110dfc);
        args.r[1] = (u32)fpul;
        fpul = sh4_ftrc(fr3);
        args.r[0] = (u32)fpul;
        tc_call(target, &args);

        r12 = rd32(0x8c0fc44c);
        if (r12 != 0) {
            tc_call(r12, &args);
        }
        r12 = rd32(0x8c0fc454);
        if (r12 != 0) {
            tc_call(r12, &args);
        }
        target = rd32(0x8c0fc46c);
        tc_call(target, &args);
        tc_call(0x8c0520f4, &args);
    }

    tc_call(0x8c053818, &args);
    return (s32)r13;
}
