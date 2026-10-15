#include "tc_rt.h"

void fn_8c0397d0(void)
{
    u32 r4;
    u32 r6;
    u32 r13;

    /* The original saves r13 on the stack (mov.l r13,@-r15) and restores it
     * before rts. The stack pointer is not an input here, so that save and
     * restore is not modeled. */
    r6 = 1;
    for (;;) {
        /* LAB_8c039890: loop test. */
        r4 = rd32(0x8c0c78a0);
        if ((s32)r6 > (s32)rd32(r4 + 0x188)) {
            break;
        }

        /* LAB_8c0397d6: loop body. */
        r13 = rd32(rd32(r4 + 0x18c) + (r6 - 1) * 4);

        wr32(r13 + 0x54, rd32(r13 + 0x54) + r13);
        wr32(r13 + 0x08, rd32(r13 + 0x08) + r13);
        wr32(r13 + 0x14, rd32(r13 + 0x14) + r13);
        wr32(r13 + 0x18, rd32(r13 + 0x18) + r13);
        wr32(r13 + 0x10, rd32(r13 + 0x10) + r13);
        wr32(r13 + 0x0c, rd32(r13 + 0x0c) + r13);
        wr32(r13 + 0x38, rd32(r13 + 0x38) + r13);
        wr32(r13 + 0x3c, rd32(r13 + 0x3c) + r13);
        wr32(r13 + 0x40, rd32(r13 + 0x40) + r13);
        wr32(r13 + 0x1c, rd32(r13 + 0x1c) + r13);
        wr32(r13 + 0x48, rd32(r13 + 0x48) + r13);
        wr32(r13 + 0x4c, rd32(r13 + 0x4c) + r13);
        wr32(r13 + 0x20, rd32(r13 + 0x20) + r13);
        wr32(r13 + 0x44, rd32(r13 + 0x44) + r13);
        wr32(r13 + 0x2c, rd32(r13 + 0x2c) + r13);
        wr32(r13 + 0x30, rd32(r13 + 0x30) + r13);
        wr32(r13 + 0x34, rd32(r13 + 0x34) + r13);
        wr32(r13 + 0x28, rd32(r13 + 0x28) + r13);
        wr32(r13 + 0x24, rd32(r13 + 0x24) + r13);
        wr32(r13 + 0x04, rd32(r13 + 0x04) + r13);
        wr32(r13 + 0x50, rd32(r13 + 0x50) + r13);
        wr32(r13 + 0x60, rd32(r13 + 0x60) + r13);
        wr32(r13 + 0x58, rd32(r13 + 0x58) + r13);

        r6 = r6 + 1;
    }
}
