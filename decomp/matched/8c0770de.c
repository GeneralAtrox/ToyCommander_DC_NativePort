#include "tc_rt.h"

s32 fn_8c0770de(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r2;
    TcArgs a = {0};

    /* sts.l PR,@-r15 ; add #-4,r15 ; mov.l r5,@r15 */
    wr32(0x8cffdff8u, (u32)param_2);

    r4 = (u32)param_1;
    r2 = rd32(r4 + 0x5cu);
    if ((r2 & 0x10000u) == 0u) {
        /* LAB_8c077100 */
        r5 = rd32(r4 + 0x20u);
        r6 = rd32(r4 + 0x4u);
    } else {
        /* LAB_8c0770ee: bsr 0x8c077098 with r4 = param_1, r5 = 0x70000001 */
        a.r[0] = (u32)param_1;
        a.r[1] = 0x70000001u;
        r4 = tc_call(0x8c077098u, &a);
        if (r4 == 0u) {
            return 0;
        }
        /* LAB_8c0770fa */
        r6 = rd32(r4 + 0x2cu);
        r5 = rd32(r4 + 0x24u);
    }

    /* LAB_8c077104 */
    if (!((s32)r6 > 0)) {
        return 0;
    }

    /* LAB_8c077108 loop */
    for (;;) {
        if (rd32(r5 + 0x1cu) == (u32)param_2) {
            return (s32)r5;
        }
        r6 = r6 - 1u;
        r5 = r5 + 0x54u;
        if (!((s32)r6 > 0)) {
            break;
        }
    }

    /* LAB_8c077120 */
    return 0;
}
