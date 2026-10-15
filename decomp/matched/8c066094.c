#include "tc_rt.h"

void fn_8c066094(u32 param_2, u32 param_3)
{
    TcArgs args = {{0}, {0.0f}, {0}, {0}};
    u32 r13 = param_2;
    u32 r12 = param_3;
    u32 r3;
    u32 r2;
    u32 r0;
    u32 fpul;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* mov.l r13,@-r15 ; mov.l r12,@-r15 (r15 = 0x8cffe000 at entry) */
    wr32(0x8cffdffc, r13);
    wr32(0x8cffdff8, r12);

    r3 = rd32(r13);
    wr32(r12, r3);
    fr3 = rdf32(r13 + 0x4);
    wrf32(r12 + 0x4, fr3);
    r3 = rd32(r13 + 0x8);
    wr32(r12 + 0x8, r3);
    r2 = rd32(r13 + 0xc);
    wr32(r12 + 0xc, r2);
    r3 = rd32(r13 + 0x10);
    wr32(r12 + 0x10, r3);
    r2 = rd32(r13 + 0x14);
    fr2 = rdf32(0x8c0661dc);
    fpul = r2;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x14, fr3);
    r3 = rd32(r13 + 0x18);
    wr32(r12 + 0x18, r3);
    r2 = rd32(r13 + 0x1c);
    wr32(r12 + 0x1c, r2);
    r3 = rd32(r13 + 0x20);
    wr32(r12 + 0x20, r3);
    r2 = rd32(r13 + 0x24);
    wr32(r12 + 0x24, r2);
    fr3 = rdf32(r13 + 0x28);
    wrf32(r12 + 0x28, fr3);
    r3 = rd32(r13 + 0x2c);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x2c, fr3);
    fr3 = rdf32(r13 + 0x30);
    wrf32(r12 + 0x30, fr3);
    r3 = rd32(r13 + 0x34);
    fpul = r3;
    r3 = 0x8c055094u;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x34, fr3);
    fr3 = rdf32(r13 + 0x38);
    wrf32(r12 + 0x38, fr3);
    fr3 = rdf32(r13 + 0x3c);
    wrf32(r12 + 0x3c, fr3);

    /* jsr @r3 : r4 = [A+0x40] (delay slot), r5 = B+0x40 */
    args.r[0] = rd32(r13 + 0x40);
    args.r[1] = r12 + 0x40;
    (void)tc_call(r3, &args);

    r3 = 0x8c055094u;
    r2 = rd32(r13 + 0x44);
    fr2 = rdf32(0x8c0661dc);
    fpul = r2;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x4c, fr3);

    /* jsr @r3 : r4 = [A+0x48] (delay slot), r5 = B+0x50 */
    args.r[0] = rd32(r13 + 0x48);
    args.r[1] = r12 + 0x50;
    (void)tc_call(r3, &args);

    r2 = rd32(r13 + 0x4c);
    fr2 = rdf32(0x8c0661dc);
    fpul = r2;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x5c, fr3);
    fr4 = rdf32(0x8c0661e4);
    r3 = rd32(r13 + 0x50);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr4;
    wrf32(r12 + 0x60, fr3);
    r3 = rd32(r13 + 0x54);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr4;
    wrf32(r12 + 0x64, fr3);

    r3 = rd32(r13 + 0x58);
    if (r3 != 0) {
        r3 = rd32(r13 + 0x58);
        fr1 = rdf32(0x8c0661e8);
        fpul = r3;
        fr3 = (f32)(s32)fpul;
        fr1 = fr1 / fr3;
        wrf32(r12 + 0x68, fr1);
    } else {
        fr3 = 0.0f;
        wrf32(r12 + 0x68, fr3);
    }

    r3 = rd32(r13 + 0x5c);
    fr2 = rdf32(0x8c0661dc);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r12 + 0x6c, fr3);

    r0 = rd32(r13);
    if ((r0 & 0x2u) != 0) {
        /* LAB_8c066198: tail jmp @r2 to 0x8c04efa8 with r4 = B+0x70, r5 = A+0x60, r6 = 4 */
        args.r[0] = r12 + 0x70;
        args.r[1] = r13 + 0x60;
        args.r[2] = 0x4u;
        (void)tc_call(0x8c04efa8u, &args);
        return;
    }

    /* LAB_8c0661ac */
    r0 = (r0 & 0x1u) | 0x20000000u;
    if (r0 == 0) {
        /* LAB_8c0661ca: unreachable, since bit 29 is always set above */
        return;
    }

    /* LAB_8c0661b6: tail jmp @r1 to 0x8c04efa8 with r4 = B+0x70, r5 = A+0x60, r6 = 0x1c */
    args.r[0] = r12 + 0x70;
    args.r[1] = r13 + 0x60;
    args.r[2] = 0x1cu;
    (void)tc_call(0x8c04efa8u, &args);
    return;
}
