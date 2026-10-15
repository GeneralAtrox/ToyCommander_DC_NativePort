#include "tc_rt.h"

void fn_8c0707d4(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;

    /* 8c0707d4..8c0707e2: clear the global at 8c110df0, set up the pointer globals */
    r3 = 0;
    wr32(0x8c110df0u, r3);
    r2 = 0x8c110d3cu;
    r1 = 0x8c110da8u;
    r3 = r2 + 0x24u;
    wr32(r1, r2);                       /* *(8c110da8) = 8c110d3c */
    wr32(0x8c110dacu, r3);              /* *(8c110dac) = 8c110d60 */
    r2 = r3 + 0x24u;                    /* 8c110d84 */
    wr32(0x8c110db0u, r2);              /* *(8c110db0) = r2 */

    r1 = 0x8c110db4u;
    r3 = r1 + 0x10u;                    /* 8c110dc4 */
    r2 = r3 + 0x10u;                    /* 8c110dd4 */
    wr32(0x8c110de4u, r1);              /* *(8c110de4) = 8c110db4 */
    wr32(0x8c110de8u, r3);              /* *(8c110de8) = 8c110dc4 */
    wr32(0x8c110decu, r2);              /* *(8c110dec) = 8c110dd4 */

    /* copy param_2[0..3] into the block at *(8c110de8) */
    r0 = rd32(param_2);
    r1 = rd32(0x8c110de8u);
    r3 = rd32(param_2 + 4u);
    wr32(r1, r0);
    wr32(r1 + 4u, r3);
    r3 = rd32(param_2 + 12u);
    r0 = rd32(param_2 + 8u);
    wr32(r1 + 8u, r0);
    wr32(r1 + 12u, r3);

    /* param_5[0..2] -> block at *(8c110dac) */
    r2 = rd32(0x8c110dacu);
    r3 = rd32(param_5);
    r1 = rd32(param_5 + 4u);
    wr32(r2, r3);
    wr32(r2 + 4u, r1);
    r3 = rd32(param_5 + 8u);
    wr32(r2 + 8u, r3);

    /* param_4[0..2] -> *(8c110dac)+0x0c.. */
    r0 = rd32(0x8c110dacu);
    r3 = rd32(param_4);
    r2 = rd32(param_4 + 4u);
    wr32(r0 + 0x0cu, r3);
    wr32(r0 + 0x10u, r2);
    r3 = rd32(param_4 + 8u);
    wr32(r0 + 0x14u, r3);

    /* param_3[0..1] -> *(8c110dac)+0x18.. */
    r1 = rd32(0x8c110dacu);
    r3 = rd32(param_3);
    r2 = rd32(param_3 + 4u);
    wr32(r1 + 0x18u, r3);
    wr32(r1 + 0x1cu, r2);

    /* float param (fr4, raw bits) -> *(8c110dac)+0x20 */
    r1 = 0x20u;
    r0 = rd32(0x8c110dacu);
    wr32(r0 + r1, param_1);

    /* flag update on the global at 8c110df0 */
    r3 = rd32(0x8c110de8u);
    r4 = rd32(0x8c110df0u);
    r2 = rd32(r3 + 0x0cu);
    r4 = r4 >> 1;
    if ((s32)r2 < 0) {
        r4 = r4 | 4u;
    }
    wr32(0x8c110df0u, r4);

    /* function pointer store */
    wr32(0x8c0a89a0u, 0x8c070736u);
}
