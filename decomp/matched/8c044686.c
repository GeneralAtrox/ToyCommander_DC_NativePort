#include "tc_rt.h"

void fn_8c044686(u32 param_1, s32 param_2)
{
    u32 p = (u32)param_2;
    TcArgs args = {0};
    u32 target;

    /* Compare the six words at param_1 with the words at param_2+8 .. param_2+28. */
    if (rd32(param_1) == rd32(p + 0x8) &&
        rd32(param_1 + 0x4) == rd32(p + 0xc) &&
        rd32(param_1 + 0x8) == rd32(p + 0x10) &&
        rd32(param_1 + 0xc) == rd32(p + 0x14) &&
        rd32(param_1 + 0x10) == rd32(p + 0x18) &&
        rd32(param_1 + 0x14) == rd32(p + 0x1c)) {
        return;
    }

    /* jsr @(0x58,param_2) with r4 = param_2 */
    target = rd32(p + 0x58);
    args.r[0] = p;
    args.r[1] = p;
    (void)tc_call(target, &args);

    /* jmp @(0x54,param_2) with r4 = param_1, r5 = param_2 */
    target = rd32(p + 0x54);
    args.r[0] = param_1;
    args.r[1] = p;
    (void)tc_call(target, &args);
}
