#include "tc_rt.h"

void fn_8c02c864(void)
{
    TcArgs a = {0};
    u32 r13;
    u32 r2;
    u32 r3;

    /* 8c02c86a..8c02c876: r4, r5, r6 and fr4 for the first call */
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.fr[0] = rdf32(0x8c02c960u);
    tc_call(0x8c028f9au, &a);

    /* 8c02c878..8c02c890: r13 = r15 (frame), copy two globals into the frame */
    r13 = 0x8cffdff0u;
    r2 = rd32(0x8c0d35dcu + 0x7b4u);
    wr32(r13, r2);
    r3 = rd32(0x8c0d35dcu + 0x7b8u);
    wr32(r13 + 4u, r3);

    /* 8c02c894..8c02c89c: call 8c02c4c8(0x8c0a4138, 2, r13, 1, fr4, fr5, fr6) */
    a.r[0] = 0x8c0a4138u;
    a.r[1] = 2u;
    a.r[2] = r13;
    a.r[3] = 1u;
    a.fr[0] = rdf32(0x8c02c978u);
    a.fr[1] = rdf32(0x8c02c974u);
    a.fr[2] = rdf32(0x8c02c96cu);
    tc_call(0x8c02c4c8u, &a);

    /* 8c02c89e..8c02c8b2: call 8c02c4c8(0x8c0a413c, 2, r13, 2, fr4, fr5, fr6) */
    a.r[0] = 0x8c0a413cu;
    a.r[1] = 2u;
    a.r[2] = r13;
    a.r[3] = 2u;
    a.fr[0] = rdf32(0x8c02c978u);
    a.fr[1] = rdf32(0x8c02c980u);
    a.fr[2] = rdf32(0x8c02c96cu);
    tc_call(0x8c02c4c8u, &a);

    /* 8c02c8b4..8c02c8c8: call 8c02c4c8(0x8c0a4140, 2, r13, 3, fr4, fr5, fr6) */
    a.r[0] = 0x8c0a4140u;
    a.r[1] = 2u;
    a.r[2] = r13;
    a.r[3] = 3u;
    a.fr[0] = rdf32(0x8c02c978u);
    a.fr[1] = rdf32(0x8c02c988u);
    a.fr[2] = rdf32(0x8c02c96cu);
    tc_call(0x8c02c4c8u, &a);
}
