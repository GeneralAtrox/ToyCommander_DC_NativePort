#include "tc_rt.h"

/* One call to an original callee: r4..r7 as the original has them, fr4..fr11 = 0.0f (fr4 is 0.0 there),
 * stack words from the frame at sp, the rlo words unused. */
static u32 call_args(u32 target, u32 a4, u32 a5, u32 a6, u32 a7, u32 sp)
{
    TcArgs a;
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = rd32(sp);
    a.s[1] = rd32(sp + 4u);
    a.s[2] = rd32(sp + 8u);
    a.s[3] = rd32(sp + 12u);
    a.s[4] = rd32(sp + 16u);
    a.s[5] = rd32(sp + 20u);
    a.s[6] = rd32(sp + 24u);
    a.s[7] = rd32(sp + 28u);
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    return tc_call(target, &a);
}

void fn_8c0721d8(u32 param_1, u32 param_2, u32 param_3)
{
    const u32 sp = 0x8cffdf4cu;
    const u32 r14 = sh4_r(14);
    f32 fr4 = 0.0f;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = param_1, r5 = param_2, r6 = param_3, r7 = 0u;
    u32 r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;

    /* prologue: frame setup and table pointers */
    r1 = 0u;
    r7 = r1;
    wr32(sp + 0x14u, r4);
    wr32(sp + 0x20u, r5);
    wr32(sp + 0x2cu, r6);
    r6 = sp + 0x38u;
    r4 = r6;
    r5 = r6;
    r4 = r4 + 8u;
    r2 = 0x8c0fc39cu;
    r3 = rd32(r2) + 4u;
    wr32(sp + 0x1cu, r3);
    wr32(sp + 0x34u, r1);
    wrf32(r5, fr4);
    r5 = r5 + 0x20u;
    wrf32(r4, fr4);
    r4 = r4 - 4u;
    wrf32(r4, fr4);
    r4 = r5;
    r4 = r4 + 8u;
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r5 = r6;
    r4 = r4 - 4u;
    wrf32(r4, fr4);
    r5 = r5 + 0x40u;
    r4 = r5;
    r4 = r4 + 8u;
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r3 = r6 + 0x20u;
    r2 = 0x8c0fc390u;
    r4 = r4 - 4u;
    wrf32(r4, fr4);
    r4 = r7;
    wr32(sp + 8u, r6);
    r4 = r4 >> 1;
    wr32(sp + 0xcu, r3);
    r3 = r3 + 0x20u;
    wr32(sp + 0x10u, r3);
    r3 = rd32(sp + 0x14u);
    r5 = rd32(r2);
    r1 = rd16(r3);
    r1 = r1 << 4;
    r1 = r1 + r5;
    r3 = r1;
    wr32(sp + 4u, r1);
    r6 = rd32(r3 + 0xcu);
    if ((s32)r6 >= 0) goto L_7225a;
    r4 = r4 | 4u;
L_7225a:
    wr32(sp + 0x28u, r4);
    r2 = rd32(sp + 0x14u) + 4u;
    wr32(sp + 0x14u, r2);
    r3 = rd16(r2) << 4;
    r5 = r5 + r3;
    wr32(sp + 0u, r5);
    r3 = r5;
    r5 = rd32(r3 + 0xcu);
    r4 = rd32(sp + 0x28u);
    r4 = r4 >> 1;
    if ((s32)r5 >= 0) goto L_7227e;
    r4 = r4 | 4u;
L_7227e:
    r3 = 1u;
    r5 = r4;
    wr32(sp + 0x18u, r5);
    wr32(sp + 0x24u, r3);
    r2 = rd32(sp + 0x20u) + 8u;
    wr32(sp + 0x20u, r2);
    r3 = rd32(sp + 0x2cu) - 2u;
    goto L_726dc;

    /* main loop body */
L_722b4:
    r2 = rd32(sp + 0x1cu) + 4u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x24u) ^ 1u;
    wr32(sp + 0x24u, r0);
    r3 = rd32(sp + 0x20u) + 8u;
    wr32(sp + 0x20u, r3);
    r1 = rd32(sp + 0x14u) + 4u;
    wr32(sp + 0x14u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 4u);
    wr32(sp + 4u, r2);
    r3 = rd16(r1) << 4;
    r1 = 0x8c0fc390u;
    r2 = rd32(r1);
    r3 = r3 + r2;
    wr32(sp + 0u, r3);
    r3 = rd32(sp + 0xcu);
    r4 = rd32(sp + 8u);
    wr32(sp + 8u, r3);
    wr32(sp + 0xcu, r4);
    r3 = rd32(sp + 0x34u);
    r3 = (u32)((s32)r3 >> 1);
    wr32(sp + 0x34u, r3);
    r4 = rd32(sp + 0x18u);
    r3 = rd32(sp + 0u);
    r5 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 >= 0) goto L_72300;
    r4 = r4 | 4u;
