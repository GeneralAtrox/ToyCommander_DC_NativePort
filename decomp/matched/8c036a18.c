#include "tc_rt.h"

/* Call a function whose only compared argument register is r4. */
static void call_r4(u32 target, u32 r4)
{
    TcArgs a = {{r4, 0, 0, 0}, {0}, {0}, {0}};
    (void)tc_call(target, &a);
}

void fn_8c036a18(s32 param_2, s32 param_3, f32 param_fr8)
{
    u32 r13;
    u32 r12;
    s32 r3;
    f32 fr4;

    r13 = (u32)param_2;

    /* mov.l r5,@r15 : local at r15 = 0x8cffe000 - 16 */
    wr32(0x8cffdff0u, (u32)param_3);

    /* bsr 0x8c03625e */
    {
        TcArgs a = {{r13, 0, 0, 0}, {0}, {0}, {0}};
        if (tc_call(0x8c03625eu, &a) == 0) {
            return;
        }
    }

    /* mov.l @r15,r3 : re-read after the call, a callee may have changed it */
    r3 = (s32)rd32(0x8cffdff0u);
    /* mov.l @(0x10c,r13),r12 */
    r12 = rd32(r13 + 268u);

    if (r3 != 0) {
        call_r4(0x8c035824u, r13);
    }

    /* r14 is runtime state the callee reads: pass its entry value through */
    sh4_set_r(14, sh4_r(14));
    call_r4(0x8c035bb8u, r13);
    call_r4(0x8c0360ceu, r13);
    call_r4(0x8c0361c8u, r13);
    call_r4(0x8c01072cu, r13);
    call_r4(0x8c01a49cu, r13);

    /* mov.l @(0x144,r12),r3 ; cmp/pl r3 */
    r3 = (s32)rd32(r12 + 324u);
    if (r3 > 0) {
        /* fmov.s @(0x160,r12),fr4 */
        fr4 = rdf32(r12 + 352u);
        {
            TcArgs a = {{r13, 0, 0, 0}, {fr4}, {0}, {0}};
            (void)tc_call(0x8c03b5b0u, &a);
        }
    }

    call_r4(0x8c0365d2u, r13);

    /* mov r13,r12 */
    r12 = r13;
    {
        /* fr8 is the float argument, so it goes in fr[4] */
        TcArgs a = {{r13, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, param_fr8, 0.0f, 0.0f, 0.0f}, {0}, {0}};
        (void)tc_call(0x8c03a2f6u, &a);
    }

    call_r4(0x8c03a134u, r12);

    /* jmp 0x8c046402 : tail call, then return to our caller */
    call_r4(0x8c046402u, r12);
    return;
}
