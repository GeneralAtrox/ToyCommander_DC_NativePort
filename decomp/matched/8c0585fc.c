#include "tc_rt.h"

u32 fn_8c0585fc(s32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    u32 i = 0;
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = param_4;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r12 = param_3;
    u32 r13 = (u32)param_2;
    u32 sp = 0x8cffe000u;
    u32 same = 0;
    u32 ret = 0;

    /* prologue: mov.l r13..r8,@-r15; sts.l PR,@-r15; add #-8,r15.
     * PR is not visible to this code, so 0 is stored in its slot. */
    sp -= 4;
    wr32(sp, sh4_r(13));
    sp -= 4;
    wr32(sp, sh4_r(12));
    sp -= 4;
    wr32(sp, sh4_r(11));
    sp -= 4;
    wr32(sp, sh4_r(10));
    sp -= 4;
    wr32(sp, sh4_r(9));
    sp -= 4;
    wr32(sp, sh4_r(8));
    sp -= 4;
    wr32(sp, 0);
    sp -= 8;
    wr32(sp + 4, r6);

    r9 = 0;
    r10 = 1;

    r0 = rd32(r12 + 8);
    if (r0 == 0) {
        r11 = r10;
        wr32(r13 + 0x34, r9);
    } else if (r0 == 1) {
        r11 = r9;
        wr32(r13 + 0x34, r10);
    } else {
        r3 = 4;
        wr32(r13 + 0x34, r3);
        r11 = 2;
    }

    r1 = rd32(r12 + 0x1c);
    r5 = rd32(r12);
    if (r1 == 0) {
        r2 = 0x900;
        r11 |= r2;
    } else {
        r11 = rd32(r12 + 0x1c);
    }

    /* r4 = smallest power of two >= r5 (shll loop) */
    r4 = 1;
    if (r4 < r5) {
        do {
            r4 <<= 1;
        } while (r4 < r5);
    }
    r8 = r4;
    r5 = rd32(r12 + 4);
    r4 = 1;
    if (r4 < r5) {
        do {
            r4 <<= 1;
        } while (r4 < r5);
    }
    wr32(sp, r4);

    r2 = rd32(r12);
    same = 0;
    if (r2 == r8) {
        r3 = rd32(r12 + 4);
        r1 = rd32(sp);
        same = (r3 == r1);
    }
    if (!same) {
        r3 = 0xb00;
        r11 |= r3;
        r4 = rd32(r12);
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        tc_call(0x8c06cb9c, &args);
    }

    r5 = rd32(r12);
    r7 = r11;
    r4 = r13 + 8;
    r6 = rd32(r12 + 4);
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    r0 = tc_call(0x8c06cf44, &args);

    if (r0 == 0) {
        r3 = rd32(r12);
        fr2 = 0.0f;
        fr3 = (f32)(s32)r3;
        fr4 = fr3;
        if (fr2 > fr3) {
            fr3 = fr4;
            fr1 = 4294967296.0f;
            fr3 = fr3 + fr1;
        } else {
            fr3 = fr4;
        }
        wrf32(r13 + 0x28, fr3);

        r3 = rd32(r12 + 4);
        fr2 = 0.0f;
        fr3 = (f32)(s32)r3;
        fr4 = fr3;
        if (fr2 > fr3) {
            fr3 = fr4;
            fr1 = 4294967296.0f;
            fr3 = fr3 + fr1;
        } else {
            fr3 = fr4;
        }
        r6 = 6;
        wrf32(r13 + 0x2c, fr3);
        r7 = 3;

        /* size code of r8 (the 1024 -> 7 ... else 0 table) */
        r0 = r8;
        if (r0 == 0x400) {
            r4 = 7;
        } else if (r0 == 0x200) {
            r4 = 6;
        } else if (r0 == 0x100) {
            r4 = 5;
        } else if (r0 == 0x80) {
            r4 = 4;
        } else if (r0 == 0x40) {
            r4 = 3;
        } else if (r0 == 0x20) {
            r4 = 2;
        } else if (r0 == 0x10) {
            r4 = 1;
        } else {
            r4 = 0;
        }
        r5 = 5;
        r0 = r4;
        r1 = 0x1a03;
        r2 = r13;
        r3 = 0x8c067c2c;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        args.rlo[0] = r0;
        args.rlo[1] = r1;
        args.rlo[2] = r2;
        args.rlo[3] = r3;
        tc_call(0x8c067c2c, &args);

        /* size code of the word at sp (the second table lookup) */
        r0 = rd32(sp);
        if (r0 == 0x400) {
            r4 = 7;
        } else if (r0 == 0x200) {
            r4 = 6;
        } else if (r0 == 0x100) {
            r4 = 5;
        } else if (r0 == 0x80) {
            r4 = 4;
        } else if (r0 == 0x40) {
            r4 = 3;
        } else if (r0 == 0x20) {
            r4 = 2;
        } else if (r0 == 0x10) {
            r4 = 1;
        } else {
            r4 = 0;
        }
        r1 = 0x1d03;
        r2 = r13;
        r3 = 0x8c067c2c;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        args.rlo[0] = r4;
        args.rlo[1] = r1;
        args.rlo[2] = r2;
        args.rlo[3] = r3;
        tc_call(0x8c067c2c, &args);

        r2 = rd32(r13 + 0x20) & 0xc6000000u;
        wr32(r13 + 4, r2);
        r0 = rd32(r13 + 0x10) & 0x38000000u;
        r0 = r0 >> 27;
        r1 = 0x203;
        r2 = r13 + 4;
        r3 = 0x8c067c2c;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        args.rlo[0] = r0;
        args.rlo[1] = r1;
        args.rlo[2] = r2;
        args.rlo[3] = r3;
        tc_call(0x8c067c2c, &args);

        r0 = rd32(r13 + 0x24);
        r0 = r0 >> 3;
        r1 = 0xb15;
        r2 = r13 + 4;
        r3 = 0x8c067c2c;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        args.rlo[0] = r0;
        args.rlo[1] = r1;
        args.rlo[2] = r2;
        args.rlo[3] = r3;
        tc_call(0x8c067c2c, &args);

        r5 = r13;
        r2 = rd32(sp + 4);
        r0 = 1;
        wr32(r13 + 0x38, r2);
        r4 = rd32(r5 + 0x1c);
        wr32(r13 + 0x30, r4);
        r4 = 0x8c0fc448u;
        r3 = rd32(r13 + 0x30);
        r2 = rd32(r4);
        r2 = r2 + r3;
        wr32(r4, r2);
        ret = 1;
    } else {
        wr32(0x8c0dfb50u, 8);
        sp -= 4;
        wr32(sp, 0x8c0a0950u);
        sp -= 4;
        wr32(sp, 0x8c0a0930u);
        r4 = 0x8c0dfb54u;
        args.r[0] = r4;
        args.r[1] = r5;
        args.r[2] = r6;
        args.r[3] = r7;
        args.fr[0] = fr4;
        for (i = 0; i < 8; i++) {
            args.s[i] = rd32(sp + 4 * i);
        }
        tc_call(0x8c06829c, &args);
        sp += 8;
        ret = 0;
    }

    return ret;
}