L_72300:
    r5 = r4;
    wr32(sp + 0x18u, r5);
    r0 = r5;
    if (r0 == 7u) goto L_726d8;
    r3 = rd32(sp + 0x18u);
    if (r3 == 0u) goto L_72330;
    /* state != 0 */
    r2 = 0x8c0fc3f8u;
    r5 = r10;
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0u);
    r3 = rd32(r2);
    r4 = rd32(sp + 0x24u);
    r0 = call_args(r3, r4, r5, r6, r7, sp);
    if (r0 == 0u) goto L_72346;
    goto L_726d8;

    /* state == 0 */
L_72330:
    r3 = 0x8c0fc3f0u;
    r5 = r10;
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0u);
    r2 = rd32(r3);
    r4 = rd32(sp + 0x24u);
    r0 = call_args(r2, r4, r5, r6, r7, sp);
    if (r0 == 0u) goto L_72346;
    goto L_726d8;

L_72346:
    r0 = rd32(sp + 0x34u);
    if ((r0 & 1u) != 0u) goto L_7237e;
    r6 = rd32(sp + 0x14u);
    r5 = rd32(sp + 0x20u);
    r6 = r6 - 8u;
    r2 = rd32(0x8c1127e4u);
    r0 = rd16(r6 + 2u);
    r5 = r5 - 0x10u;
    r6 = rd32(0x8c0fc394u);
    r4 = rd32(sp + 8u);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r4 + 0x18u;
    call_args(r2, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 8u);
    r0 = 0xfffffff8u;
    r3 = rd32(sp + 0x1cu);
    r5 = r5 + 0xcu;
    r4 = rd32(r3 + r0);
    call_args(0x8c055094u, r4, r5, r6, r7, sp);

L_7237e:
    r3 = rd32(sp + 0x34u);
    r4 = 2u;
    if ((r3 & r4) != 0u) goto L_723b4;
    r6 = rd32(sp + 0x14u);
    r5 = rd32(sp + 0x20u);
    r6 = r6 - 4u;
    r1 = rd32(0x8c1127e4u);
    r0 = rd16(r6 + 2u);
    r5 = r5 - 8u;
    r6 = rd32(0x8c0fc394u);
    r4 = rd32(sp + 0xcu);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r4 + 0x18u;
    call_args(r1, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r0 = 0xfffffffcu;
    r3 = rd32(sp + 0x1cu);
    r5 = r5 + 0xcu;
    r4 = rd32(r3 + r0);
    call_args(0x8c055094u, r4, r5, r6, r7, sp);

L_723b4:
    r4 = 3u;
    wr32(sp + 0x34u, r4);
    r0 = rd32(sp + 0x18u) & r4;
    if (r0 == 0u) goto L_723d0;
    if (r0 == 1u) goto L_724b6;
    if (r0 == 2u) goto L_724ec;
    goto L_724fe;

    /* state & 3 == 0 */
L_723d0:
    r4 = r10;
    r5 = rd32(sp + 8u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    r2 = rd32(sp + 0x18u);
    if (r2 != 0u) goto L_724fe;

L_723ea:
    r6 = rd32(sp + 0x14u);
    r13 = rd32(sp + 8u);
    r0 = rd16(r6 + 2u);
    r6 = rd32(0x8c0fc394u);
    r4 = r13;
    r5 = rd32(sp + 0x20u);
    r3 = r0;
    r0 = r0 << 1;
    r0 = r0 + r3;
    r2 = rd32(0x8c1127e4u);
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r13 + 0x18u;
    call_args(r2, r4, r5, r6, r7, sp);
    r4 = rd32(sp + 0x1cu);
    r5 = r13;
    r5 = r5 + 0xcu;
    r4 = rd32(r4);
    call_args(0x8c055094u, r4, r5, r6, r7, sp);
    r5 = r13;
    r4 = rd32(sp + 0u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    r2 = rd32(sp + 0x2cu) - 1u;
    wr32(sp + 0x2cu, r2);
    if (r2 == 0u) goto L_72650;

    /* L7242a: advance the walk */
    r2 = rd32(sp + 0x1cu) + 4u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x24u) ^ 1u;
    wr32(sp + 0x24u, r0);
    r3 = rd32(sp + 0x20u) + 8u;
    wr32(sp + 0x20u, r3);
    r1 = rd32(sp + 0x14u) + 4u;
    wr32(sp + 0x14u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 4u);
    wr32(sp + 4u, r2);
    r3 = rd16(r1) << 4;
    r2 = rd32(0x8c0fc390u);
    r3 = r3 + r2;
    wr32(sp + 0u, r3);
    r3 = rd32(sp + 0xcu);
    r4 = rd32(sp + 8u);
    wr32(sp + 8u, r3);
    wr32(sp + 0xcu, r4);
    r3 = rd32(sp + 0u);
    r4 = rd32(sp + 0x18u);
    r5 = rd32(r3 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 >= 0) goto L_72470;
    r4 = r4 | 4u;
L_72470:
    r5 = r4;
    r3 = r5;
    wr32(sp + 0x18u, r5);
    if (r3 != 0u) goto L_72496;
    /* r3 == 0 */
    r3 = 0x8c0fc3f0u;
    r5 = r10;
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0u);
    r2 = rd32(r3);
    r4 = rd32(sp + 0x24u);
    r0 = call_args(r2, r4, r5, r6, r7, sp);
    if (r0 == 0u) goto L_723ea;
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_726d8;

L_72496:
    r2 = 0x8c0fc3f8u;
    r5 = r10;
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0u);
    r3 = rd32(r2);
    r4 = rd32(sp + 0x24u);
    r0 = call_args(r3, r4, r5, r6, r7, sp);
    if (r0 == 0u) goto L_724fe;
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_726d8;

    /* state & 3 == 1 */
