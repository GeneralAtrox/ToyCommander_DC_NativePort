#include "tc_rt.h"

void fn_8c01592a(u32 param_2, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};

    /* mov r4,r5 */
    args.r[1] = param_2;
    /* mova 0x8c015a7c,r0; fmov.s @r0,fr6 */
    args.fr[2] = rdf32(0x8c015a7c);
    /* mov.l 0x8c015a84,r4 (= 0x8c0c6c0c) */
    args.r[0] = 0x8c0c6c0c;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    /* bra 0x8c0156f8 (tail call); the push/pop of r4 on the stack cancels out in the delay slot */
    tc_call(0x8c0156f8, &args);
}
