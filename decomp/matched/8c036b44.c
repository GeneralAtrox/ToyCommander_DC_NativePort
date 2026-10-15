#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs args = {0};

    args.r[0] = r4;
    return tc_call(target, &args);
}

void fn_8c036b44(s32 param_1, s32 param_2, f32 param_fr8)
{
    TcArgs args = {0};
    TcArgs args_pair = {0};
    u32 sp;
    u32 r5;

    /* r15 after the prologue: 0x8cffe000 - 16. param_2 is stored at @r15. */
    sp = 0x8cffdff0u;
    wr32(sp, (u32)param_2);

    if (call_r4(0x8c03625eu, (u32)param_1) == 0) {
        return;
    }
    if (rd32(sp) != 0) {
        call_r4(0x8c035824u, (u32)param_1);
    }
    sh4_set_r(14, sh4_r(14));
    call_r4(0x8c035bb8u, (u32)param_1);
    call_r4(0x8c0360ceu, (u32)param_1);
    call_r4(0x8c0361c8u, (u32)param_1);
    call_r4(0x8c01072cu, (u32)param_1);
    call_r4(0x8c01a49cu, (u32)param_1);

    args.r[0] = (u32)param_1;
    args.fr[4] = param_fr8;
    (void)tc_call(0x8c03a2f6u, &args);

    call_r4(0x8c03a134u, (u32)param_1);

    r5 = rd32((u32)param_1 + 100u) & 0x20000u;
    args_pair.r[0] = (u32)param_1;
    args_pair.r[1] = r5;
    (void)tc_call(0x8c03ca1au, &args_pair);

    call_r4(0x8c039eb0u, (u32)param_1);

    /* tail call: jmp @r2 with r4 = param_1 */
    (void)call_r4(0x8c046402u, (u32)param_1);
}
