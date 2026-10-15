#include "tc_rt.h"

static void call_r4(u32 target, u32 p)
{
    TcArgs args = { 0 };
    args.r[0] = p;
    (void)tc_call(target, &args);
}

void fn_8c03670c(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 obj = rd32(p + 0x108);
    u32 cur = rd32(p + 0x10c);

    if (rd32(obj + 0x34) == 0) {
        return;
    }
    if (rd32(cur + 0xd0) == 0xffffffffu) {
        return;
    }

    call_r4(0x8c035824u, p);
    call_r4(0x8c01072cu, p);
    call_r4(0x8c01a49cu, p);
    call_r4(0x8c035bb8u, p);
    call_r4(0x8c0360ceu, p);
    call_r4(0x8c036226u, p);
    call_r4(0x8c01a4ceu, p);

    if ((s32)rd32(cur + 0xcc) <= 0) {
        return;
    }
    if (rd32(0x8c0a76c4u) < rd32(cur + 0xd0)) {
        return;
    }
    wr32(cur + 0xd0, 0);
}
