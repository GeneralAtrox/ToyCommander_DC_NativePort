#include "tc_rt.h"

/* Integer argument registers r4..r7 of a call. The float and stack argument slots start at zero;
 * the caller sets the ones the original sets before the jsr. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    return a;
}

void fn_8c027610(void)
{
    /* SH-4 registers as locals. sp is r15. Entry values of r9..r13 and PR are not visible here. */
    u32 sp = 0x8cffe000u;
    u32 r0 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 pr = 0u;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    TcArgs a;

    /* 8c027610: save r13, r12, r11, r10, r9 and PR, then reserve 176 bytes. */
    sp -= 4u;
    wr32(sp, r13);
    sp -= 4u;
    wr32(sp, r12);
    sp -= 4u;
    wr32(sp, r11);
    sp -= 4u;
    wr32(sp, r10);
    sp -= 4u;
    wr32(sp, r9);
    sp -= 4u;
    wr32(sp, pr);
    sp -= 176u;

    /* 8c027620: pick the name string by the global at 8c0df500 and call 8c04ead0. */
    r9 = 0x8c0df500u;
    r3 = rd32(r9);
    if (r3 != 0u) {
        r4 = 0x8c09f8a4u;
    } else {
        r4 = 0x8c09f894u;
    }
    a = make_args(r4, r5, r6, r7);
    r12 = tc_call(0x8c04ead0u, &a);
    if (r12 == 0u) {
        goto epilogue;
    }

    /* 8c027686: call 8c04eed8(sp+0x74, 0x3c). */
    r4 = sp + 0x74u;
    r5 = 0x3cu;
    a = make_args(r4, r5, r6, r7);
    tc_call(0x8c04eed8u, &a);

    /* 8c027690: r0 = call 8c056368(sp+0x74, r12, 0). */
    r4 = sp + 0x74u;
    r5 = r12;
    r6 = 0u;
    a = make_args(r4, r5, r6, r7);
    r0 = tc_call(0x8c056368u, &a);
    if (r0 == 0u) {
        goto epilogue;
    }

    /* 8c0276a4: call 8c051e54(sp+0x58, 0xff000000, 150, fr4 = constant at 8c027750). */
    r0 = 0x8c027750u;
    r13 = 0xff000000u;
    r4 = sp + 0x58u;
    r6 = 150u;
    r5 = r13;
    fr4 = rdf32(r0);
    a = make_args(r4, r5, r6, r7);
    a.fr[0] = fr4;
    tc_call(0x8c051e54u, &a);

    /* 8c0276b6: store 0 at sp+0x70, then call 8c04f102(r12). */
    r0 = 0x70u;
    wr32(sp + r0, 0u);
    r4 = r12;
    a = make_args(r4, r5, r6, r7);
    tc_call(0x8c04f102u, &a);
    r12 = 0u;
    goto loop_test;

loop_head:
    /* 8c0276c6: call 8c04f42e, then the function at the global 8c0fc460. */
    a = make_args(r4, r5, r6, r7);
    tc_call(0x8c04f42eu, &a);
    r12 = 0x8c0fc460u;
    r3 = rd32(r12);
    a = make_args(r4, r5, r6, r7);
    r0 = tc_call(r3, &a);
    if (r0 == 0u) {
        goto loop_exit_zero;
    }

    /* 8c0276dc: fr4 = constant at 8c027768, store it to 8c0a77a0. */
    r0 = 0x8c027768u;
    r4 = 0x8c0a77a0u;
    fr4 = rdf32(r0);
    r11 = 0x8c0fc430u;
    wrf32(r4, fr4);
    r3 = rd32(r9);
    fr5 = rdf32(r11);
    if (r3 != 0u) {
        goto block_a;
    }

    /* 8c0276ee: block B, the r3 == 0 path. */
    r4 = sp + 0x74u;
    fr5 = fr5 * fr4;
    if (r4 == 0u) {
        fr6 = 0.0f;
    } else {
        fr6 = rdf32(r4 + 0x28u);
    }
    fr6 = fr6 * fr4;
    r4 = sp + 0x74u;
    fr5 = fr5 - fr6;
    wrf32(sp + 4u, fr5);
    if (r4 == 0u) {
        fr5 = 0.0f;
    } else {
        fr5 = rdf32(r4 + 0x28u);
    }
    fr2 = 1.0f;
    fr3 = rdf32(sp + 4u);
    fr3 = fr3 + fr5;
    wrf32(sp + 0x38u, fr3);
    fr5 = rdf32(0x8c027770u);
    fr3 = rdf32(r11 + 4u);
    fr3 = fr3 * fr5;
    fr3 = -fr3;
    fr3 = fr3 + fr2;
    fr3 = fr3 * fr4;
    wrf32(sp, fr3);
    fr2 = fr2 - fr3;
    goto join;

