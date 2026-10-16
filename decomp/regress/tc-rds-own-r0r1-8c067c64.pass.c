#include "game.h"

/* An SHC runtime helper: its parameters are in r0 and r1 (the thunk takes them from tcrt_low). */
s32 fn_8c067c64(u32 param_r0, u32 param_r1)
{
    u32 r0 = param_r0;
    u32 r1 = param_r1;
    u32 r3;
    u32 t;
    u32 q;
    u32 m;
    u32 i;

    if (r0 == 0u) {
        g_errno = 0x44eu;
        return 0;
    }

    /* div0s r2,r1 (M = 0, so T = r1[31]); subc r3,r3; subc r2,r1 */
    t = r1 >> 31;
    r3 = 0u - t;
    r1 = r1 - t;
    t = 0u;

    /* div0s r0,r3: Q = r3[31], M = r0[31], T = Q ^ M */
    q = r3 >> 31;
    m = r0 >> 31;
    t = q ^ m;

    /* rotcl r1 */
    i = r1 >> 31;
    r1 = (r1 << 1) | t;
    t = i;

    for (i = 0u; i < 32u; i++) {
        /* div1 r0,r3 */
        {
            u32 old_q = q;
            u32 b31 = r3 >> 31;
            u32 s = (r3 << 1) | t;
            u32 res;
            u32 c;

            if (old_q == m) {
                res = s - r0;
                c = (res > s) ? 1u : 0u;
            } else {
                res = s + r0;
                c = (res < s) ? 1u : 0u;
            }
            q = b31 ^ m ^ c;
            t = (q == m) ? 1u : 0u;
            r3 = res;
        }

        /* rotcl r1 */
        {
            u32 top = r1 >> 31;
            r1 = (r1 << 1) | t;
            t = top;
        }
    }

    /* addc r2,r1 (r2 = 0) */
    r1 = r1 + t;
    return (s32)r1;
}