L_724b6:
    r5 = rd32(sp + 8u);
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0xcu);
    r4 = r10;
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r4 = rd32(sp + 4u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    goto L_724fe;

    /* state & 3 == 2 */
L_724ec:
    r5 = rd32(sp + 8u);
    r4 = r10;
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r6 = r10;
    r7 = rd32(sp + 8u);
    r4 = rd32(sp + 4u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);

    /* common tail: emit the pending pieces */
L_724fe:
    r2 = 1u;
    wr32(sp + 0x28u, r2);
    r6 = rd32(sp + 0x14u);
    r5 = rd32(sp + 0x20u);
    r0 = rd16(r6 + 2u);
    r6 = rd32(0x8c0fc394u);
    r4 = rd32(sp + 0x10u);
    r2 = r0;
    r0 = r0 << 1;
    r0 = r0 + r2;
    r11 = rd32(sp + 0x18u);
    r3 = rd32(0x8c1127e4u);
    r0 = r0 << 2;
    r6 = r6 + r0;
    r4 = r4 + 0x18u;
    call_args(r3, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0x10u);
    r4 = rd32(sp + 0x1cu);
    r5 = r5 + 0xcu;
    r4 = rd32(r4);
    call_args(0x8c055094u, r4, r5, r6, r7, sp);
    r4 = rd32(sp + 0x2cu) - 1u;
    if (r4 == 0u) goto L_72598;

    /* r4 != 0 */
    r4 = rd32(sp + 0x14u);
    r4 = rd16(r4 + 4u);
    r3 = rd32(0x8c0fc390u);
    r4 = r4 << 4;
    r4 = r4 + r3;
    wr32(sp + 0x30u, r4);
    r5 = rd32(sp + 0x30u);
    r4 = rd32(sp + 0x18u);
    r5 = rd32(r5 + 0xcu);
    r4 = r4 >> 1;
    if ((s32)r5 >= 0) goto L_72556;
    r4 = r4 | 4u;
L_72556:
    r5 = r4;
    wr32(sp + 0x18u, r5);
    r0 = r5;
    if (r0 == 7u) goto L_72598;

    /* L72562 */
    r0 = rd32(sp + 0x24u) ^ 1u;
    r3 = rd32(sp + 0x18u);
    r4 = r0;
    if (r3 == 0u) goto L_72584;
    r2 = 0x8c0fc3f8u;
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x30u);
    r3 = rd32(r2);
    r5 = rd32(sp + 4u);
    r0 = call_args(r3, r4, r5, r6, r7, sp);
    if (r0 != 0u) goto L_72598;
    r2 = 0u;
    wr32(sp + 0x28u, r2);
    goto L_72598;

L_72584:
    r3 = 0x8c0fc3f0u;
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x30u);
    r1 = rd32(r3);
    r5 = rd32(sp + 4u);
    r0 = call_args(r1, r4, r5, r6, r7, sp);
    if (r0 != 0u) goto L_72598;
    r2 = 0u;
    wr32(sp + 0x28u, r2);

