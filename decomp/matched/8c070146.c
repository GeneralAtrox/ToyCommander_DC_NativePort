#include "tc_rt.h"

void fn_8c070146(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;

    /* mov.l 0x8c070198,r0 ; mov #1,r1 ; mov.l r1,@r0 */
    r0 = 0x8c110d38u;
    r1 = 1u;
    wr32(r0, r1);

    /* mov.l 0x8c0701a4,r6 ; mov #0xc,r0 */
    r6 = 0x8c110d30u;
    r0 = 0xcu;

    /* copy the 16 bytes at param_2 to *(0x8c110d30) */
    r1 = rd32(param_2 + 4u);
    r2 = rd32(param_2);
    r3 = rd32(r6);
    wr32(r3, r2);
    wr32(r3 + 4u, r1);
    r1 = rd32(param_2 + 0xcu);
    r2 = rd32(param_2 + 8u);
    r4 = 0x8c110cf4u;
    wr32(r3 + 8u, r2);
    wr32(r3 + 0xcu, r1);

    /* copy the 12 bytes at param_3 to *(0x8c110cf4) */
    r2 = rd32(param_3);
    r3 = rd32(r4);
    wr32(r3, r2);
    r1 = rd32(param_3 + 4u);
    wr32(r3 + 4u, r1);
    r2 = rd32(param_3 + 8u);
    r5 = 0x8c110d34u;
    wr32(r3 + 8u, r2);

    /* fmov fr4,@(r0,r3): store param_1 bits at *(0x8c110cf4) + 0xc */
    r3 = rd32(r4);
    wr32(r0 + r3, param_1);

    /* r3 = *(0x8c110d30); r4 = *(0x8c110d34) >> 1; r6 = word at r3+0xc */
    r3 = rd32(r6);
    r4 = rd32(r5);
    r6 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r6 < 0)
    {
        /* mov #4,r2 ; or r2,r4 */
        r2 = 4u;
        r4 = r4 | r2;
    }

    /* mov r4,r6 ; mov.l r4,@r5 ; mov.l 0x8c0701bc,r3 ; mov.l r2,@r3 (delay slot) */
    r6 = r4;
    wr32(r5, r4);
    r3 = 0x8c0a899cu;
    r2 = 0x8c07004eu;
    wr32(r3, r2);
}
