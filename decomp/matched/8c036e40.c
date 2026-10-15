#include "tc_rt.h"

void fn_8c036e40(u32 param_1, f32 param_fr8)
{
    TcArgs args = {0};

    /* bsr 0x8c036cf0, delay slot: mov #1,r5 (r4 = param_1, fr8 = param_fr8) */
    args.r[0] = param_1;
    args.r[1] = 1;
    args.fr[4] = param_fr8;
    tc_call(0x8c036cf0, &args);

    /* bsr 0x8c036226, delay slot: mov r13,r4 */
    {
        TcArgs args2 = {0};

        args2.r[0] = param_1;
        tc_call(0x8c036226, &args2);
    }

    /* bra 0x8c036d64 (tail call), r4 = r13, r5 = 1 */
    {
        TcArgs args3 = {0};

        args3.r[0] = param_1;
        args3.r[1] = 1;
        tc_call(0x8c036d64, &args3);
    }
}
