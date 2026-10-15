#include "tc_rt.h"

/* Callee stack words s[0..7] = @(0,r15)..@(28,r15) at the call. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c03aa4c(s32 param_2)
{
    /* r15 at entry is 0x8cffe000; 7 pushes (28 bytes) and add #-8,r15 leave r15 at 0x8cffe000 - 0x24. */
    u32 sp = 0x8cffe000 - 0x24;
    u32 r13 = (u32)param_2;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r8;
    u32 r4;
    u32 r3;
    u32 r0;
    u32 ty;
    u32 v;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    TcArgs a = { { 0 }, { 0 }, { 0 } };

    r9 = rd32(r13 + 0x84);
    r11 = rd32(r9 + 0x10c);
    r10 = rd32(r11 + 0x20c);
    if (r10 == 0) {
        return;
    }
    if ((rd32(r10 + 0x48) & 0x40) == 0) {
        return;
    }

    r12 = r11 + 0x244;
    r4 = rd32(r12 + 0x18);
    r8 = rd32(r10 + 0x64);
    if (r4 != 0 && (rd32(r4) & 0x20000) != 0) {
        a.r[0] = r4;
        a.r[1] = rd32(r12 + 0x10);
        fill_stack_args(&a, sp);
        fr0 = tc_callf(0x8c039698, &a);

        a.r[0] = r9;
        a.r[1] = rd32(r8);
        a.r[2] = 0;
        a.r[3] = r13 + 0x120;
        a.fr[0] = fr0;
        fill_stack_args(&a, sp);
        r0 = tc_call(0x8c046dbc, &a);

        if (r0 != 0) {
            wr32(r13 + 0x12c, 0xff00ff00);
        } else {
            wr32(r13 + 0x12c, 0xffffff57);
        }
    }

    ty = rd32(r11 + 0x240);
    r12 = r11 + 0x244 + ty * 0x1c;
    r4 = rd32(r12 + 0x18);
    if (r4 == 0) {
        return;
    }

    if (ty == 1) {
        fr3 = rdf32(0x8c0a0ee4);
        wrf32(sp, fr3);
        r0 = rd32(r12 + 0x10);
        if ((s32)r0 >= 1) {
            a.r[0] = r4;
            a.r[1] = rd32(r12 + 0x10);
            fill_stack_args(&a, sp);
            fr0 = tc_callf(0x8c039698, &a);

            fr5 = fr0;
            wrf32(sp, fr0);
            r3 = rd32(r12 + 0x10) << 2;
            fr4 = rdf32(0x8c0a72c4 + r3);

            a.r[0] = r13;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            fill_stack_args(&a, sp);
            r4 = tc_call(0x8c040278, &a);

            r3 = rd32(r13 + 0x14c);
            if (r4 != r3) {
                wr32(r13 + 0x14c, r4);
                r3 = rd32(0x8c0a76c4);
                wr32(r13 + 0x150, r3);
            }
        } else {
            wr32(r13 + 0x14c, 0);
        }

        r4 = rd32(r12 + 0x18);
        if ((rd32(r4) & 0x20000) != 0) {
            fr2 = rdf32(sp);
            fr3 = rdf32(0x8c0a0ee4);
            if (fr2 == fr3) {
                a.r[0] = r4;
                a.r[1] = rd32(r12 + 0x10);
                fill_stack_args(&a, sp);
                fr0 = tc_callf(0x8c039698, &a);
                wrf32(sp, fr0);
            }

            a.r[0] = r9;
            a.r[1] = rd32(r8 + 4);
            a.r[2] = r13 + 0x130;
            a.r[3] = r13 + 0x13c;
            a.fr[0] = rdf32(sp);
            fill_stack_args(&a, sp);
            tc_call(0x8c046dbc, &a);

            wr32(r13 + 0x148, 0xffffffff);
        }
    } else if (ty == 2) {
        r4 = rd32(r12 + 0x18);
        if ((rd32(r4) & 0x20000) != 0 && (rd32(r10 + 0x48) & 0x8000) != 0) {
            v = rd32(r10 + 0x88);
            wr32(sp + 4, v);

            a.r[0] = r13 + 0x13c;
            a.r[1] = r9;
            a.r[2] = rd32(v);
            a.r[3] = r12;
            fill_stack_args(&a, sp);
            tc_call(0x8c0166dc, &a);

            wr32(r13 + 0x148, 0xffffffff);
        }
    }
}
