#include "tc_rt.h"

/* FAIL fixture: param_2 stored at frame-12 instead of frame-8. The function writes through r14 (runtime state) and
 * reads through param_1: both are pointers the oracle seeds into the scratch window; without seeding no vector is
 * valid and the pass fixture errors. */

void fn_8c058360(s32 param_1, u32 param_2, u32 param_3)
{
    u32 base;
    u32 frame;
    u32 src;
    u32 v0;
    u32 v1;
    u32 v2;

    base = sh4_r(14);
    frame = base + 0x20;
    sh4_set_r(14, frame);

    wr32(frame - 12, param_2);

    src = (u32)param_1 + 4;
    v0 = rd32(src);
    src += 4;
    v1 = rd32(src);
    src += 4;
    v2 = rd32(src);

    wr32(frame - 20, v2);
    wr32(frame - 24, v1);
    wr32(frame - 28, v0);
    wr32(frame - 32, param_3);

    /* pref @r7 (r7 = base): the store queue sends the 32-byte block at base. The words this
     * function never stored (offsets 0x10, 0x14, 0x1c) keep the queue's previous contents,
     * which are those of the block sent 0x40 bytes earlier. */
    if ((base & 0xfc000000u) == 0xe0000000u) {
        wr32(base + 0x10, rd32(base - 0x40 + 0x10));
        wr32(base + 0x14, rd32(base - 0x40 + 0x14));
        wr32(base + 0x1c, rd32(base - 0x40 + 0x1c));
    }
}
