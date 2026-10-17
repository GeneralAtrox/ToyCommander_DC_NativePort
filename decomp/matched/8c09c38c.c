#include "tc_rt.h"

/* Call a callee that takes only r4 (r5..r7, fr, stack and rlo unused). */
static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.s[7] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    a.rlo[2] = 0;
    a.rlo[3] = 0;
    return tc_call(target, &a);
}

/* Call a callee that takes r4 and r5. */
static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.s[7] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    a.rlo[2] = 0;
    a.rlo[3] = 0;
    return tc_call(target, &a);
}

u32 fn_8c09c38c(s32 param_1, u32 param_2)
{
    u32 p = (u32)param_1;
    u32 r;

    /* mov.l @(0x18,r14),r3 ; mov.l r3,@(r0,r14) with r0 = 0x1044 */
    wr32(p + 0x1044u, rd32(p + 0x18u));
    /* mov.l r5,@r15 : local at frame (r15 = 0x8cffe000 - 12) */
    wr32(0x8cffe000u - 12u, param_2);

    r = call_r4(0x8c09b3feu, p);
    if (r != 0u) {
        r = call_r4(0x8c09c114u, p);
        if (r != 0u) {
            return 0xffffffffu;
        }
        r = call_r4(0x8c09b3feu, p);
        if (r != 0u) {
            return 0xffffffffu;
        }
    }

    r = call_r4(0x8c09b756u, p);
    if (r == 0xfffffffeu) {
        return 0xffffffffu;
    }

    (void)call_r4(0x8c09b9b4u, p);
    (void)call_r4(0x8c09b8e8u, p);
    (void)call_r4_r5(0x8c09ba54u, p, param_2);
    (void)call_r4(0x8c09bfb6u, p);

    /* mov.b @(0x1110,r14) zero-extended; if (>= 4) skip the check */
    if (rd8(p + 0x1110u) < 4u) {
        r = call_r4(0x8c09c114u, p);
        if (r != 0u) {
            return 0xffffffffu;
        }
    }

    (void)call_r4_r5(0x8c09c188u, p, param_2);
    return 0u;
}
