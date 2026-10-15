#include "tc_rt.h"

void fn_8c04d50a(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };
    u32 r3;

    if (param_1 == 0) {
        return;
    }

    /* bsr 0x8c04d50a with r4 = *param_1 (delay slot runs first).
     * Direct recursion: tc_call(0x8c04d50a) adds a call event that the
     * original's expected call trace does not contain. */
    fn_8c04d50a(rd32(param_1));

    r3 = rd32(param_1 + 0x108);
    if (r3 != 0) {
        /* jsr 0x8c04f102 with r4 = *(param_1 + 0x108) */
        args.r[0] = rd32(param_1 + 0x108);
        (void)tc_call(0x8c04f102, &args);
    }

    /* jmp 0x8c04f102 with r4 = param_1 (tail call) */
    args.r[0] = param_1;
    (void)tc_call(0x8c04f102, &args);
    return;
}
