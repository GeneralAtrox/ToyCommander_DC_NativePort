#include "tc_rt.h"

/* Integer-argument call setup: r4..r7 set, fr4..fr11 and stack words zero. */
static TcArgs args_r(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    return a;
}

/* Same, with fr4 set for the 0x8c01aa5a / 0x8c01aa66 callees. */
static TcArgs args_rf(u32 r4, u32 r5, f32 fr4)
{
    TcArgs a = args_r(r4, r5);
    a.fr[0] = fr4;
    return a;
}

void fn_8c036d64(s32 param_2, s32 param_3)
{
    TcArgs a;
    u32 r5;
    u32 r13;
    u32 r11;
    u32 r12;
    u32 sp;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* r5 is never modified in this function, so it stays param_3 for every call. */
    r5 = (u32)param_3;
    r13 = (u32)param_2;

    /* Frame slot: mov.l r5,@r15 with r15 = 0x8cffe000 - 20. */
    sp = 0x8cffe000u - 20u;
    wr32(sp, r5);

    a = args_r(r13, r5);
    (void)tc_call(0x8c01a4ceu, &a);
    a = args_r(r13, r5);
    (void)tc_call(0x8c0362c4u, &a);

    /* tst r3,r3 ; bt -> epilogue */
    if (rd32(sp) == 0u) {
        return;
    }

    r11 = rd32(r13 + 0x108u);
    r12 = rd32(r13 + 0x10cu);

    a = args_r(r13, r5);
    (void)tc_call(0x8c036670u, &a);
    a = args_r(r13, r5);
    (void)tc_call(0x8c0363fcu, &a);

    /* mov.l @(100,r13),r2 ; tst with 0x20000 */
    if ((rd32(r13 + 100u) & 0x20000u) != 0u) {
        fr3 = 0.0f;
        fr2 = rdf32(r12 + 352u);
        /* fcmp/gt fr3,fr2 : if (fr2 > 0.0) store 0.0 back */
        if (fr2 > fr3) {
            wrf32(r12 + 352u, fr3);
        }
    }

    fr4 = rdf32(r12 + 348u);
    a = args_rf(r11, r5, fr4);
    (void)tc_call(0x8c01aa5au, &a);

    /* mask 0x10001 test on @(100,r13) */
    if ((rd32(r13 + 100u) & 0x10001u) == 0x10001u) {
        fr3 = rdf32(0x8c036e34u);
        fr4 = rdf32(r12 + 352u);
        fr4 = fr4 * fr3;
    } else {
        fr4 = rdf32(r12 + 352u);
    }

    a = args_rf(r11, r5, fr4);
    (void)tc_call(0x8c01aa66u, &a);

    a = args_r(r13, r5);
    (void)tc_call(0x8c036558u, &a);

    a = args_r(r13, r5);
    (void)tc_call(0x8c03a63eu, &a);

    /* Tail call: restores the saved registers, then bra 0x8c036898 with r4 = r13. */
    a = args_r(r13, r5);
    (void)tc_call(0x8c036898u, &a);
}
