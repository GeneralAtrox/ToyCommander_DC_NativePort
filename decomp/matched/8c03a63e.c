#include "tc_rt.h"

static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Fills the stack words @(0..28,r15) of a call, with r15 = r15_at_call. */
static void set_stack_args(TcArgs *a, u32 r15_at_call)
{
    u32 k;
    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(r15_at_call + 4 * k);
    }
}

void fn_8c03a63e(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry. The original pushes r8-r13 and PR (0x1c bytes), then
     * adds #-0x2c, so the frame base sp is 0x8cffe000 - 0x48.
     * Frame: sp+0 piVar7, sp+4 puVar8, sp+8 uVar9, sp+0xc bVar1, sp+0x10 index*4,
     * sp+0x14 auStack_34, sp+0x20 local_28. */
    u32 sp = 0x8cffdfb8u;
    u32 r11 = (u32)param_1;
    u32 r12 = rd32(r11 + 0x10c);
    u32 r13 = rd32(r12 + 0x20c);
    u32 r0;
    u32 r3;
    u32 r4;
    u32 r9;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    if (r13 == 0 || rd32(r13 + 0x40) == 0) {
        return;
    }

    r4 = rd32(r12 + 0x210);
    r3 = rd32(r13 + 0x44);
    wr32(sp + 4, r3);
    wr32(sp + 0, rd32(r4 + 0x14));
    r3 = rd32(r11 + 0x108);
    wr32(sp + 8, r3);
    wr32(sp + 0xc, 0);

    r0 = rd32(rd32(r11 + 0x100));
    if (r0 == 12) {
        fr3 = rdf32(0x8c03a6f0u);
        fr2 = rdf32(r12 + 0x17c);
        if (fr3 > fr2) {
            TcArgs a = {0};

            r9 = rd32(r11 + 0x108);
            fr5 = rdf32(r9 + 0x1c);
            fr6 = rdf32(r9 + 0x10);
            fr4 = rdf32(r9 + 4);
            wrf32(sp + 0x28, fr5);
            wrf32(sp + 0x24, fr6);
            wrf32(sp + 0x20, fr4);
            a.r[0] = r9 + 0xa8;
            a.r[1] = sp + 0x20;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            set_stack_args(&a, sp);
            fr0 = tc_callf(0x8c0612cc, &a);
            fr0 = abs_f32(fr0);
            fr3 = rdf32(0x8c03a6f0u);
            if (fr3 > fr0) {
                wr32(sp + 0xc, 1);
            }
        }
    } else {
        fr3 = rdf32(0x8c03a808u);
        fr2 = rdf32(r12 + 0x17c);
        if (fr3 > fr2) {
            wr32(sp + 0xc, 1);
        }
    }

    if (rd32(0x8c0a5ac4u) != 0) {
        r4 = rd32(r12 + 0x124);
        if ((s32)r4 < 0 || (s32)r4 > 3) {
            r4 = 1;
        } else {
            r4 = r4 + 1;
        }
    } else if ((rd32(r11 + 0x64) & 1) != 0) {
        r4 = 0;
    } else {
        TcArgs a = {0};

        r4 = rd32(r12 + 0x128);
        if ((s32)r4 <= 0 || (s32)r4 > 12) {
            return;
        }
        a.r[0] = r4 - 1;
        a.rlo[0] = 3;
        a.rlo[1] = r4 - 1;
        a.rlo[2] = 0x8c067c64u;
        a.rlo[3] = 0;
        set_stack_args(&a, sp);
        r4 = tc_call(0x8c067c64u, &a) + 1;
    }

    r4 = r4 << 2;
    wr32(sp + 0x10, r4);

    for (r13 = rd32(r13 + 0x40); (s32)r13 > 0; r13 = r13 - 1) {
        TcArgs a1 = {0};
        TcArgs a2 = {0};
        TcArgs a3 = {0};
        TcArgs a4 = {0};
        TcArgs a5 = {0};
        u32 piv;
        s32 iv;

        iv = (s32)rd32(rd32(sp + 4) + 8 + rd32(sp + 0x10));
        if (iv > 0) {
            if (rd32(sp + 0xc) != 0) {
                wr32(rd32(sp + 0), 0);
            } else {
                a1.r[0] = sp + 0x20;
                a1.r[1] = rd32(sp + 8);
                a1.r[2] = rd32(rd32(sp + 4));
                set_stack_args(&a1, sp);
                tc_call(0x8c011498u, &a1);

                a2.r[0] = sp + 0x14;
                a2.r[1] = rd32(sp + 8);
                a2.r[2] = rd32(rd32(sp + 4) + 4);
                set_stack_args(&a2, sp);
                tc_call(0x8c011498u, &a2);

                piv = rd32(sp + 0);
                if (rd32(piv) == 0) {
                    wr32(sp - 4, piv);
                    wr32(sp - 8, 0);
                    wr32(sp - 12, 0);
                    wr32(sp - 16, sp + 0x14);
                    wr32(sp - 20, sp + 0x20);
                    wr32(sp - 24, rd32(sp + 8));
                    wr32(sp - 28, 0);

                    a3.r[0] = (u32)iv;
                    set_stack_args(&a3, sp - 28);
                    r0 = tc_call(0x8c040f5a, &a3);

                    a4.r[0] = r0;
                    a4.r[1] = 0;
                    a4.r[2] = rd32(sp + 8);
                    a4.r[3] = sp + 0x20;
                    set_stack_args(&a4, sp - 16);
                    r0 = tc_call(0x8c065df6, &a4);
                    wr32(piv, r0);
                } else {
                    a5.r[0] = rd32(piv);
                    a5.r[1] = sp + 0x20;
                    a5.r[2] = sp + 0x14;
                    set_stack_args(&a5, sp);
                    tc_call(0x8c064be2u, &a5);
                }
            }
        }

        wr32(sp + 4, rd32(sp + 4) + 0x1c);
        wr32(sp + 0, rd32(sp + 0) + 4);
    }
}
