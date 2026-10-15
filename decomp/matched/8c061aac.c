#include "tc_rt.h"

void fn_8c061aac(u32 param_1, u32 param_2, u32 param_r6)
{
    TcArgs args = { { 0 } };

    /* sts.l PR,@-r15 and mov.l/lds PR = 8c061aa0 are not modelled: PR is not visible
       to C code, and the callee returns to the shared tail through tc_call's return. */

    /* mov r4,r7 ; bra 8c061a60 ; _mov r5,r4 : call 8c061a60, which returns to 8c061aa0 */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.r[2] = param_r6;
    args.r[3] = param_1;
    tc_call(0x8c061a60, &args);

    /* shared tail 8c061aa0: bsr 8c061abc ; _mov r7,r4 */
    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = param_r6;
    args.r[3] = param_1;
    tc_call(0x8c061abc, &args);

    /* 8c061aa4: lds.l @r15+,PR ; bra 8c061ad4 ; _mov r6,r4 : tail call, returns to caller */
    args.r[0] = param_r6;
    args.r[1] = param_2;
    args.r[2] = param_r6;
    args.r[3] = param_1;
    tc_call(0x8c061ad4, &args);
}
