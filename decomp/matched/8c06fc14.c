#include "tc_rt.h"

/* Fill the stack-argument words @(0,r15)..@(28,r15) that the callee sees at the call. */
static void fill_s(TcArgs *a, u32 sp)
{
    u32 k;
    for (k = 0; k < 8u; k++) {
        a->s[k] = rd32(sp + 4u * k);
    }
    for (k = 0; k < 8u; k++) {
        a->fr[k] = 0.0f;
    }
}

void fn_8c06fc14(s32 param_1, u32 param_2)
{
    u32 r12 = (u32)param_1;
    u32 r11 = param_2;
    u32 r15 = 0x8cffdcf8u; /* 0x8cffe000 - 24 (pushes) - 752 (frame) */
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r1;
    TcArgs a;

    /* jsr 8c04eed8(param_1, 5244) */
    a.r[0] = r12;
    a.r[1] = 5244u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    fill_s(&a, r15);
    (void)tc_call(0x8c04eed8u, &a);

    r2 = rd32(r11);
    wr32(r12 + 748u, r2);
    wr32(r12 + 752u, r2);
    r3 = rd32(r11 + 4u);
    wr32(r12 + 744u, r3);
    r3 = rd32(r12 + 744u);
    if (r3 > 6u) {
        wr32(r12 + 744u, 6u);
    }

    r13 = 0u;
    r3 = rd32(r11 + 4u);
    if (r13 < r3) {
        do {
            /* jsr 8c0500ea(r11, r13, r15) */
            a.r[0] = r11;
            a.r[1] = r13;
            a.r[2] = r15;
            a.r[3] = 0u;
            fill_s(&a, r15);
            (void)tc_call(0x8c0500eau, &a);

            /* r1 = 744 * r13 + r12 + 756 ; r2 = r15 + 8 ; r0 = 744 */
            r1 = (744u * r13) + r12 + 756u;
            r2 = r15 + 8u;

            /* jsr 8c081c2c(r0=744, r1, r2) */
            a.r[0] = 0u;
            a.r[1] = 0u;
            a.r[2] = 0u;
            a.r[3] = 0u;
            a.rlo[0] = 744u;
            a.rlo[1] = r1;
            a.rlo[2] = r2;
            a.rlo[3] = 0u;
            fill_s(&a, r15);
            (void)tc_call(0x8c081c2cu, &a);

            r13 = r13 + 1u;
        } while (r13 < rd32(r11 + 4u));
    }
}
