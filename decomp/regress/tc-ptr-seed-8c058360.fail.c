#include "tc_rt.h"

/* FAIL fixture: param_2 stored at frame-12 instead of frame-8. The function writes through r14 (runtime state) and
 * reads through param_1: both are pointers the oracle seeds into the scratch window; without seeding no vector is
 * valid and the pass fixture errors. */

void fn_8c058360(s32 param_1, u32 param_2, u32 param_3)
{
    u32 frame;
    u32 src;
    u32 v0;
    u32 v1;
    u32 v2;

    frame = sh4_r(14) + 0x20;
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
}
