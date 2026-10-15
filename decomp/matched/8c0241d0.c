#include "tc_rt.h"

/* Calls 0x8c040ff2 with r4 = param_1 (r5 still holds param_2 at the jsr). */
static u32 call_8c040ff2(s32 param_1, s32 param_2)
{
    TcArgs args = {{0}};

    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_2;
    return tc_call(0x8c040ff2u, &args);
}

void fn_8c0241d0(s32 param_1, s32 param_2)
{
    u32 base = 0x8c0cef80u;
    u32 r2;
    u32 addr;
    u32 r0;

    if (param_1 > 0) {
        r2 = (u32)param_2 - 0x37u;
        if (param_2 == 0x37 || param_2 == 0x38 || param_2 == 0x39 ||
            param_2 == 0x3a || param_2 == 0x3b) {
            addr = base + (r2 << 2);
            r0 = call_8c040ff2(param_1, param_2);
            wr32(addr, r0);
        } else if (param_2 == 0x85) {
            r0 = call_8c040ff2(param_1, param_2);
            wr32(base + 0x14u, r0);
        } else if (param_2 == 0x86) {
            r0 = call_8c040ff2(param_1, param_2);
            wr32(base + 0x18u, r0);
        } else if (param_2 == 0x87) {
            r0 = call_8c040ff2(param_1, param_2);
            wr32(base + 0x1cu, r0);
        }
    }
}
