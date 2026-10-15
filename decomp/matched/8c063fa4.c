#include "tc_rt.h"

u32 fn_8c063fa4(u32 param_1, u32 param_r5)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 sp;

    sp = 0x8cffe000u;                       /* r15 on entry */
    wr32(sp - 4u, 0u);                      /* sts.l PR,@-r15 (PR value not available) */
    sp = sp - 0x14u - 4u;                   /* add #-0x14,r15 */
    wr32(sp, param_1);                      /* mov.l r4,@r15 */

    args.r[0] = sp + 4u;                    /* mov r15,r4 ; add #4,r4 (delay slot) */
    args.r[1] = param_r5;
    (void)tc_call(0x8c063a0c, &args);       /* bsr 0x8c063a0c */

    args.r[0] = rd32(sp);                   /* mov.l @r15,r4 (delay slot) */
    args.r[1] = sp + 4u;                    /* mov r15,r5 ; add #4,r5 */
    (void)tc_call(0x8c063e9e, &args);       /* bsr 0x8c063e9e */

    return rd32(sp);                        /* mov.l @r15,r0 */
}
