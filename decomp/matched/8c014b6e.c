#include "tc_rt.h"

void fn_8c014b6e(u32 param_1, s32 param_2)
{
    u32 g = 0x8c0a76c4u;
    u32 r2;
    u32 r3;
    u32 r6;

    r3 = rd32(param_1 + 4u);
    r6 = rd32(g);
    r6 = r6 - r3;
    /* delay slot of bf/s: always executed */
    wr32(param_1 + 8u, (u32)param_2);
    if (r6 == 0u) {
        /* LAB_8c014b7c */
        r3 = rd32(param_1 + 8u);
        if (r3 == 0u) {
            return;
        }
    }
    /* LAB_8c014b82 */
    r3 = rd32(param_1 + 8u);
    r2 = rd32(param_1);
    r6 = r6 * r3;
    r2 = r2 + r6;
    wr32(param_1, r2);
    r3 = rd32(g);
    wr32(param_1 + 4u, r3);
}
