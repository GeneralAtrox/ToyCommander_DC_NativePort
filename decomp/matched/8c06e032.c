#include "tc_rt.h"

/* Argument block for a call whose callee takes r4 and r5 only. */
static TcArgs args2(u32 a0, u32 a1)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    a.r[0] = a0;
    a.r[1] = a1;
    return a;
}

u32 fn_8c06e032(s32 param_1, s32 param_2)
{
    u32 r13 = (u32)param_1;
    u32 r14 = (u32)param_2;
    u32 sp;
    u32 r0;
    u32 target;
    TcArgs a;
    TcArgs a2;

    /* prologue: mov.l r14,@-r15 ; mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-4,r15 */
    wr32(0x8cffe000u - 4u, r14);
    wr32(0x8cffe000u - 8u, r13);
    /* the PR slot (0x8cffdff4) receives the return address; not observable here */
    sp = 0x8cffe000u - 16u;

    if (r13 == 0u) {
        return 0xfffffffeu;
    }
    if ((rd8(r13 + 7u) & 0x80u) == 0u || rd32(r13 + 0x34u) == 0u) {
        return 0xffffffffu;
    }

    if (r14 != 0u && rd32(r13 + 0x3cu) != 0u) {
        a = args2(r13, r14);
        r0 = tc_call(0x8c08deaau, &a);
        wr32(r14 + 0x4cu, r0);

        a = args2(r13, r14);
        r0 = tc_call(0x8c08dee2u, &a);
        wr32(r14 + 0x54u, r0);

        a = args2(r13, r14);
        r0 = tc_call(0x8c08de5eu, &a);
        wr32(r14 + 0x50u, r0);

        if (rd32(r14 + 0x50u) == 0xffffffffu) {
            return 0xfffffffau;
        }
    }

    if (rd32(r13 + 0x18u) == 0u) {
        return 1u;
    }

    target = rd32(r13 + 0x34u);
    a = args2(r13, r14);
    r0 = tc_call(target, &a);
    wr32(sp, r0);

    if (r14 != 0u && (rd8(r14 + 0x67u) & 0x40u) != 0u) {
        a2 = args2(r13, r14);
        (void)tc_call(0x8c08e304u, &a2);
    }

    return rd32(sp);
}
