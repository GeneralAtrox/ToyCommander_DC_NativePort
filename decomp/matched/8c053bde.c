#include "tc_rt.h"

/* Stores the words at @(0..28,r15) into the callee's stack arguments. */
static void load_stack(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

/* jsr with no register arguments, returns r0. */
static u32 call_none(u32 target, u32 sp)
{
    TcArgs a = {0};

    load_stack(&a, sp);
    return tc_call(target, &a);
}

/* jsr with r4 = r4v, returns r0. */
static u32 call_r4(u32 target, u32 sp, u32 r4v)
{
    TcArgs a = {0};

    a.r[0] = r4v;
    load_stack(&a, sp);
    return tc_call(target, &a);
}

/* jsr with r4 = r4v, returns fr0. */
static f32 call_r4_f(u32 target, u32 sp, u32 r4v)
{
    TcArgs a = {0};

    a.r[0] = r4v;
    load_stack(&a, sp);
    return tc_callf(target, &a);
}

/* jsr @r12 (0x8c0531c4) with fr4, fr5 and s0 at sp. */
static void call_draw(u32 sp, f32 fr4v, f32 fr5v)
{
    TcArgs a = {0};

    a.fr[0] = fr4v;
    a.fr[1] = fr5v;
    load_stack(&a, sp);
    (void)tc_call(0x8c0531c4u, &a);
}

u32 fn_8c053bde(u32 param_1, u32 param_2)
{
    u32 sp;
    u32 i;
    u32 r0;
    u32 r2v;
    u32 r4;
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    /* Prologue: mov.l r13..r8,@-r15 and sts.l PR,@-r15. The caller's register
       values are not visible to C, so the saved words are stored as zero. */
    sp = 0x8cffe000u;
    for (i = 0; i < 7u; i++) {
        sp -= 4u;
        wr32(sp, 0u);
    }
    sp -= 0x14u;

    wr32(sp + 4u, param_1);
    wr32(sp + 0x10u, param_2);
    wr32(sp + 0xcu, rd32(0x8c0a77f8u));

    r0 = call_none(rd32(0x8c0fc468u), sp);
    wr32(sp + 8u, r0);
    if (rd32(0x8c0a7788u) == 2u) {
        (void)call_none(0x8c057aeeu, sp);
    }
    if (rd32(sp + 8u) != 0u) {
        (void)call_none(rd32(0x8c0fc464u), sp);
    }

    wr32(0x8c0a77f8u, 1u);
    while (rd32(0x8c0fc48cu) != 0u) {
        (void)call_none(0x8c04f1feu, sp);
    }

    fr3 = rdf32(0x8c053c80u);
    wrf32(0x8c0a77a4u, fr3);
    (void)call_r4(0x8c04f556u, sp, 0x8c0fc478u);
    wr32(0x8c0a7844u, rd32(sp + 0x10u));
    wr32(0x8c0a7848u, 0xffffffffu);

    while (rd32(sp + 4u) != 0u) {
        (void)call_r4(0x8c04f556u, sp, 0x8c0fc470u);
        (void)call_none(0x8c04f1feu, sp);
        r0 = call_r4(0x8c04f572u, sp, 0x8c0fc470u);
        wr32(0x8c0fc480u, r0);
        if (rd32(0x8c0fc48cu) != 0u) {
            break;
        }

        (void)call_r4(0x8c04f556u, sp, 0x8c0fc470u);
        if (rd32(0x8c0a7788u) == 2u) {
            r4 = call_none(0x8c057c5cu, sp);
        } else {
            r4 = 0u;
        }

        if (r4 != 0u) {
            fr4 = rdf32(0x8c053e04u);
            wrf32(sp, fr4);
            if (rd32(0x8c0a76d8u) != 0u) {
                fr5 = rdf32(0x8c053e14u);
                sp -= 4u;
                wr32(sp, 0x8c0a0760u);
                call_draw(sp, fr4, fr5);
                sp += 4u;
            }

            fr3 = rdf32(0x8c053e14u);
            sp -= 4u;
            wr32(sp, rd32(0x8c0fc480u));
            sp -= 4u;
            wr32(sp, 0x8c0a0770u);
            fr5 = rdf32(0x8c0fc5dcu + 0x820u);
            fr5 = fr5 + fr3;
            call_draw(sp, fr4, fr5);

            fr0 = 1.0f;
            fr0 = fr0 + fr0;
            sp -= 4u;
            wr32(sp, rd32(0x8c0fc484u));
            sp -= 4u;
            wr32(sp, 0x8c0a077cu);
            fr5 = rdf32(0x8c053e14u);
            fr3 = rdf32(0x8c0fc5dcu + 0x820u);
            fr5 = fr0 * fr3 + fr5;
            call_draw(sp, fr4, fr5);

            fr0 = call_r4_f(0x8c04f59au, sp, rd32(0x8c0fc488u));
            sp -= 4u;
            wrf32(sp, fr0);
            r2v = rd32(0x8c0fc488u);
            sp -= 4u;
            wr32(sp, r2v);
            sp -= 4u;
            wr32(sp, 0x8c0a0788u);
            fr5 = rdf32(0x8c053e14u);
            fr0 = rdf32(0x8c053e34u);
            fr3 = rdf32(0x8c0fc5dcu + 0x820u);
            fr5 = fr0 * fr3 + fr5;
            call_draw(sp, fr4, fr5);
            sp += 0x1cu;

            if (rd32(0x8c0fc488u) != 0u) {
                fr0 = call_r4_f(0x8c04f59au, sp, rd32(0x8c0fc488u));
                fr3 = 1.0f;
                fr3 = fr3 / fr0;
                sp -= 4u;
                wrf32(sp, fr3);
                sp -= 4u;
                wr32(sp, 0x8c0a079cu);
                fr5 = rdf32(0x8c053e14u);
                fr0 = rdf32(0x8c053e3cu);
                fr3 = rdf32(0x8c0fc5dcu + 0x820u);
                fr5 = fr0 * fr3 + fr5;
                call_draw(sp, fr4, fr5);
                sp += 8u;
            }

            (void)call_none(rd32(0x8c0fc464u), sp);
        }

        r0 = call_r4(0x8c04f572u, sp, 0x8c0fc470u);
        wr32(0x8c0fc484u, r0);
        if ((s32)rd32(sp + 4u) > 0) {
            wr32(sp + 4u, rd32(sp + 4u) - 1u);
        }
        r0 = call_r4(0x8c04f572u, sp, 0x8c0fc478u);
        wr32(0x8c0fc488u, r0);
    }

    while (rd32(0x8c0fc48cu) != 0u) {
        (void)call_none(0x8c04f1feu, sp);
    }

    wr32(0x8c0a77f8u, rd32(sp + 0xcu));
    if (rd32(sp + 8u) != 0u) {
        if (rd32(0x8c0a7788u) == 2u) {
            (void)call_none(0x8c057c5cu, sp);
        }
    }

    return rd32(0x8c0a7788u);
}
