#include "tc_rt.h"

void fn_8c03636a(s32 param_2)
{
    TcArgs args = {{0}, {0}};
    u32 guest = (u32)param_2;
    u32 r12;
    u32 r3;
    u32 flags;
    f32 fr0;
    f32 fr4;

    r12 = rd32(guest + 0x108);
    r3 = rd32(guest + 0x10c);

    /* mov r3,r4 ; add r3,r4 (r3 = 0x174) in the jsr delay slot */
    args.r[0] = r3 + 0x174;
    fr0 = tc_callf(0x8c01491e, &args);

    /* fmov fr0,fr4 is in the delay slot of bt/s, so it always runs */
    fr4 = fr0;
    flags = rd32(guest + 0x64);

    if ((flags & 0x20000) == 0) {
        args.r[0] = r12;
        args.r[1] = flags & 0x8000;
        args.fr[0] = fr4;
        (void)tc_call(0x8c03c960, &args);
    } else {
        args.r[0] = r12;
        args.r[1] = flags & 0x8000;
        args.fr[0] = fr4;
        (void)tc_call(0x8c03c9da, &args);
    }

    /* tail call: r4 = param_2, the pops run in the bra delay slot */
    args.r[0] = guest;
    (void)tc_call(0x8c0362ee, &args);
    return;
}
