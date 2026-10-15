#include "tc_rt.h"

u32 fn_8c08d588(s32 param_1)
{
    u32 r14;
    u32 r0;
    u32 r1;
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};

    r14 = (u32)param_1;
    wr32(r14 + 0x74u, 0xFFFFFFFFu);
    wr32(r14 + 0x1c4u, 0x7deu);

    if ((rd8(r14 + 0xb9u) & 0x4u) != 0u) {
        /* bsr-free tail call to 0x8c08d638 (r4 = r14, r5 = 4) */
        a.r[0] = r14;
        a.r[1] = 4u;
        return tc_call(0x8c08d638u, &a);
    }

    if ((rd8(r14 + 0xbau) & 0x20u) == 0u) {
        /* LAB_8c08d600 */
        return rd32(r14 + 0x1c4u);
    }

    /* LAB_8c08d5b4 */
    r1 = rd32(r14 + 0x1bcu);
    wr32(r14 + 0x1b4u, r1);

    if ((rd8(r14 + 0xbau) & 0x10u) != 0u) {
        /* LAB_8c08d5c4 */
        r1 = rd32(r14 + 0x1b4u);
        a.r[0] = rd32(r14 + 0x8u);
        a.r[1] = r14 + 0x84u;
        a.r[2] = r14 + 0x7cu;
        a.r[3] = 0u;
        a.s[0] = r1;
        r0 = tc_call(0x8c08edbcu, &a);
        wr32(r14 + 0x74u, r0);
        wr32(r14 + 0x1c4u, 0x7d2u);
    } else {
        /* LAB_8c08d5ea */
        wr32(r14 + 0x1c4u, 0x7d8u);
    }

    /* LAB_8c08d5f0: jsr 0x8c08d3dc with r4 = 0 */
    {
        TcArgs b = {{0u, 0u, 0u, 0u},
                    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                    {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                    {0u, 0u, 0u, 0u}};
        b.r[0] = 0u;
        (void)tc_call(0x8c08d3dcu, &b);
    }

    /* tail call to 0x8c08d638 (r4 = r14, r5 = 0) */
    a.r[0] = r14;
    a.r[1] = 0u;
    return tc_call(0x8c08d638u, &a);
}
