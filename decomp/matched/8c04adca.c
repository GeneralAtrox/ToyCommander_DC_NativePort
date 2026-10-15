#include "tc_rt.h"

s32 fn_8c04adca(s32 param_1, u32 param_r4)
{
    TcArgs args = {{0}, {0}};
    u32 r0;
    s32 clamped;

    /* bsr 0x8c04acc0: r4 = param_r4, r5 = param_1 (mov r5,r13 is in the delay slot) */
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    r0 = tc_call(0x8c04acc0u, &args);

    if (r0 == 0xFFFFFFFFu) {
        return -1;
    }

    /* clamp param_1 to the range 0..127 */
    clamped = param_1;
    if (clamped < 0) {
        clamped = 0;
    } else if (clamped > 0x7f) {
        clamped = 0x7f;
    }

    /* jsr @r2 (0x8c04a758): r4 = r0 from the first call, r5 = clamped value */
    args.r[0] = r0;
    args.r[1] = (u32)clamped;
    (void)tc_call(0x8c04a758u, &args);

    return clamped;
}
