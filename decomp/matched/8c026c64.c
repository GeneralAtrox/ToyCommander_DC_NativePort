#include "tc_rt.h"

void fn_8c026c64(void)
{
    u32 g;

    /* Each store reloads the base pointer from 0x8c0c78a0, as the original does (mov.l @r4,r3). */
    g = rd32(0x8c0c78a0);
    wr32(0x1ec + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x1f0 + g, 0x1ec + g);

    g = rd32(0x8c0c78a0);
    wr32(0x1f4 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x1f8 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x1fc + g, 0x1f8 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x200 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x204 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x208 + g, 0x204 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x20c + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x210 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x214 + g, 0x210 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x218 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x21c + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x220 + g, 0x21c + g);

    g = rd32(0x8c0c78a0);
    wr32(0x224 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x228 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x22c + g, 0x228 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x230 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x234 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x238 + g, 0x234 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x23c + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x240 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x244 + g, 0x240 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x248 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x24c + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x250 + g, 0x24c + g);

    g = rd32(0x8c0c78a0);
    wr32(0x254 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x258 + g, 0);

    g = rd32(0x8c0c78a0);
    wr32(0x25c + g, 0x258 + g);

    g = rd32(0x8c0c78a0);
    wr32(0x260 + g, 0);
}
