#include "tc_rt.h"

void fn_8c01aae0(s32 param_1, s32 param_2)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r15 = 0x8cffdfd4u;
    u32 r0;
    u32 r1;
    u32 r9;
    u32 r10 = 0u;
    u32 r11;
    u32 r12;
    u32 r13;
    s32 w;
    s32 fpul;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    int t;

    wr32(r15, r5);
    r13 = rd32(r4 + 268u);
    r12 = rd32(r4 + 264u);
    args.r[0] = r4;
    r0 = tc_call(0x8c0104feu, &args);
    r11 = r0 + 0x18u;

    if (r5 != 0u) {
        args.r[0] = r13 + 704u;
        r0 = tc_call(0x8c014aecu, &args);
        wr16(r11 + 16u, (u16)r0);
        args.r[0] = r13 + 724u;
        r0 = tc_call(0x8c014aecu, &args);
        wr16(r11 + 12u, (u16)r0);
        return;
    }

    r1 = rd32(r12 + 168u);
    r0 = rd32(r12 + 172u);
    wr32(r15 + 4u, r1);
    wr32(r15 + 8u, r0);
    r1 = rd32(r12 + 176u);
    wr32(r15 + 12u, r1);
    wrf32(r15 + 8u, 0.0f);
    args.r[0] = r15 + 4u;
    fr0 = tc_callf(0x8c0612e4u, &args);

    fr0 = (fr0 < 0.0f) ? -fr0 : fr0;
    fr3 = rdf32(0x8c01ac04u);
    t = (fr0 > fr3);
    fr3 = 0.0f;
    if (t) {
        fr2 = rdf32(0x8c01ac08u);
        fr1 = rdf32(r13 + 348u);
        fr1 = fr1 * fr2;
        fpul = sh4_ftrc(fr1);
        r10 = (u32)fpul;
    } else {
        r10 = 0u;
    }

    fr2 = rdf32(r12 + 312u);
    t = (fr3 > fr2);
    if (t) {
        fr2 = rdf32(0x8c01ac08u);
        fr1 = rdf32(r12 + 312u);
        fr1 = fr1 * fr2;
        r0 = 296u;
    } else {
        fr2 = rdf32(0x8c01ac0cu);
        fr1 = rdf32(r12 + 312u);
        fr1 = fr1 * fr2;
        r0 = 300u;
    }
    fr0 = rdf32(r12 + r0);
    fr1 = fr1 / fr0;
    fpul = sh4_ftrc(fr1);
    r9 = (u32)fpul;

    args.r[0] = r13 + 704u;
    r0 = tc_call(0x8c014aecu, &args);
    wr16(r11 + 16u, (u16)r0);

    w = (s32)(s16)rd16(r13 + 716u);
    args.r[0] = (u32)(s32)(s16)(u16)(r10 - (u32)w);
    r0 = tc_call(0x8c067f80u, &args);
    args.r[0] = r13 + 704u;
    args.r[1] = r0 + 8192u;
    args.r[2] = r10;
    tc_call(0x8c014a74u, &args);

    args.r[0] = r13 + 724u;
    r0 = tc_call(0x8c014aecu, &args);
    wr16(r11 + 12u, (u16)r0);

    w = (s32)(s16)rd16(r13 + 736u);
    args.r[0] = (u32)(s32)(s16)(u16)(r9 - (u32)w);
    r0 = tc_call(0x8c067f80u, &args);
    args.r[0] = r13 + 724u;
    args.r[1] = r0 + 16384u;
    args.r[2] = r9;
    tc_call(0x8c014a74u, &args);
}