L_72598:
    r13 = 0x8c075850u;
    r12 = rd32(sp + 0x28u);
    r0 = r11;
    if (r0 == 2u) goto L_725d4;
    if (r0 == 3u) goto L_725f4;
    if (r0 == 4u) goto L_72618;
    if (r0 == 5u) goto L_7262c;
    if (r0 == 6u) goto L_7263a;

    /* default: state 0, 1 or 7 */
    r5 = rd32(sp + 8u);
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x10u);
    r4 = r10;
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r2 = rd32(sp + 0x28u);
    if (r2 != 0u) goto L_725c8;
    call_args(0x8c075850u, r4, r5, r6, r7, sp);

L_725c8:
    r5 = rd32(sp + 0x10u);
    r4 = rd32(sp + 0u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    goto L_72646;

    /* state 2 */
L_725d4:
    r5 = rd32(sp + 0x10u);
    r4 = rd32(sp + 0u);
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r6 = rd32(sp + 0u);
    r7 = rd32(sp + 0x10u);
    r4 = rd32(sp + 4u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r2 = rd32(sp + 0x28u);
    if (r2 != 0u) goto L_72646;
    call_args(0x8c075850u, r4, r5, r6, r7, sp);
    goto L_72646;

    /* state 3 */
L_725f4:
    r13 = rd32(sp + 0u);
    r11 = rd32(sp + 0x10u);
    r5 = rd32(sp + 8u);
    r6 = r13;
    r7 = r11;
    r4 = r10;
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r5 = rd32(sp + 0xcu);
    r6 = r13;
    r7 = r11;
    r4 = rd32(sp + 4u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r5 = r11;
    r4 = r13;
    call_args(0x8c0757c8u, r4, r5, r6, r7, sp);
    goto L_72646;

    /* state 4 */
L_72618:
    r5 = rd32(sp + 0x10u);
    r6 = r10;
    r7 = rd32(sp + 8u);
    r4 = rd32(sp + 0u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r2 = rd32(sp + 0x28u);
    if (r2 != 0u) goto L_7262c;
    call_args(0x8c075850u, r4, r5, r6, r7, sp);

    /* state 5 */
L_7262c:
    r5 = rd32(sp + 0x10u);
    r6 = rd32(sp + 4u);
    r7 = rd32(sp + 0xcu);
    r4 = rd32(sp + 0u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    goto L_72646;

    /* state 6 */
L_7263a:
    r5 = rd32(sp + 0x10u);
    r6 = r10;
    r7 = rd32(sp + 8u);
    r4 = rd32(sp + 0u);
    call_args(0x8c072148u, r4, r5, r6, r7, sp);
    r12 = 1u;

L_72646:
    r3 = rd32(sp + 0x2cu) - 1u;
    wr32(sp + 0x2cu, r3);
    if (r3 != 0u) goto L_7265e;

L_72650:
    wr32(r14 - 0x40u, 0xf0000000u);
    goto L_726e8;

L_7265e:
    r2 = rd32(sp + 0x1cu);
    r2 = r2 + 4u;
    wr32(sp + 0x1cu, r2);
    r0 = rd32(sp + 0x24u) ^ 1u;
    wr32(sp + 0x24u, r0);
    r3 = rd32(sp + 0x20u) + 8u;
    wr32(sp + 0x20u, r3);
    r1 = rd32(sp + 0x14u) + 4u;
    wr32(sp + 0x14u, r1);
    r2 = rd32(sp + 0u);
    r10 = rd32(sp + 4u);
    wr32(sp + 4u, r2);
    r2 = rd32(sp + 0x30u);
    wr32(sp + 0u, r2);
    r2 = rd32(sp + 0xcu);
    r4 = rd32(sp + 8u);
    wr32(sp + 8u, r2);
    r2 = rd32(sp + 0x10u);
    wr32(sp + 0xcu, r2);
    wr32(sp + 0x10u, r4);
    if (r12 == 0u) goto L_726ae;

    /* r12 != 0 */
    r0 = 0xf0000000u;
    wr32(r14 - 0x40u, r0);
    r3 = rd32(sp + 0x28u);
    if (r3 != 0u) goto L_726d8;
    r0 = rd32(sp + 0x18u);
    if (r0 == 7u) goto L_726d8;
    goto L_724fe;

L_726ae:
    r3 = rd32(sp + 0x18u);
    if (r3 != 0u) goto L_724fe;
    goto L_723ea;

    /* loop control */
L_726d8:
    r3 = rd32(sp + 0x2cu) - 1u;
L_726dc:
    r2 = r3;
    wr32(sp + 0x2cu, r3);
    if ((s32)r2 > 0) goto L_722b4;
    goto L_726e8;

L_726e8:
    r1 = rd32(sp + 0x1cu) + 4u;
    wr32(0x8c0fc39cu, r1);
    return;
}
