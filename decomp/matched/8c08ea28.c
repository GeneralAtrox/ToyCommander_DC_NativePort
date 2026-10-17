#include "tc_rt.h"

void fn_8c08ea28(u32 param_1, s32 param_2, s32 param_3)
{
    /* r15 after the prologue: entry r15 0x8cffe000 minus 20 (saved regs) minus 12 (locals) */
    u32 frame = 0x8cffdfe0u;
    u32 r14 = (u32)param_2;
    u32 r12 = (u32)param_3;
    u32 s0;
    u32 s1;
    u32 s2;
    TcArgs a;
    u32 n;

    /* mov.l r4,@(0x8,r15) */
    wr32(frame + 8u, param_1);

    while ((s32)r12 > 8) {
        /* call 0x8c08ed94(frame, r14 + 4, 4) */
        a.r[0] = frame;
        a.r[1] = r14 + 4u;
        a.r[2] = 4u;
        a.r[3] = 0u;
        a.fr[0] = 0.0f; a.fr[1] = 0.0f; a.fr[2] = 0.0f; a.fr[3] = 0.0f;
        a.fr[4] = 0.0f; a.fr[5] = 0.0f; a.fr[6] = 0.0f; a.fr[7] = 0.0f;
        a.s[0] = 0u; a.s[1] = 0u; a.s[2] = 0u; a.s[3] = 0u;
        a.s[4] = 0u; a.s[5] = 0u; a.s[6] = 0u; a.s[7] = 0u;
        a.rlo[0] = 0u; a.rlo[1] = 0u; a.rlo[2] = 0u; a.rlo[3] = 0u;
        (void)tc_call(0x8c08ed94u, &a);

        /* call 0x8c08ed94(frame + 4, r14, 4) */
        a.r[0] = frame + 4u;
        a.r[1] = r14;
        a.r[2] = 4u;
        (void)tc_call(0x8c08ed94u, &a);

        s0 = rd32(frame);
        s1 = rd32(frame + 4u);
        s2 = rd32(frame + 8u);

        /* call 0x8c08e6ea(s2, s1, r14 + 8, s0) */
        a.r[0] = s2;
        a.r[1] = s1;
        a.r[2] = r14 + 8u;
        a.r[3] = s0;
        (void)tc_call(0x8c08e6eau, &a);

        n = s0 + 8u;
        r12 = r12 - n;
        r14 = r14 + n;
    }
}
