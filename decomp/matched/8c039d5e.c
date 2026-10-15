#include "tc_rt.h"

void fn_8c039d5e(s32 param_1)
{
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 val;
    u32 piVar2;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* mov.w #0x10c,r0 / mov.l @(r0,r4),r4 */
    r4 = rd32((u32)param_1 + 0x10cu);

    /* mov.w #0x20c,r0 / mov.l @(r0,r4),r3 / tst r3,r3 / bt */
    r3 = rd32(r4 + 0x20cu);
    if (r3 == 0u) {
        return;
    }

    /* mov.l @(r0,r4),r5 / mov #0x48,r0 / mov.l @(r0,r5),r2 / tst r3,r2 / bt */
    r5 = rd32(r4 + 0x20cu);
    r2 = rd32(r5 + 0x48u);
    if ((r2 & 0x10000u) == 0u) {
        return;
    }

    /* mov.w #0x210,r0 / mov.l @(r0,r4),r4 / mov.l @(0x28,r4),r13 */
    r4 = rd32(r4 + 0x210u);
    piVar2 = rd32(r4 + 0x28u);

    /* mov.l @r13,r3 / cmp/pl r3 / bf */
    val = rd32(piVar2);
    if ((s32)val > 0) {
        /* delay slot: mov.l @r13,r4 ; jsr @r3 */
        args.r[0] = val;
        args.r[1] = r5;
        (void)tc_call(0x8c04b202u, &args);
        wr32(piVar2, 0u);
    }

    /* LAB_8c039d90: mov #0,r3 / mov.l r3,@(0x4,r13) */
    wr32(piVar2 + 0x4u, 0u);
}
