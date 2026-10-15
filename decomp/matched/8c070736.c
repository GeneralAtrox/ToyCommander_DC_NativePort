#include "tc_rt.h"

void fn_8c070736(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0;
    u32 r1;
    u32 r4;
    u32 r6;
    u32 a;
    u32 b;

    /* mov #1 -> global 8c110df4 */
    wr32(0x8c110df4u, 1u);

    /* copy 16 bytes from param_2 (r4) to the block at 8c110dec's pointer */
    r0 = rd32(param_2 + 4u);
    r1 = rd32(param_2);
    a = rd32(0x8c110decu);
    wr32(a, r1);
    wr32(a + 4u, r0);
    r0 = rd32(param_2 + 12u);
    r1 = rd32(param_2 + 8u);
    wr32(a + 8u, r1);
    wr32(a + 12u, r0);

    /* copy 12 bytes from param_5 (r7) to the block at 8c110db0's pointer */
    r1 = rd32(param_5);
    b = rd32(0x8c110db0u);
    r0 = rd32(param_5 + 4u);
    wr32(b, r1);
    wr32(b + 4u, r0);
    r1 = rd32(param_5 + 8u);
    wr32(b + 8u, r1);

    /* copy 12 bytes from param_4 (r6) */
    r1 = rd32(param_4);
    b = rd32(0x8c110db0u);
    r0 = rd32(param_4 + 4u);
    wr32(b + 12u, r1);
    wr32(b + 16u, r0);
    r1 = rd32(param_4 + 8u);
    wr32(b + 20u, r1);

    /* copy 8 bytes from param_3 (r5) */
    r1 = rd32(param_3);
    b = rd32(0x8c110db0u);
    r0 = rd32(param_3 + 4u);
    wr32(b + 24u, r1);
    wr32(b + 28u, r0);

    /* fmov fr4,@(0x20,r3): raw 32-bit store of the fr4 bits */
    b = rd32(0x8c110db0u);
    wr32(b + 0x20u, param_1);

    /* final global update */
    a = rd32(0x8c110decu);
    r4 = rd32(0x8c110df0u);
    r6 = rd32(a + 12u);
    r4 = r4 >> 1;
    if ((s32)r6 < 0) {
        r4 = r4 | 4u;
    }
    wr32(0x8c110df0u, r4);
    wr32(0x8c0a89a0u, 0x8c070626u);
}
