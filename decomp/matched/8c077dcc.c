#include "tc_rt.h"

void fn_8c077dcc(void)
{
    u32 r4;
    u32 r3;
    u32 r1;
    u32 r0;
    u32 r13;
    TcArgs args = { { 0u, 0u, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };

    /* mov.l 0x8c077ebc,r5 = 0x8c1128c4 ; r13 = 0 (delay slot of bt/s) */
    r13 = 0u;
    r4 = rd32(0x8c1128c4u);
    if (r4 != 0u) {
        /* LAB_8c077ddc */
        wr32(r4 + 8u, 0xffffffffu);
        wr32(0x8c1128c4u, r13);
    }

    /* LAB_8c077de2 */
    r3 = rd32(0x8c0ad6a0u);
    if ((s32)r3 >= 0) {
        /* LAB_8c077dea */
        r0 = rd32(0x8c0ad6a4u);
        if (r0 != 0u) {
            /* LAB_8c077df2 */
            r4 = rd32(0x8c0ad6a4u);
            r0 = rd32(r4 + 0x14u);
            if ((r0 & 1u) != 0u) {
                /* LAB_8c077dfc */
                args.r[0] = r4;
                args.r[1] = 0x8c1128c4u;
                (void)tc_call(0x8c077db6u, &args);
                r3 = rd32(0x8c0ad6a4u);
                r1 = rd32(r3 + 0x14u);
                r1 = r1 & 0xfffffffeu;
                wr32(r3 + 0x14u, r1);
            }
            /* LAB_8c077e0a */
            wr32(0x8c0ad6a4u, r13);
        }
    }

    /* LAB_8c077e0c */
    wr32(0x8c0ad6a0u, 0xfffffffeu);
    wr32(0x8c1128f0u, r13);
    wr32(0x8c1128c0u, r13);
    wr32(0x8c0ad6b8u, 0xffffffffu);
    wr32(0x8c1128c8u, r13);
}
