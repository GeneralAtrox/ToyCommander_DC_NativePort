#include "tc_rt.h"

u32 fn_8c041fdc(s32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 base;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    f32 fr4;

    base = (u32)param_1;

    /* mov #0x64,r0 / mov.l @(r0,r7),r0 / tst #0x2,r0 / bt */
    if ((rd32(base + 0x64u) & 0x2u) != 0u) {
        return 0u;
    }

    /* LAB_8c041fea: fldi0 fr4 runs in the bt/s delay slot on both paths */
    fr4 = 0.0f;
    if (rd32(0x8c0a7304u) == 0u) {
        /* LAB_8c041ffc */
        wrf32(param_4, 1.0f);
    } else {
        /* LAB_8c041ff4 */
        wrf32(param_4, fr4);
    }

    /* LAB_8c042002 */
    r3 = rd32(base + 0x100u);
    r1 = rd32(r3);
    if ((s32)r1 >= 7) {
        /* LAB_8c04200e */
        r3 = rd32(base + 0x108u) + 0xa8u;
        r1 = rd32(r3);
        r2 = rd32(r3 + 4u);
        wr32(param_3, r1);
        wr32(param_3 + 4u, r2);
        r1 = rd32(r3 + 8u);
        wr32(param_3 + 8u, r1);
    } else {
        /* LAB_8c042040 */
        r4 = param_3 + 8u;
        wrf32(param_3, fr4);
        wrf32(r4, fr4);
        wrf32(r4 - 4u, fr4);
    }

    /* LAB_8c04204a */
    r4 = rd32(base + 0x108u);
    r3 = rd32(r4 + 0x24u);
    r2 = rd32(r4 + 0x28u);
    wr32(param_2, r3);
    wr32(param_2 + 4u, r2);
    r3 = rd32(r4 + 0x2cu);
    wr32(param_2 + 8u, r3);
    return 1u;
}
