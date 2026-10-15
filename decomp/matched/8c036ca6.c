#include "tc_rt.h"

void fn_8c036ca6(u32 param_1, f32 param_fr8)
{
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};

    /* mov.l r13,@-r15: r13 (entry value) is saved at 0x8cffdffc; r13 is restored before the tail call */
    wr32(0x8cffdffc, sh4_r(13));
    /* sts.l PR,@-r15 (0x8cffdff8): the return address is not visible to this code, so that slot is not written */

    /* bsr 0x8c036b44, delay slot: mov #1,r5 (r4 and fr8 unchanged) */
    a1.r[0] = param_1;
    a1.r[1] = 1;
    a1.fr[4] = param_fr8;
    tc_call(0x8c036b44, &a1);

    /* bsr 0x8c036226, delay slot: mov r13,r4 (r13 == param_1) */
    a2.r[0] = param_1;
    tc_call(0x8c036226, &a2);

    /* lds.l @r15+,PR; mov r13,r4; mov #1,r5; bra 0x8c036bf0, delay slot: mov.l @r15+,r13 */
    a3.r[0] = param_1;
    a3.r[1] = 1;
    tc_call(0x8c036bf0, &a3);
}
