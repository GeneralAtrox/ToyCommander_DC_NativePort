#include "tc_rt.h"

void fn_8c015912(u32 param_2, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};
    f32 fr6;

    /* mova 0x8c015a7c,r0 ; fmov.s @r0,fr6 */
    fr6 = rdf32(0x8c015a7c);

    /* mov.l r4,@-r15 ; the add #4,r15 in the delay slot of bra pops it again.
     * The stack pointer is not an input here, so the transient spill is not modelled. */

    /* mov.l 0x8c015a80,r4 (= 0x8c0c6c4c) ; mov r4,r5 happens before this, so r5 = param_2 */
    args.r[0] = 0x8c0c6c4c;
    args.r[1] = param_2;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = fr6;

    /* bra 0x8c015644 : tail call, return value discarded by a void function */
    (void)tc_call(0x8c015644, &args);
}
