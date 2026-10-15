#include "tc_rt.h"

u32 fn_8c01e86a(u32 param_1)
{
    TcArgs args = {{0}};
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 is not reproduced: PR is not readable through tc_rt.h. */
    /* add #-0x8,r15: frame base is 0x8cffdff4. */
    wr32(0x8cffdff4, param_1);          /* mov.l r4,@r15 */

    args.r[0] = param_1;                /* r4 = param_1 */
    first = tc_call(0x8c01ca2c, &args);

    wr32(0x8cffdff8, first);            /* mov.l r0,@(0x4,r15) */

    args.r[0] = rd32(0x8cffdff4);       /* mov.l @r15,r4 */
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8);       /* mov.l @(0x4,r15),r4 */
    args.r[1] = second;                 /* mov r0,r5 */
    (void)tc_call(0x8c021896, &args);

    return 0;                           /* mov #0x0,r0 in rts delay slot */
}
