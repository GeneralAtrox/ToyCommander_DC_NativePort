#include "tc_rt.h"

/* jsr @r3 to 0x8c068140: r4, r5 and fr4 are set by the caller, the other argument registers
 * keep whatever the original holds (none of them is written by this function). The stack
 * arguments are the words at sp+0..sp+28 at the call. */
static f32 call_8c068140(u32 sp, u32 r4, u32 r5, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return tc_callf(0x8c068140, &a);
}

u32 fn_8c062980(u32 param_2, s32 param_3)
{
    /* r15 at entry is 0x8cffe000; 7 pushes (28 bytes) and add #-0x38 give 0x8cffdfac */
    u32 sp = 0x8cffe000u - 0x54u;
    u32 r4, r5, r8, r9, r10, r11, r12, r13;
    f32 fr0, fr3, fr4;

    /* prologue: mov.l r13..r8,@-r15 then sts.l PR,@-r15 */
    wr32(sp + 0x50, sh4_r(13));
    wr32(sp + 0x4c, sh4_r(12));
    wr32(sp + 0x48, sh4_r(11));
    wr32(sp + 0x44, sh4_r(10));
    wr32(sp + 0x40, sh4_r(9));
    wr32(sp + 0x3c, sh4_r(8));
    wr32(sp + 0x38, 0);

    r9 = param_2;
    r8 = param_2;
    wr32(sp + 0x00, param_2);
    r12 = param_2;
    r4 = (u32)param_3;
    r11 = (u32)param_3;
    r5 = (u32)param_3 + 0x18;
    r10 = r12;
    r8 += 0x18;
    wr32(sp + 0x04, r5);
    fr4 = rdf32(r4);
    r4 += 4;
    r9 += 0x0c;
    r10 += 0x08;
    fr3 = rdf32(r4);
    r4 += 4;
    r11 += 0x0c;
    wrf32(sp + 0x08, fr3);
    fr3 = rdf32(r4);
    wrf32(sp + 0x0c, fr3);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x10, fr0);
    fr4 = rdf32(sp + 0x08);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x14, fr0);
    fr4 = rdf32(sp + 0x0c);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    fr4 = fr0;
    wrf32(r10, fr4);
    r4 = r11;
    fr3 = rdf32(sp + 0x14);
    r13 = r9;
    r10 -= 4;
    wrf32(r10, fr3);
    r13 += 0x08;
    fr3 = rdf32(sp + 0x10);
    wrf32(r12, fr3);
    fr4 = rdf32(r4);
    r4 += 4;
    fr3 = rdf32(r4);
    r4 += 4;
    wrf32(sp + 0x1c, fr3);
    fr3 = rdf32(r4);
    wrf32(sp + 0x20, fr3);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x18, fr0);
    fr4 = rdf32(sp + 0x1c);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x24, fr0);
    fr4 = rdf32(sp + 0x20);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    fr4 = fr0;
    wrf32(r13, fr4);
    fr3 = rdf32(sp + 0x24);
    r13 -= 4;
    wrf32(r13, fr3);
    r13 = r8;
    fr3 = rdf32(sp + 0x18);
    r13 += 0x08;
    wrf32(r9, fr3);
    r4 = rd32(sp + 0x04);
    fr4 = rdf32(r4);
    r4 += 4;
    fr3 = rdf32(r4);
    r4 += 4;
    wrf32(sp + 0x28, fr3);
    fr3 = rdf32(r4);
    wrf32(sp + 0x2c, fr3);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x30, fr0);
    fr4 = rdf32(sp + 0x28);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    wrf32(sp + 0x34, fr0);
    fr4 = rdf32(sp + 0x2c);
    fr0 = call_8c068140(sp, r4, r5, fr4);

    fr4 = fr0;
    wrf32(r13, fr4);
    fr3 = rdf32(sp + 0x34);
    r13 -= 4;
    wrf32(r13, fr3);
    fr3 = rdf32(sp + 0x30);
    wrf32(r8, fr3);

    /* epilogue: mov.l @r15,r0 is the return value; the pops are not observable */
    return rd32(sp);
}
