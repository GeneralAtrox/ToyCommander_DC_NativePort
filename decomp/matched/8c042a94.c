#include "tc_rt.h"

void fn_8c042a94(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* r15 after the prologue (sts.l PR,@-r15; add #-0x64,r15). */
    u32 sp = 0x8cffdf98u;
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0 } };
    s32 v;
    f32 fr2;
    f32 fr3;
    s32 n4;
    s32 n5;
    s32 n6;

    wr32(sp + 0x18u, param_2);
    wr32(sp + 0x10u, param_3);
    wr32(sp + 0x14u, param_4);
    wrf32(sp + 0x08u, param_1);

    /* jsr 8c062e1e: r4 = sp+0x40, r5 = [sp+0x10] */
    a.r[0] = sp + 0x40u;
    a.r[1] = rd32(sp + 0x10u);
    a.r[2] = param_4;
    tc_call(0x8c062e1e, &a);

    /* jsr 8c06161c: r4 = sp+0x1c, r5 = [sp+0x14], r6 = sp+0x40 */
    a.r[0] = sp + 0x1cu;
    a.r[1] = rd32(sp + 0x14u);
    a.r[2] = sp + 0x40u;
    tc_call(0x8c06161c, &a);

    /* jsr 8c0624fa: r4 = sp+0x1c, r5 = sp+0xc, r6 = sp, r7 = sp+4 */
    a.r[0] = sp + 0x1cu;
    a.r[1] = sp + 0x0cu;
    a.r[2] = sp;
    a.r[3] = sp + 0x04u;
    tc_call(0x8c0624fa, &a);

    /* [sp] wrapped into the range -32768..32768 */
    v = (s32)rd32(sp);
    if (v > 32768) {
        wr32(sp, rd32(sp) - 0x10000u);
    } else if (v < -32768) {
        wr32(sp, rd32(sp) + 0x10000u);
    }

    /* [sp+4] wrapped the same way */
    v = (s32)rd32(sp + 0x04u);
    if (v > 32768) {
        wr32(sp + 0x04u, rd32(sp + 0x04u) - 0x10000u);
    } else if (v < -32768) {
        wr32(sp + 0x04u, rd32(sp + 0x04u) + 0x10000u);
    }

    fr2 = rdf32(sp + 0x08u);

    /* [sp] * fr2 -> r6 */
    fr3 = (f32)(s32)rd32(sp);
    fr3 = fr3 * fr2;
    n6 = sh4_ftrc(fr3);

    /* [sp+0xc] * fr2 -> r5 */
    fr3 = (f32)(s32)rd32(sp + 0x0cu);
    fr3 = fr3 * fr2;
    n5 = sh4_ftrc(fr3);

    /* [sp+4] * fr2 -> r4 */
    fr3 = (f32)(s32)rd32(sp + 0x04u);
    fr3 = fr3 * fr2;
    n4 = sh4_ftrc(fr3);

    /* jsr 8c061aac: r4 = n4, r5 = n5, r6 = n6 */
    a.r[0] = (u32)n4;
    a.r[1] = (u32)n5;
    a.r[2] = (u32)n6;
    tc_call(0x8c061aac, &a);

    /* jsr 8c061664: r4 = [sp+0x10] */
    a.r[0] = rd32(sp + 0x10u);
    tc_call(0x8c061664, &a);

    /* jsr 8c06141c: r4 = [sp+0x18] */
    a.r[0] = rd32(sp + 0x18u);
    tc_call(0x8c06141c, &a);
}
