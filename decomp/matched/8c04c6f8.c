#include "tc_rt.h"

u32 fn_8c04c6f8(u32 param_1)
{
    TcArgs a_f47a = {0};
    TcArgs a_d260 = {0};
    TcArgs a_7e88 = {0};
    TcArgs a_d3da = {0};
    TcArgs a_f4d0 = {0};
    u32 sp;

    sp = 0x8cffe000u;
    sp = sp - 4u;                    /* sts.l PR,@-r15 */
    sp = sp + 0xfffffdacu;           /* mov.w 0x8c04c748,r0 ; add r0,r15 */
    wr32(sp, param_1);               /* mov.l r4,@r15 (jsr delay slot) */
    tc_call(0x8c04f47a, &a_f47a);

    wr32(0x8c0df1f4u, 0u);

    a_d260.r[0] = sp + 4u;
    a_d260.r[1] = 0x8c04c6e4u;
    a_d260.r[2] = 0x8c06dc28u;
    tc_call(0x8c06d260u, &a_d260);

    a_7e88.rlo[0] = sp + 0xc0u;
    a_7e88.rlo[1] = rd32(sp);
    tc_call(0x8c067e88u, &a_7e88);

    wr32(sp + 480u, 0x00100000u);
    wr32(sp + 536u, 6u);

    a_d3da.r[0] = sp + 4u;
    tc_call(0x8c06d3dau, &a_d3da);

    tc_call(0x8c04f4d0u, &a_f4d0);

    return rd32(0x8c0df1f4u);
}
