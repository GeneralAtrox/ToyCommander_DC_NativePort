#include "tc_rt.h"

u32 fn_8c099316(s32 param_1)
{
    u32 r0;

    r0 = rd32((u32)param_1 + 0x4);
    r0 = rd32(r0 + 0x40);
    r0 = rd32(r0 + 0x6c);
    return r0;
}
