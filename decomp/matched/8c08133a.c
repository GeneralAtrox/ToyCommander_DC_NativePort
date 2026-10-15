#include "tc_rt.h"

u32 fn_8c08133a(s32 param_1)
{
    u32 r0;
    u32 r2;
    u32 r3;
    u32 r4;
    TcArgs a = {0};

    r3 = (u32)param_1;
    r4 = (u32)param_1;
    r4 = r4 << 1;
    r4 = r4 + r3;
    r4 = r4 << 2;
    r4 = r4 << 2;
    r2 = rd32(0x8c0fd7f4u + r4);
    r4 = r2;
    /* mov.l r2,@r15 with r15 = 0x8cffdffc after sts.l/add #-4 */
    wr32(0x8cffdffcu, r2);
    /* delay slot: mov.l @r4,r4 */
    r4 = rd32(r4);
    a.r[0] = r4;
    r0 = tc_call(0x8c0b3784u, &a);
    r4 = r0;
    if (r4 == 0) {
        return 0x8c0a27d0u;
    }
    return rd32(r4 + 0x24u);
}
