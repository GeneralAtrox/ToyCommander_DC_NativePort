#include "tc_rt.h"

void fn_8c099044(s32 param_1)
{
    TcArgs a = {0};
    TcArgs b = {0};
    TcArgs c = {0};
    u32 r14 = (u32)param_1;
    u32 r4;
    u32 r1;

    /* mov #0x70,r0; mov.l @(r0,r14),r0; cmp/eq #2,r0; bf */
    if (rd32(r14 + 0x70u) == 2u) {
        /* jsr @r2 (8c08ed42), r4 = r14 */
        a.r[0] = r14;
        (void)tc_call(0x8c08ed42u, &a);
    }

    /* mov.l @r3,r4 : r4 = *(0x8c0b023c) */
    r4 = rd32(0x8c0b023cu);
    if (r4 == 0u) {
        goto LAB_74;
    }
    /* mov.l @r4,r1; tst r1,r1; bt */
    r1 = rd32(r4);
    if (r1 == 0u) {
        goto LAB_74;
    }

    /* tail jmp @r3 (8c08ed9a): r4 = r14, r5 = 0, r6 = 2000 */
    b.r[0] = r14;
    b.r[1] = 0u;
    b.r[2] = 2000u;
    (void)tc_call(0x8c08ed9au, &b);
    return;

LAB_74:
    /* tail jmp @r3 (8c04c1be): r4 = r14 */
    c.r[0] = r14;
    (void)tc_call(0x8c04c1beu, &c);
    return;
}
