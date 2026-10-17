#include "tc_rt.h"

s32 fn_8c09c336(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 r0;
    u32 r2;
    u32 r3;

    if ((((u32)rd16(base + 0x1104u)) & 3u) == 2u && rd32(base + 0x10b4u) == 0u) {
        /* LAB_8c09c35a */
        r3 = base + 0x2b0u;
        r0 = (u32)(s32)(s16)rd16(base + 0x50u);
        r3 = rd32(r3);
        r2 = base + 0x10acu;
        r0 = r0 + 2u;
        r0 = r0 * r3;
        r2 = rd32(r2);
        r0 = r0 << 2;
        r0 = r0 + r2;
        return (s32)r0;
    }

    /* LAB_8c09c34a */
    r3 = base + 0x10acu;
    r0 = rd32(base + 0x2b0u);
    r3 = rd32(r3);
    r0 = r0 << 2;
    r0 = r0 + r3;
    return (s32)r0;
}
