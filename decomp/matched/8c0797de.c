#include "tc_rt.h"

void fn_8c0797de(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    u32 sp;
    u32 r0;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;

    /* sts.l PR,@-r15 (PR is not observable here); add #-0x10,r15 */
    sp = 0x8cffdfecu;
    /* mov.l r4..r7,@(0..0xc,r15) */
    wr32(sp + 0x0u, param_1);
    wr32(sp + 0x4u, param_2);
    wr32(sp + 0x8u, param_3);
    wr32(sp + 0xcu, param_4);
    /* mov.l @(0x18,r15),r3 : stack argument param_6 */
    r3 = param_6;
    /* mov.l r3,@-r15 */
    sp -= 4u;
    wr32(sp, r3);
    /* mov.l @(0x8,r15),r5 ; mov.l @(0x4,r15),r4 (delay slot) */
    r5 = rd32(sp + 0x8u);
    r4 = rd32(sp + 0x4u);
    /* registers r6 and r7 still hold their entry values at this call */
    r6 = param_3;
    r7 = param_4;
    /* jsr @r3 : call 0x8c077098 */
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = rd32(sp);
    r0 = tc_call(0x8c077098u, &args);

    /* mov.l @(0x10,r15),r6 ; mov r0,r4 ; mov.l @(0xc,r15),r5 */
    r6 = rd32(sp + 0x10u);
    r4 = r0;
    r5 = rd32(sp + 0xcu);
    /* bsr 0x8c079768 ; mov.l @(0x18,r15),r7 (delay slot): stack argument param_5 */
    r7 = param_5;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = rd32(sp);
    (void)tc_call(0x8c079768u, &args);

    /* add #0x14,r15 ; lds.l @r15+,PR ; rts ; nop (not modelled) */
    sp += 0x14u;
}
