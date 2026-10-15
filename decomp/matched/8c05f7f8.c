#include "tc_rt.h"

u32 fn_8c05f7f8(u32 param_1, u32 param_2)
{
    TcArgs a = {0};
    u32 sp = 0x8cffe000u - 28u;   /* after the seven pushes */
    u32 p4, p5, ret;
    f32 fr4, fr5;
    u32 i;

    wr32(0x8cffe000u - 4u, sh4_r(13));   /* mov.l r13,@-r15 */
    wr32(0x8cffe000u - 8u, sh4_r(12));   /* mov.l r12,@-r15 */
    wr32(0x8cffe000u - 12u, sh4_r(11));  /* mov.l r11,@-r15 */
    wr32(0x8cffe000u - 16u, sh4_r(10));  /* mov.l r10,@-r15 */
    wr32(0x8cffe000u - 20u, sh4_r(9));   /* mov.l r9,@-r15 */
    wr32(0x8cffe000u - 24u, sh4_r(8));   /* mov.l r8,@-r15 */
    sp -= 152u;                          /* mov.w #-152 ; add r0,r15 */

    p4 = rd32(param_2) + 4u;   /* r11 = *param_2 + 4 */
    p5 = rd32(param_1) + 4u;   /* r13 = *param_1 + 4 */

    a.r[0] = sp + 0x10u;
    a.r[1] = p5;
    a.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 4u;
    a.r[1] = p4;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d566u, &a);

    fr4 = rdf32(p5 + 0xcu);
    fr5 = rdf32(p4 + 0xcu);
    a.r[0] = sp + 0x10u;
    a.r[1] = sp + 4u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    ret = tc_call(0x8c07eadcu, &a);
    if (ret == 0u) {
        return 0u;
    }

    a.r[0] = sp + 0x10u;
    a.r[1] = p5 + 0x10u;
    a.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 4u;
    a.r[1] = p5 + 0x1cu;
    a.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &a);

    a.r[0] = sp + 0x1cu;
    a.r[1] = p4 + 0x10u;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d7b8u, &a);

    /* push r2 (= sp+4) and store r3 (= p5+0x28) at @(4,r15) */
    wr32(sp - 4u, sp + 4u);
    wr32(sp, p5 + 0x28u);
    fr4 = rdf32(p5 + 0x28u);
    fr5 = rdf32(p5 + 0x2cu);

    /* r15 is now sp-4 at the call */
    a.r[0] = (sp - 4u) + 128u;
    a.r[1] = (sp - 4u) + 0x20u;
    a.r[2] = p4 + 0x70u;
    a.r[3] = (sp - 4u) + 0x14u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp - 4u + 4u * i);
    }
    ret = tc_call(0x8c080098u, &a);

    return (ret != 0u) ? 1u : 0u;
}
