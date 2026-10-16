#include "tc_rt.h"

/* Original: sts.l PR,@-r15; mov.l 0x8c061ab8,r0; lds r0,PR (PR = 8c061aa0); mov r4,r7; bra 0x8c061a60; mov r5,r4.
 * 8c061a60 returns to 8c061aa0, the shared tail: bsr 0x8c061abc; mov r7,r4; lds.l @r15+,PR; bra 0x8c061ad4; mov r6,r4.
 * So the function calls 8c061a60, 8c061abc and 8c061ad4 in turn, with r4 = its entry r5, r4 and r6 (three angles:
 * each callee loads a rotation matrix through 8c061630). No callee writes r6, so the entry r6 reaches the last call
 * (param_r6: the callee summaries see it; the ABI view, where a call clobbers r6, did not). */
void fn_8c061aac(u32 param_1, u32 param_2, u32 param_r6)
{
    TcArgs args = {0};

    args.r[0] = param_2;
    (void)tc_call(0x8c061a60u, &args);
    args.r[0] = param_1;
    (void)tc_call(0x8c061abcu, &args);
    args.r[0] = param_r6;
    (void)tc_call(0x8c061ad4u, &args);
}
