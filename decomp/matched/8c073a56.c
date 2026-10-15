#include "tc_rt.h"

s32 fn_8c073a56(s32 param_1, s32 param_2)
{
    u32 sp = 0x8cffe000u;
    s32 n;
    s32 r7;
    s32 r12;
    s32 i;

    /* prologue: mov.l r12,@-r15 ; mov.l r11,@-r15 ; mov.l r10,@-r15 */
    wr32(sp - 4u, sh4_r(12));
    wr32(sp - 8u, sh4_r(11));
    wr32(sp - 12u, sh4_r(10));

    n = (s32)rd32(0x8c111ee8u);
    r7 = -1;
    r12 = 0;

    for (i = 0; i < n; i++) {
        u32 ea;
        f32 lo;
        f32 hi;
        s32 t1;
        s32 t2;
        s32 y;

        ea = 0x8c111268u + ((u32)i << 6);

        lo = rdf32(ea + 0x34u);
        if ((f32)param_1 > lo) {
            continue;
        }
        hi = rdf32(ea + 0x38u);
        if ((f32)param_2 > hi) {
            continue;
        }

        if (r7 == -1) {
            r7 = i;
            t1 = sh4_ftrc(rdf32(ea + 0x34u));
            t2 = sh4_ftrc(rdf32(ea + 0x38u));
            r12 = (s32)((u32)t1 - (u32)param_1 + (u32)t2 - (u32)param_2);
        } else {
            t1 = sh4_ftrc(rdf32(ea + 0x34u));
            t2 = sh4_ftrc(rdf32(ea + 0x38u));
            y = (s32)((u32)t1 - (u32)param_1 + (u32)t2 - (u32)param_2);
            if (y >= r12) {
                continue;
            }
            r12 = y;
            r7 = i;
        }
    }

    /* epilogue: mov.l @r15+,r10 ; mov.l @r15+,r11 ; rts ; mov.l @r15+,r12
     * (pops only read the stack; no guest write, and r10-r12 are not observable) */
    return r7;
}
