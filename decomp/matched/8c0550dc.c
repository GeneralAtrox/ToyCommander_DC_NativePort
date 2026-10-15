#include "tc_rt.h"

void fn_8c0550dc(u32 param_1)
{
    u32 g;
    u32 r0;
    u32 r1;
    u8 b;

    /* add #-0x4,r15 ; mov.l r4,@r15 (r15 = 0x8cffe000 at entry) */
    wr32(0x8cffdffc, param_1);

    /* mov.l 0x8c05532c,r2 -> r2 = 0x8c0a782c */
    g = 0x8c0a782c;
    r1 = rd32(g);
    r0 = rd32(g + 0x4);
    wr32(param_1, r1);
    wr32(param_1 + 0x4, r0);
    r1 = rd32(g + 0x8);
    r0 = rd32(g + 0xc);
    wr32(param_1 + 0x8, r1);
    wr32(param_1 + 0xc, r0);

    /* byte 7 of the destination: keep low 5 bits, set bits 5-7 */
    b = rd8(param_1 + 0x7);
    wr8(param_1 + 0x7, (u8)((b & 0x1f) | 0xe0));
}
