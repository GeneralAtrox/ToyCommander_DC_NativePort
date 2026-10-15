#include "tc_rt.h"

void fn_8c038b3e(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 i = 0;
    u32 result;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    if (rd32(base + 100) != 0) {
        do {
            args.r[0] = base;
            args.r[1] = i;
            result = tc_call(0x8c038ad0, &args);
            wr32(base + 200 + (i << 2), result);
            i = i + 1;
        } while (i < rd32(base + 100));
    }

    args.r[0] = base;
    (void)tc_call(0x8c038620, &args);
}
