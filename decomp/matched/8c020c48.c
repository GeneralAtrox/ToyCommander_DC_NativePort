#include "tc_rt.h"

void fn_8c020c48(s32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = {0};
    s32 iVar1;

    /* tst r4,r4 / bt/s: nothing to do when r4 == 0 */
    if (param_r4 == 0) {
        return;
    }
    /* fcmp/gt fr3,fr2 / bf: continue only when fr4 > 0.0 (false for NaN) */
    if (!(param_fr4 > 0.0f)) {
        return;
    }

    /* jsr @r2 -> 0x8c018bd0 with r4 = param_r4 (r5 = param_r5 at the call site) */
    args.r[0] = (u32)param_r4;
    args.r[1] = param_r5;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    iVar1 = (s32)tc_call(0x8c018bd0u, &args);

    /* jmp @r3 -> 0x8c0475c0 (tail call): r4 = 0, r5 = r0 + 0x24, r6 = param_r5, fr4/fr5 unchanged */
    args.r[0] = 0;
    args.r[1] = (u32)iVar1 + 0x24u;
    args.r[2] = param_r5;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    (void)tc_call(0x8c0475c0u, &args);
}
