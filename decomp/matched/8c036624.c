#include "tc_rt.h"

void fn_8c036624(u32 param_1, f32 param_fr8)
{
    TcArgs args = {0};
    TcArgs args2 = {0};

    /* sts.l PR,@-r15: PR is not visible to C code, so its stack slot is not modelled. */

    /* mov.l r4,@-r15: r15 is 0x8cffdffc here, so the slot is 0x8cffdff8. */
    wr32(0x8cffdff8, param_1);

    /* jsr @r3 (0x8c03a2f6): r4 = param_1, fr8 = param_fr8 */
    args.r[0] = param_1;
    args.fr[4] = param_fr8;
    (void)tc_call(0x8c03a2f6, &args);

    /* mov.l @r15,r4 ; add #4,r15 ; lds.l @r15+,PR (PR not modelled) */
    args2.r[0] = rd32(0x8cffdff8);

    /* jmp @r3 (0x8c03a134): tail call, void result */
    (void)tc_call(0x8c03a134, &args2);
    return;
}
