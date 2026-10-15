#include "tc_rt.h"

/* The original pushes r13, r12 and PR to the stack and pops them before rts.
 * The stack pointer is not a parameter, so those saves and restores are not
 * reproduced here; r13 is just param_2 kept for the call. */
void fn_8c036830(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    f32 fr5;
    f32 fr4;

    if (param_1 == 10) {
        fr5 = rdf32(0x8c036890);
    } else if (param_1 == 11) {
        fr5 = rdf32(0x8c03688c);
    } else if (param_1 == 12) {
        fr5 = rdf32(0x8c036890);
    } else {
        return;
    }
    fr4 = rdf32(0x8c036894);
    args.r[0] = (u32)param_2 + 0x174u;
    args.r[1] = (u32)param_2;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    tc_call(0x8c0148d8u, &args);
}
