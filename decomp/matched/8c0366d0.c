#include "tc_rt.h"

static void call_r4(u32 target, u32 r4)
{
    TcArgs args = {{0}};
    args.r[0] = r4;
    (void)tc_call(target, &args);
}

void fn_8c0366d0(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 r4 = rd32(r13 + 0x108);
    u32 r3 = rd32(r4 + 0x34);

    if (r3 == 0) {
        return;
    }
    call_r4(0x8c035824, r13);
    call_r4(0x8c01072c, r13);
    call_r4(0x8c01a49c, r13);
    call_r4(0x8c035bb8, r13);
    call_r4(0x8c0360ce, r13);
    call_r4(0x8c036226, r13);
    call_r4(0x8c01a4ce, r13);
}
