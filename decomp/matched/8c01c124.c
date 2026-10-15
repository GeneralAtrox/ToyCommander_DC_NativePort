#include "tc_rt.h"

s32 fn_8c01c124(u32 param_1)
{
    u32 sp;
    u32 r1;
    u32 r2;
    u32 r3;
    s32 r0;

    /* add #-0x4,r15 */
    sp = 0x8cffe000u - 4u;

    /* mov.l @r4,r2; add #0x1,r2; and r3(-2),r2 */
    r2 = rd32(param_1);
    r2 = r2 + 1u;
    r2 = r2 & 0xfffffffeu;

    /* mov r2,r1; mov r1,r3 */
    r1 = r2;
    r3 = r1;

    /* mov.l r2,@r15; mov.l r2,@r4 */
    wr32(sp, r2);
    wr32(param_1, r2);

    /* mov.w @r3,r2; mov.w r2,@r15 */
    r2 = rd16(r3);
    wr16(sp, (u16)r2);

    /* mov.l @r4,r3; add #0x2,r3; mov.l r3,@r4 */
    r3 = rd32(param_1);
    r3 = r3 + 2u;
    wr32(param_1, r3);

    /* mov.w @r15,r0 (sign-extends); rts; add #0x4,r15 */
    r0 = (s32)(s16)rd16(sp);
    return r0;
}
