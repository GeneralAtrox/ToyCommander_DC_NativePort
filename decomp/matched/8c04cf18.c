#include "tc_rt.h"

static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {{r4, r5, r6, r7}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_call(target, &args);
}

s32 fn_8c04cf18(s32 param_1, u32 param_r4)
{
    u32 r6 = 0;
    u32 r7;
    u32 r1;
    u32 r2;

    wr32(0x8c0a7588, 0);
    r7 = rd32(0x8c0a758c);
    if (param_1 == 0) {
        r1 = rd32(0x8c0dfa38);
        if (r1 == 0) {
            if (r7 == 0) {
                r6 = call_r(0x8c06f02e, param_r4, 0x200, r6, r7);
            } else {
                r6 = call_r(0x8c04d900, param_r4, (u32)param_1, r6, r7);
            }
        } else {
            r6 = call_r(0x8c04e3a2, param_r4, (u32)param_1, r6, r7);
            if (r6 != 0) {
                wr32(0x8c0a7588, 1);
            }
        }
    } else if (param_1 == 1) {
        if (r7 == 0) {
            r6 = call_r(0x8c06f02e, param_r4, 0x221, r6, r7);
        }
    } else if (param_1 == 2) {
        if (r7 == 0) {
            r6 = call_r(0x8c06f02e, param_r4, 0x202, r6, r7);
        }
    }

    r2 = rd32(0x8c0a758c);
    if (r2 == 0) {
        if ((s32)r6 == -1) {
            r6 = 0;
        }
    }
    return (s32)r6;
}
