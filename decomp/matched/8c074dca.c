#include "tc_rt.h"

void fn_8c074dca(u32 param_1, u32 param_2, u32 param_3, u32 param_r4)
{
    /* sts.l PR,@-r15 : PR (entry value, not visible to us) stored at r15-4 */
    u32 sp_pr = 0x8cffe000u - 4u;
    wr32(sp_pr, 0u);

    /* add #-0x10,r15 */
    u32 sp = sp_pr - 16u;

    /* fmov fr4/fr5/fr6 @(4/8/12,r15): 32-bit stores of the register bits */
    wr32(sp + 4u, param_1);
    wr32(sp + 8u, param_2);
    wr32(sp + 12u, param_3);

    /* bsr 0x8c074c0c with r5 = r15 (delay slot) */
    {
        f32 f4 = rdf32(sp + 4u);
        f32 f5 = rdf32(sp + 8u);
        f32 f6 = rdf32(sp + 12u);
        TcArgs a = {
            {param_r4, sp, 0u, 0u},
            {f4, f5, f6, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
            {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
            {0u, 0u, 0u, 0u}
        };
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c074c0cu, &a);
    }

    /* add #0x10,r15 ; lds.l @r15+,PR ; rts (no memory writes) */
}
