#include "tc_rt.h"

void fn_8c06f580(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args = {0};
    u32 r13 = param_2;
    /* r15 after "add r0,r15" with r0 = -1508: 0x8cffe000 - 8 - 1508 */
    u32 sp = 0x8cffda14u;
    u32 a;
    u32 b;
    u32 r3;
    u32 r3b;
    u32 t;
    u32 ret;
    u32 r2;
    u32 r1;
    s32 fpul;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    b = rd32(param_4);
    a = rd32(param_3);
    wr32(sp, b);
    if (a >= b) {
        r3 = rd32(sp);
    } else {
        r3 = a;
    }
    wr32(r13 + 0x38, r3);
    wr32(r13 + 0x3c, r3);
    t = rd32(r13 + 0x40);
    r3b = rd32(r13 + 0x44);
    fr3 = 0.0f;
    wr32(r13 + 0x40, r3b);
    wr32(r13 + 0x44, t);
    wrf32(r13 + 0x34, fr3);
    wr32(r13 + 0x4c, param_5);
    wr32(r13 + 0x5c, param_3);
    wr32(r13 + 2352, param_4);
    wr32(r13 + 0x50, 0);
    wr32(r13 + 0, 0);

    args.r[0] = rd32(r13 + 0x5c);
    args.r[1] = 0;
    args.r[2] = sp + 756;
    args.r[3] = param_5;
    ret = tc_call(0x8c0500ea, &args);
    wr32(r13 + 0x54, ret);

    args.r[0] = rd32(r13 + 2352);
    args.r[1] = 0;
    args.r[2] = sp + 4;
    args.r[3] = param_5;
    (void)tc_call(0x8c0500ea, &args);

    fr5 = rdf32(r13 + 0x934);
    r3 = rd32(sp + 756);
    fpul = (s32)r3;
    fr3 = (f32)fpul;
    if ((s32)r3 < 0) {
        fr3 = fr3 + 4294967296.0f;
    }

    fr2 = fr5;
    r3 = rd32(sp + 4);
    fr0 = 1.0f;
    fr2 = -fr2;
    fr2 = fr2 + fr0;
    fpul = (s32)r3;
    fr1 = (f32)fpul;
    if ((s32)r3 < 0) {
        fr0 = 4294967296.0f;
        fr1 = fr1 + fr0;
    }
    fr2 = fr2 * fr1;
    fr0 = fr3;
    fr3 = rdf32(0x8c06f68cu);
    fr2 = fr0 * fr5 + fr2;
    fr4 = fr2;
    if (fr2 > fr3) {
        fr3 = fr4 + rdf32(0x8c06f690u);
    } else {
        fr3 = fr4;
    }

    fpul = sh4_ftrc(fr3);
    r2 = (u32)fpul;
    wr32(r13 + 0x58, r2);

    args.r[0] = rd32(rd32(r13 + 0x5c));
    args.r[1] = rd32(r13 + 0x48) + 8u;
    args.r[2] = sp + 764;
    args.r[3] = sp + 12;
    args.fr[0] = rdf32(r13 + 0x934);
    (void)tc_call(0x8c0510ce, &args);

    r3 = rd32(sp + 8);
    r2 = rd32(sp + 760);
    r1 = rd32(r13 + 0);
    r2 = r2 | r3;
    r1 = r1 | r2;
    wr32(r13 + 0, r1);
}
