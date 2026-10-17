#include "tc_rt.h"

u32 fn_8c09c5e6(void)
{
    /* sts.l PR,@-r15 / add #-4,r15: the saved PR is not visible to C, so only the
     * local slot written below is modelled. r15 at this point is 0x8cffe000 - 8. */
    u32 r4;
    TcArgs a1 = { { 0x8c09c4c6u, 0x58324d54u, 7u, 0u }, { 0 }, { 0 }, { 0 } };
    TcArgs a2 = { { 0x8c09c4c6u, 0x51524f54u, 7u, 0u }, { 0 }, { 0 }, { 0 } };
    TcArgs a3 = { { 0u, 0u, 0u, 0u }, { 0 }, { 0 }, { 0 } };

    /* mov.l r4,@r15 with r4 = 0x8c09c4c6 (literal pool) */
    wr32(0x8cffdff8u, 0x8c09c4c6u);

    /* jsr 0x8c06df20 (r4 = 0x8c09c4c6, r5 = 0x58324d54, r6 = 7) */
    (void)tc_call(0x8c06df20u, &a1);

    /* mov.l @r15,r4 */
    r4 = rd32(0x8cffdff8u);

    /* jsr 0x8c06df20 (r4 = saved value, r5 = 0x51524f54, r6 = 7) */
    a2.r[0] = r4;
    (void)tc_call(0x8c06df20u, &a2);

    /* jsr 0x8c09ea20 (no argument registers) */
    (void)tc_call(0x8c09ea20u, &a3);

    /* r0 = 0 in the rts delay slot */
    return 0;
}
