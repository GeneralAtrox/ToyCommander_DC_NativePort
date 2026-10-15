#include "tc_rt.h"

void fn_8c0701cc(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;

    /* mov #0,r3; mov.l r3,@r13 with r13 = 0x8c110d34 */
    wr32(0x8c110d34u, 0u);
    r2 = 0x8c110cbcu;
    r3 = r2;
    r3 = r3 + 0x10u;
    r7 = 0x8c110cecu;
    wr32(r7, r2);
    r6 = 0x8c110cf0u;
    wr32(r6, r3);
    r2 = r3 + 0x10u;
    r3 = 0x8c110cf4u;
    wr32(r3, r2);
    r1 = 0x8c110cf8u;
    r7 = 0x8c110d2cu;
    r3 = r1 + 0x10u;
    r2 = r3 + 0x10u;
    r0 = 0x8c110d28u;
    wr32(r0, r1);
    wr32(r7, r3);
    r3 = 0x8c110d30u;
    wr32(r3, r2);

    /* copy 16 bytes from param_2 to *(0x8c110d2c) */
    r1 = rd32(r7);
    r0 = rd32(param_2);
    r3 = rd32(param_2 + 4u);
    wr32(r1, r0);
    wr32(r1 + 4u, r3);
    r0 = rd32(param_2 + 8u);
    r3 = rd32(param_2 + 12u);
    wr32(r1 + 8u, r0);
    wr32(r1 + 12u, r3);

    /* copy 12 bytes from param_3 to *(0x8c110cf0) */
    r3 = rd32(param_3);
    r2 = rd32(r6);
    r1 = rd32(param_3 + 4u);
    wr32(r2, r3);
    wr32(r2 + 4u, r1);
    r1 = 12u;
    r3 = rd32(param_3 + 8u);
    wr32(r2 + 8u, r3);

    /* fmov fr4,@(r0,r1): store the float bits of param_1 */
    r0 = rd32(r6);
    wr32(r0 + r1, param_1);

    r3 = rd32(r7);
    r4 = rd32(0x8c110d34u);
    r5 = rd32(r3 + 12u);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r2 = 4u;
        r4 = r4 | r2;
    }

    r5 = r4;
    wr32(0x8c110d34u, r4);
    wr32(0x8c0a899cu, 0x8c070146u);
    return;
}
