#include "tc_rt.h"

s32 fn_8c03b4bc(s32 param_r4)
{
    /* sp is the frame base (r15 after the prologue: entry r15 minus 0x30).
       The frame holds the accumulator at sp+0, the loop base at sp+4 and a
       vec3 at sp+8..sp+16. */
    u32 sp = 0x8cffdfd0u;
    u32 r12 = (u32)param_r4;
    u32 r9;
    u32 p;
    u32 r11;
    u32 r10;

    r9 = rd32(r12 + 0x108);
    p = rd32(rd32(r12 + 0x10c) + 0x20c);
    if (p == 0 || (rd32(p + 0x48) & 0x20) == 0) {
        return 0;
    }

    r11 = rd32(p + 0x60);
    wr32(sp + 4, r9);
    wr32(sp + 0, 0);

    for (r10 = 0; r10 < 5; r10++) {
        u32 r4 = rd32(r11 + r10 * 4);
        u32 iv4;
        u32 base;
        u32 ret;
        u32 acc;
        f32 fr4;
        f32 fr5;
        f32 fr6;
        f32 fr7;
        f32 fr8;
        f32 fr9;
        TcArgs args;

        if (r4 == 0xffffffffu) {
            continue;
        }
        if (r4 < rd32(rd32(r9 + 0x34) + 0x40)) {
            iv4 = r4 * 0x30u + rd32(r9 + 0x44);
        } else {
            iv4 = 0;
        }
        if (iv4 == 0) {
            continue;
        }

        base = rd32(sp + 4);
        fr6 = rdf32(iv4 + 0x24);
        fr9 = rdf32(base + 0x24);
        fr7 = rdf32(iv4 + 0x28);
        fr8 = rdf32(base + 0x28);
        fr4 = rdf32(iv4 + 0x2c);
        fr5 = rdf32(base + 0x2c);

        fr9 = fr9 + fr6;
        fr8 = fr8 + fr7;
        fr5 = fr5 + fr4;

        wrf32(sp + 16, fr5);
        wrf32(sp + 12, fr8);
        wrf32(sp + 8, fr9);

        args.r[0] = r12;
        args.r[1] = sp + 8;
        args.r[2] = iv4 + 0x2c;
        args.r[3] = sp + 8;
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        args.fr[4] = fr8;
        args.fr[5] = fr9;
        args.fr[6] = 0.0f; /* fr10: not written by the original; value not visible here */
        args.fr[7] = 0.0f; /* fr11: same */

        ret = tc_call(0x8c0470e8u, &args);

        acc = rd32(sp + 0);
        acc = acc + (ret << r10);
        wr32(sp + 0, acc);
    }

    return (s32)rd32(sp + 0);
}
