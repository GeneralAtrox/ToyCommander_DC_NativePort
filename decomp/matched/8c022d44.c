#include "tc_rt.h"

s32 fn_8c022d44(void)
{
    s32 r2 = (s32)rd32(0x8c0a5a90u);

    if (r2 > 0) {
        u32 r0 = rd32(0x8c0a5a78u);
        r0 = r0 + 1u;
        return (s32)r0;
    }
    return 0;
}
