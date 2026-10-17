#include "tc_rt.h"

void fn_8c097160(void)
{
    TcArgs args = {0};
    u32 r2;
    u32 r3;

    /* sts.l PR,@-r15: the saved PR slot below the entry stack pointer */
    wr32(0x8cffdffcu, 0u);

    /* mov #0,r3; mov.l r3,@r2 (0x8c11546c); mov.l r3,@r1 (0x8c115470) */
    r3 = 0u;
    wr32(0x8c11546cu, r3);
    wr32(0x8c115470u, r3);

    /* jsr @r2 (0x8c0b30ea) with delay slot mov r3,r5 */
    args.r[1] = r3;
    (void)tc_call(0x8c0b30eau, &args);

    /* lds.l @r15+,PR: no memory write */

    /* mov.l 0x8c114c6b,r2; mov #-0x20,r3; and r3,r2 */
    r2 = 0x8c114c6bu;
    r3 = 0xffffffe0u;
    r2 = r2 & r3;

    /* rts; delay slot: mov.l r2,@r1 (0x8c0b0224) */
    wr32(0x8c0b0224u, r2);
}
