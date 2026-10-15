#include "tc_rt.h"

/* Clears the argument block and fills s[0..7] from the words at @(0..28,r15). */
static void begin_args(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        a->r[i] = 0u;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c02aa20(s32 param_r4, f32 param_fr4)
{
    TcArgs a;
    u32 sp;
    u32 t;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    s32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    sp = 0x8cffe000u;
    sp -= 36u;
    wrf32(sp + 4u, param_fr4);
    wr32(sp, (u32)param_r4);

    begin_args(&a, sp);
    a.r[0] = 0x5555u;
    tc_call(0x8c028e94u, &a);

    r12 = 0x8c0cabc0u;
    fr3 = rdf32(sp + 4u);
    fr2 = rdf32(0x8c02aafcu);
    fr2 = fr2 / fr3;
    fpul = sh4_ftrc(fr2);
    r3 = (u32)fpul;
    sp -= 4u;
    wr32(sp, r3);

    begin_args(&a, sp);
    a.r[0] = rd32(r12);
    a.r[1] = rd32(r12 + 4u);
    a.r[2] = 100u;
    a.r[3] = 90u;
    tc_call(0x8c0299a4u, &a);
    r13 = rd32(r12 + 12u);
    sp += 4u;
    if (r13 == 0u) {
        goto L_abea;
    }

    begin_args(&a, sp);
    a.r[0] = r13 + 0x24u;
    a.fr[0] = 0.0f;
    tc_call(0x8c028528u, &a);

    fr3 = rdf32(0x8c02ab08u);
    r5 = 10000u;
    wrf32(r13 + 0x24u, fr3);
    fr4 = rdf32(0x8c02ab0cu);
    begin_args(&a, sp);
    a.r[0] = r13 + 0x24u;
    a.r[1] = r5;
    a.r[2] = 0x7fffu;
    a.r[3] = 0u;
    a.fr[0] = fr4;
    tc_call(0x8c061180u, &a);

    r11 = 0xff11429eu;
    r2 = rd32(0x8c0a5b64u);
    r9 = 0xffffe700u;
    r10 = 0x8c0d35dcu;
    r8 = 1u;
    if (r2 != 0u) {
        goto L_ab66;
    }

    r2 = 0x8c0a76c4u;
    fr3 = rdf32(0x8c02ab20u);
    wrf32(r13 + 0x24u, fr3);
    r5 = rd32(r2);
    begin_args(&a, sp);
    a.r[0] = r13;
    a.r[1] = r5;
    tc_call(0x8c05078cu, &a);

    r5 = rd32(r12 + 0x994u) + 8u;
    begin_args(&a, sp);
    a.r[0] = r13;
    a.r[1] = r5;
    tc_call(0x8c028f6au, &a);

    r2 = rd32(sp);
    if (r2 == 0u) {
        goto L_ab66;
    }

    r3 = 0x40000100u;
    r2 = rd32(0x8c0a5a6cu);
    if ((r2 & r3) == 0u) {
        goto L_ab44;
    }

    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, r11);
    fr7 = rdf32(0x8c02ab38u);
    fr6 = rdf32(0x8c02ab3cu);
    fr5 = rdf32(0x8c02ab40u);
    r4 = rd32(r10 + 0x7e4u);
    goto L_ab5c;

L_ab44:
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, r11);
    fr7 = rdf32(0x8c02ac6cu);
    fr6 = rdf32(0x8c02ac70u);
    fr5 = rdf32(0x8c02ac74u);
    r4 = rd32(r10 + 0xcu);

L_ab5c:
    fr4 = rdf32(0x8c02ac78u);
    begin_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = r9;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    tc_call(0x8c02872cu, &a);
    sp += 8u;

L_ab66:
    r2 = 0x8c0a5b60u;
    r3 = rd32(r2);
    if (r3 != 0u) {
        goto L_abe0;
    }

    r3 = rd32(0x8c0a5b64u);
    if (r3 != 0u) {
        goto L_ab8a;
    }
    t = rd32(0x8c0a5a6cu);
    if ((t & 0x10000u) != 0u) {
        goto L_ab8a;
    }
    t = rd32(0x8c0a5a6cu);
    if ((t & 0x102400u) != 0u) {
        goto L_abe0;
    }

L_ab8a:
    r13 = rd32(r12 + 8u);
    if (r13 == 0u) {
        goto L_abea;
    }

    begin_args(&a, sp);
    a.r[0] = r13 + 0x24u;
    a.fr[0] = 0.0f;
    tc_call(0x8c028528u, &a);

    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    wrf32(r13 + 0x24u, fr3);
    r5 = rd32(0x8c0a76c4u);
    begin_args(&a, sp);
    a.r[0] = r13;
    a.r[1] = r5;
    tc_call(0x8c05078cu, &a);

    r5 = rd32(r12 + 0x5cu) + 8u;
    begin_args(&a, sp);
    a.r[0] = r13;
    a.r[1] = r5;
    tc_call(0x8c028f6au, &a);

    r2 = rd32(sp);
    if (r2 == 0u) {
        goto L_abe0;
    }

    fr7 = rdf32(0x8c02aca4u);
    fr6 = rdf32(0x8c02ac70u);
    fr5 = rdf32(0x8c02aca8u);
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, r11);
    r4 = rd32(r10 + 0x10u);
    fr4 = rdf32(0x8c02ac78u);
    begin_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = 0u;
    a.r[2] = 4u;
    a.r[3] = r9;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    tc_call(0x8c02872cu, &a);
    sp += 8u;

L_abe0:
    r2 = 0u;
    wr32(0x8c0a5b64u, r2);
    wr32(0x8c0a5b60u, r2);

L_abea:
    return;
}
