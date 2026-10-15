#include "tc_rt.h"

u32 fn_8c08ef84(u32 param_1, u32 param_2)
{
    u32 r0;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r1;

    r5 = param_2;

    /* mov.b @r5+,r6 ; extu.b r6,r6 */
    r6 = (u32)rd8(r5);
    r5 = r5 + 1;
    r6 = r6 & 0xffu;

    /* mov #0x7f,r3 ; cmp/hi r3,r6 ; bf */
    r3 = 0x7fu;
    if (r6 > r3) {
        /* LAB_8c08ef8e: mov.w 0x8c08efa2,r1 (= 0xa0) ; cmp/hs r1,r6 ; bt */
        r1 = 0xa0u;
        if (r6 < r1) {
            /* LAB_8c08ef94: mov.b @r5+,r3 ; shll8 r6 ; extu.b r3,r3 ; or r3,r6 */
            r3 = (u32)rd8(r5);
            r5 = r5 + 1;
            r6 = r6 << 8;
            r3 = r3 & 0xffu;
            r6 = r6 | r3;
        }
    }

    /* LAB_8c08ef9c: mov.l r6,@r4 ; rts ; mov r5,r0 */
    wr32(param_1, r6);
    r0 = r5;
    return r0;
}