block_a:
    /* 8c027774: block A, the r3 != 0 path. */
    fr3 = 0.0f;
    fr2 = 1.0f;
    wrf32(sp, fr3);
    wrf32(sp + 4u, fr3);
    wrf32(sp + 0x38u, fr5);

join:
    /* 8c027782: call 8c0553fc(0x8c0fc4fc) when sp+0x74 is non-zero. */
    r12 = sp + 0x74u;
    wrf32(sp + 0x3cu, fr2);
    if (r12 != 0u) {
        r4 = 0x8c0fc4fcu;
        wr32(r4 + 0xcu, r12);
        r12 = 0x8c0553fcu;
        a = make_args(r4, r5, r6, r7);
        tc_call(r12, &a);
    }

    /* 8c027798: fill the parameter block at sp+0x48 and call 8c0583a6 with a stack word. */
    r0 = 0x8c027910u;
    r4 = sp;
    fr3 = rdf32(r0);
    r4 = sp + 0x48u;
    fr5 = rdf32(sp);
    wrf32(sp + 0x14u, fr3);
    fr3 = 0.0f;
    r7 = r13;
    wrf32(sp + 0x1cu, fr3);
    fr3 = rdf32(sp + 4u);
    fr4 = 0.0f;
    wrf32(sp + 8u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 8u);
    wrf32(r4 + 4u, fr2);
    fr3 = rdf32(sp + 0x1cu);
    wrf32(r4 + 8u, fr3);
    fr3 = rdf32(sp + 0x14u);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x40u, fr4);
    r10 = 0xe0000000u;
    wrf32(sp + 0x44u, fr5);
    r6 = 0xffffffffu;
    sp -= 4u;
    wr32(sp, r10);
    r5 = sp + 0x44u;
    r12 = 0x8c0583a6u;
    r4 = sp + 0x4cu;
    a = make_args(r4, r5, r6, r7);
    a.s[0] = rd32(sp);
    tc_call(r12, &a);

    /* 8c0277ee: second parameter block at sp+0x48 (sp is now sp-4), second call to 8c0583a6. */
    r4 = sp;
    fr4 = rdf32(sp + 4u);
    fr3 = rdf32(0x8c027910u);
    r4 = sp + 0x4cu;
    fr5 = 1.0f;
    wrf32(sp + 0x24u, fr3);
    fr3 = 0.0f;
    r7 = r13;
    wrf32(sp + 0x28u, fr3);
    fr3 = rdf32(sp + 0x3cu);
    wrf32(sp + 0x1cu, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x1cu);
    wrf32(r4 + 4u, fr2);
    fr3 = rdf32(sp + 0x28u);
    wrf32(r4 + 8u, fr3);
    fr3 = rdf32(sp + 0x24u);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x44u, fr5);
    wrf32(sp + 0x48u, fr4);
    r6 = 0xffffffffu;
    sp -= 4u;
    wr32(sp, r10);
    r5 = sp + 0x48u;
    r4 = sp + 0x50u;
    a = make_args(r4, r5, r6, r7);
    a.s[0] = rd32(sp);
    tc_call(r12, &a);

    /* 8c027842: third parameter block, third call to 8c0583a6. */
    fr4 = rdf32(sp + 0x44u);
    fr3 = rdf32(0x8c027910u);
    r4 = sp + 0x50u;
    r7 = r13;
    wrf32(sp + 0x14u, fr3);
    fr3 = rdf32(r11 + 4u);
    fr5 = 0.0f;
    wrf32(sp + 0x30u, fr3);
    fr3 = rdf32(sp + 0xcu);
    wrf32(sp + 0x18u, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x18u);
    wrf32(r4 + 4u, fr2);
    fr3 = rdf32(sp + 0x30u);
    wrf32(r4 + 8u, fr3);
    fr3 = rdf32(sp + 0x14u);
    wrf32(r4 + 0xcu, fr3);
    wrf32(sp + 0x48u, fr5);
    wrf32(sp + 0x4cu, fr4);
    r6 = 0xffffffffu;
    sp -= 4u;
    wr32(sp, r10);
    r5 = sp + 0x4cu;
    r4 = sp + 0x54u;
    a = make_args(r4, r5, r6, r7);
    a.s[0] = rd32(sp);
    tc_call(r12, &a);

    /* 8c027898: fourth parameter block, fourth call to 8c0583a6 with r11 as the stack word. */
    fr5 = rdf32(sp + 0x48u);
    fr3 = rdf32(0x8c027910u);
    r4 = sp + 0x54u;
    r7 = r13;
    wrf32(sp + 0x40u, fr3);
    fr3 = rdf32(r11 + 4u);
    fr4 = 1.0f;
    wrf32(sp + 0x38u, fr3);
    fr3 = rdf32(sp + 0x44u);
    wrf32(sp + 0x3cu, fr3);
    fr3 = 0.0f;
    wrf32(r4, fr3);
    fr2 = rdf32(sp + 0x3cu);
    wrf32(r4 + 4u, fr2);
    fr3 = rdf32(sp + 0x38u);
    wrf32(r4 + 8u, fr3);
    fr3 = rdf32(sp + 0x40u);
    wrf32(r4 + 0xcu, fr3);
    r11 = 0xf0000000u;
    wrf32(sp + 0x4cu, fr4);
    wrf32(sp + 0x50u, fr5);
    r6 = 0xffffffffu;
    sp -= 4u;
    wr32(sp, r11);
    r5 = sp + 0x50u;
    r4 = sp + 0x58u;
    a = make_args(r4, r5, r6, r7);
    a.s[0] = rd32(sp);
    tc_call(r12, &a);
    sp += 0x10u;

    /* 8c0278f2: r0 = call 8c051f30(sp+0x58), then call the function at the global 8c0fc464. */
    r12 = 0x8c051f30u;
    r4 = sp + 0x58u;
    a = make_args(r4, r5, r6, r7);
    r0 = tc_call(r12, &a);
    r11 = 0x8c0fc464u;
    r3 = rd32(r11);
    r12 = r0;
    a = make_args(r4, r5, r6, r7);
    tc_call(r3, &a);
    goto loop_test;

loop_exit_zero:
    /* 8c027928: r12 = 1 leaves the loop. */
    r4 = 1u;
    r12 = r4;

loop_test:
    /* 8c02792c: loop again while r12 is zero. */
    if (r12 != 0u) {
        goto after_loop;
    }
    goto loop_head;

after_loop:
    /* 8c027934: call 8c057ac0, then the tail calls on sp+0x74. */
    a = make_args(r4, r5, r6, r7);
    tc_call(0x8c057ac0u, &a);
    r13 = sp + 0x74u;
    if (r13 == 0u) {
        goto epilogue;
    }
    r0 = rd32(0x8c0a7788u);
    if (r0 == 2u) {
        r4 = r13;
        a = make_args(r4, r5, r6, r7);
        tc_call(0x8c058d26u, &a);
    }
    r4 = r13;
    r5 = 0x28u;
    a = make_args(r4, r5, r6, r7);
    tc_call(0x8c04eed8u, &a);

epilogue:
    /* 8c027958: restore the saved registers and PR. The restores are not visible, so they are skipped. */
    return;
}
