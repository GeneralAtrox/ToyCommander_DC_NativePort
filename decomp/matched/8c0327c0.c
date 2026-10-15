#include "tc_rt.h"

u32 fn_8c0327c0(s32 param_1)
{
    u32 r0;

    if (param_1 == 0) {
        wr32(0x8c0a72acu, 1u);
        r0 = 1u;
    } else {
        wr32(0x8c0a72acu, 0xffffffffu);
        r0 = 0u;
    }
    return r0;
}
