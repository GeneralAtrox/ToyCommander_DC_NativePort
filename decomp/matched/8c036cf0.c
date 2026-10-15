#include "tc_rt.h"

/* Calls a callee that compares only r4. The other argument registers stay zero. */
static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    return tc_call(target, &a);
}

void fn_8c036cf0(s32 param_1, s32 param_2, f32 param_fr8)
{
    u32 r13;
    u32 r12;
    u32 r5;
    TcArgs a = {0};
    TcArgs b = {0};

    r13 = (u32)param_1;

    /* Frame writes: mov.l r13,@-r15 / mov.l r12,@-r15 / mov.l r5,@r15 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff0u, (u32)param_2);

    if (call_r4(0x8c03625eu, r13) != 0) {
        if (param_2 != 0) {
            (void)call_r4(0x8c035824u, r13);
        }
        sh4_set_r(14, sh4_r(14));
        (void)call_r4(0x8c035bb8u, r13);
        (void)call_r4(0x8c0360ceu, r13);
        (void)call_r4(0x8c0361c8u, r13);
        (void)call_r4(0x8c01072cu, r13);
        (void)call_r4(0x8c01a49cu, r13);

        r5 = rd32(r13 + 0x64u) & 0x20000u;
        a.r[0] = r13;
        a.r[1] = r5;
        (void)tc_call(0x8c01aae0u, &a);

        r12 = r13;
        b.r[0] = r13;
        b.fr[4] = param_fr8;
        (void)tc_call(0x8c03a2f6u, &b);
        (void)call_r4(0x8c03a134u, r12);
        (void)call_r4(0x8c039eb0u, r12);
        /* Tail call: jmp @r2 to 0x8c046402. The void result discards its r0. */
        (void)call_r4(0x8c046402u, r12);
    }
}
