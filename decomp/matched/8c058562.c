#include "tc_rt.h"

void fn_8c058562(s32 param_1, s32 param_2, s32 param_3)
{
    u32 frame;
    u32 m3_4;
    u32 m3_8;
    u32 m3_12;
    u32 m2_4;
    u32 m2_8;
    u32 m2_12;
    u32 m1_4;
    u32 m1_8;
    u32 m1_12;

    /* mov r14,r1 ; add #0x40,r1 ; mov r1,r14 */
    frame = sh4_r(14);
    sh4_set_r(14, frame + 0x40);

    /* block from param_3 (r6) */
    m3_4 = rd32((u32)param_3 + 4);
    m3_8 = rd32((u32)param_3 + 8);
    m3_12 = rd32((u32)param_3 + 12);
    wr32(frame + 0x24, m3_12);
    wr32(frame + 0x20, m3_8);
    wr32(frame + 0x1c, m3_4);

    /* block from param_2 (r5) */
    m2_4 = rd32((u32)param_2 + 4);
    m2_8 = rd32((u32)param_2 + 8);
    m2_12 = rd32((u32)param_2 + 12);
    wr32(frame + 0x18, m2_12);
    wr32(frame + 0x14, m2_8);
    wr32(frame + 0x10, m2_4);

    /* block from param_1 (r4) */
    m1_4 = rd32((u32)param_1 + 4);
    m1_8 = rd32((u32)param_1 + 8);
    m1_12 = rd32((u32)param_1 + 12);
    wr32(frame + 0x0c, m1_12);
    wr32(frame + 0x08, m1_8);
    wr32(frame + 0x04, m1_4);

    /* mov.l 0x8c0585b0,r3 (= 0xf0000000) ; mov.l r3,@-r1 */
    wr32(frame, 0xf0000000u);
}
