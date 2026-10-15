#include "tc_rt.h"

void fn_8c02c8d2(void)
{
    /* r15 at entry is 0x8cffe000; the prologue pushes r13, r12, PR and subtracts 0x10 */
    u32 sp = 0x8cffe000u - 28u;
    u32 r13 = sp + 8u;
    u32 g = 0x8c0d35dc;
    u32 k;
    TcArgs a = {0};

    /* jsr 0x8c028f9a */
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.fr[0] = rdf32(0x8c02c960u);
    for (k = 0; k < 8; k++) a.s[k] = rd32(sp + 4u * k);
    (void)tc_call(0x8c028f9a, &a);

    wr32(sp + 4u, r13);
    wr32(r13, rd32(g + 0x2c8u));
    wr32(sp, r13 + 4u);
    wr32(r13 + 4u, rd32(g + 0x2ccu));

    /* bsr 0x8c02c4c8 */
    a.r[0] = 0x8c0a6000u;
    a.r[1] = 2u;
    a.r[2] = r13;
    a.r[3] = 0u;
    a.fr[0] = rdf32(0x8c02c978u);
    a.fr[1] = rdf32(0x8c02c990u);
    a.fr[2] = rdf32(0x8c02c96cu);
    for (k = 0; k < 8; k++) a.s[k] = rd32(sp + 4u * k);
    (void)tc_call(0x8c02c4c8u, &a);

    wr32(rd32(sp + 4u), rd32(g + 0x2d4u));
    wr32(rd32(sp), rd32(g + 0x2d0u));

    /* bsr 0x8c02c4c8 */
    a.r[0] = 0x8c0a6004u;
    a.r[1] = 2u;
    a.r[2] = r13;
    a.r[3] = 2u;
    a.fr[0] = rdf32(0x8c02c978u);
    a.fr[1] = rdf32(0x8c02c980u);
    a.fr[2] = rdf32(0x8c02c96cu);
    for (k = 0; k < 8; k++) a.s[k] = rd32(sp + 4u * k);
    (void)tc_call(0x8c02c4c8u, &a);
}
