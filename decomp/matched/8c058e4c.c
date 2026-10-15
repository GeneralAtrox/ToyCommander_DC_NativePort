#include "tc_rt.h"

/* Callee that takes no compared argument registers. */
static u32 call_plain(u32 target)
{
    TcArgs a = {0};

    return tc_call(target, &a);
}

/* Callee that reads r4 only. */
static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {0};

    a.r[0] = r4;
    return tc_call(target, &a);
}

/* Callee that reads r4..r7 and its stack arguments @(0..28,sp) at the call. */
static u32 call_regs(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &a);
}

/* fn_8c067e88 reads r0 and r1 (rlo[0], rlo[1]). */
static void call_8c067e88(u32 r0, u32 r1)
{
    TcArgs a = {0};

    a.rlo[0] = r0;
    a.rlo[1] = r1;
    tc_call(0x8c067e88u, &a);
}

s32 fn_8c058e4c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_s0, u32 param_s1)
{
    u32 sp = 0x8cffe000u;
    u32 r8_entry = sh4_r(8);
    u32 r1;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r10;
    u32 r13;
    u32 p;
    u32 t;
    u32 rv;
    s32 r11 = -1;
    f32 lit;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    /* 8c058e4c..8c058e58: mov.l r13..r8,@-r15 ; sts.l PR,@-r15 */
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
    wr32(sp, r8_entry);
    /* PR is not visible to C, so the PR slot is reserved but not written. */
    sp -= 4;
    /* 8c058e5a..8c058e5c: add -0x110,r15 */
    sp -= 0x110u;

    /* 8c058e60..8c058e6e */
    r10 = param_3;
    wr32(sp + 0x8, param_1);
    wr32(sp + 0x4, param_2);
    wr32(sp, param_4);
    wr32(sp + 0xc, rd32(0x8c0a77f8u));
    call_plain(0x8c07d002u);
    call_plain(0x8c077da8u);
    call_plain(0x8c04d1feu);

    /* 8c058e7c..8c058e92: push 0xffcfcf27, 0xff7b7bdb, param_1; call 8c07a718 */
    r5 = rd32(sp + 0x8);
    sp -= 4;
    wr32(sp, 0xffcfcf27u);
    sp -= 4;
    wr32(sp, 0xff7b7bdbu);
    sp -= 4;
    wr32(sp, r5);
    call_regs(0x8c07a718u, sp, 0x8c0fcf4cu, 0x20u, 0x15u, 0x142u);

    /* 8c058e94..8c058e9e: fr4 = fr5 = literal at 0x8c058f9c; call 8c07c964 */
    lit = rdf32(0x8c058f9cu);
    {
        TcArgs a = {0};

        a.r[0] = 0x8c0fcf4cu;
        a.fr[0] = lit;
        a.fr[1] = lit;
        tc_call(0x8c07c964u, &a);
    }

    /* 8c058ea0..8c058ec6: push the caller's stack words; call 8c059f74 */
    sp -= 4;
    wr32(sp, param_s1);
    sp -= 4;
    wr32(sp, param_s0);
    sp -= 4;
    wr32(sp, r10);
    r1 = rd32(sp + 0x1c);
    sp -= 4;
    wr32(sp, r1);
    r6 = rd32(sp + 0x1c);
    sp -= 4;
    wr32(sp, r6);
    sp -= 4;
    wr32(sp, 0x12u);
    sp -= 4;
    wr32(sp, 0x20u);
    call_regs(0x8c059f74u, sp, 0x8c0fcf4cu, 1u, 0u, 1u);

    /* 8c058eca..8c058eee: string pointer goes to the param_2 slot; call 8c07989c */
    wr32(sp + 0x2c, 0x8c0a0974u);
    sp -= 4;
    wr32(sp, 0xffffff57u);
    sp -= 4;
    wr32(sp, 0xff7b7bdbu);
    r1 = rd32(sp + 0x34);
    sp -= 4;
    wr32(sp, r1);
    sp -= 4;
    wr32(sp, 0x200000c0u);
    sp -= 4;
    wr32(sp, 2u);
    sp -= 4;
    wr32(sp, 0xfu);
    call_regs(0x8c07989cu, sp, 0x8c0fcf4cu, 3u, 0x10u, 0x13u);

    /* 8c058ef2..8c058f12: push the second set of words; call 8c07989c */
    sp -= 4;
    wr32(sp, 0xffffff57u);
    sp -= 4;
    wr32(sp, 0xffc70000u);
    sp -= 4;
    wr32(sp, 0x8c0a097cu);
    sp -= 4;
    wr32(sp, 0x200000c0u);
    sp -= 4;
    wr32(sp, 2u);
    sp -= 4;
    wr32(sp, 0x10u);
    call_regs(0x8c07989cu, sp, 0x8c0fcf4cu, 2u, 0u, 0x13u);

    /* 8c058f16..8c058f28: fr3 = 1.0 + 1.0; store 0x8c058d64 at 0x8c0fcfc4 */
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    wr32(0x8c0fcf4cu + 0x78u, 0x8c058d64u);

    /* 8c058f2a..8c058f46: first quotient, pushed as a stack word */
    fr2 = rdf32(0x8c0fcdfcu);
    fr1 = rdf32(0x8c0fc434u);
    fr2 = fr2 * fr3;
    fr1 = fr1 / fr2;
    t = (u32)sh4_ftrc(fr1);
    sp -= 4;
    wr32(sp, t);
    fr2 = rdf32(0x8c0fcdf8u);
    fr2 = fr2 * fr3;
    fr3 = rdf32(0x8c0fc430u);
    fr3 = fr3 / fr2;
    r7 = (u32)sh4_ftrc(fr3);

    /* 8c058f4a..8c058f54: call 8c07c83a; add 0x5c,sp is in the delay slot of the next call */
    call_regs(0x8c07c83au, sp, 0x8c0fcf4cu, 6u, 0xau, r7);
    sp += 0x5c;
    call_r4(0x8c07c8d8u, 0x8c0fcf4cu);

    /* 8c058f56..8c058f70: flag store, then loop while the global at 0x8c0fc48c is set */
    wr32(0x8c0a77f8u, 1u);
    sh4_set_r(8, 0x8c0fc48cu);
    if (rd32(0x8c0fc48cu) != 0) {
        do {
            call_plain(0x8c04f1feu);
        } while (rd32(0x8c0fc48cu) != 0);
    }

    /* 8c058fe0..8c059138: main loop, runs while r11 < 0 */
    while (r11 < 0) {
        call_plain(0x8c04f1feu);
        r7 = call_r4(0x8c07c2b4u, 0u);
        r6 = rd32(0x8c1128c4u);
        if (r6 != 0) {
            r5 = rd32(r6 + 0x18u);
        } else {
            r5 = 0;
        }
        if (rd32(0x8c0fc0c4u) != 0) {
            sh4_set_r(8, r8_entry);
            return 0;
        }

        if (r7 == 2u || (r7 == 1u && (r5 & 0x2000u) != 0)) {
            /* 8c059030..8c05903c */
            r13 = call_r4(0x8c05a7dcu, 0x8c0fcf4cu);
            if (r13 != 0) {
                /* 8c05903e..8c059050: bsr 8c058dca, then the tests on param_4 */
                call_r4(0x8c058dcau, 0x8c0fcf4cu);
                if ((rd32(sp) & 2u) != 0) {
                    /* 8c05904c..8c05905e */
                    t = call_r4(0x8c04d07au, r13);
                    if (t != 0) {
                        call_8c067e88(r10, r13);
                        r11 = 1;
                    } else {
                        /* 8c059062..8c05907e */
                        call_8c067e88(sp + 0x10, r13);
                        call_regs(0x8c0682e4u, sp, sp + 0x10, 0x8c0a0980u, 0u, 0u);
                        call_r4(0x8c077286u, sp + 0x10);
                    }
                } else {
                    /* 8c0590b0..8c0590b6 */
                    if ((rd32(sp) & 4u) == 0) {
                        call_8c067e88(r10, r13);
                        r11 = 1;
                    } else {
                        /* 8c0590b8..8c0590c0 */
                        t = call_r4(0x8c04d07au, r13);
                        if (t == 0) {
                            call_8c067e88(r10, r13);
                            r11 = 1;
                        } else {
                            /* 8c0590c2..8c0590f0 */
                            call_8c067e88(sp + 0x10, r13);
                            call_regs(0x8c0682e4u, sp, sp + 0x10, 0x8c0a0990u, 0u, 0u);
                            p = sp + 0x10;
                            sp -= 4;
                            wr32(sp, 0u);
                            sp -= 4;
                            wr32(sp, 0x8c0a09a8u);
                            sp -= 4;
                            wr32(sp, 0x8c0a09a0u);
                            sp -= 4;
                            wr32(sp, p);
                            t = call_regs(0x8c0774ccu, sp, p, 0x8c0a09a0u, 0x8c0a09a8u, r7);
                            sp += 0x10;
                            r7 = t;
                            if (t == 1) {
                                /* 8c0590f8..8c059100 */
                                call_8c067e88(r10, r13);
                                r11 = 1;
                            }
                        }
                    }
                }
            }
        } else if (r7 == 3u || r7 == 0x70000000u) {
            /* 8c059018 and 8c059022: r11 = r4 (0) */
            r11 = 0;
        }

        /* 8c05911e..8c05912a: call through the pointer at 0x8c0fc460 */
        rv = call_plain(rd32(0x8c0fc460u));
        if (rv != 0) {
            call_plain(0x8c07b49eu);
            call_plain(rd32(0x8c0fc464u));
        }
    }

    /* 8c059140..8c059150: loop while the global at 0x8c0fc48c is set */
    if (rd32(0x8c0fc48cu) != 0) {
        do {
            call_plain(0x8c04f1feu);
        } while (rd32(0x8c0fc48cu) != 0);
    }

    /* 8c059150..8c05916e */
    call_r4(0x8c058dcau, 0x8c0fcf4cu);
    call_r4(0x8c07abe0u, 0x8c0fcf4cu);
    call_plain(0x8c07d068u);
    call_plain(0x8c04d28cu);
    wr32(0x8c0a77f8u, rd32(sp + 0xc));

    /* 8c059170..8c059186: epilogue; r8 is restored from the saved entry value */
    sh4_set_r(8, r8_entry);
    return r11;
}
