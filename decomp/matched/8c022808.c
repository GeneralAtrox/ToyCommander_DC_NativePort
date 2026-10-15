#include "tc_rt.h"

void fn_8c022808(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7, s32 param_8)
{
    s32 counter;
    u32 rec;
    u32 v;
    f32 fr3;

    counter = (s32)rd32(0x8c0a5a98u);
    if (counter >= 16) {
        return;
    }
    if (param_3 != -1) {
        if (param_3 >= 512) {
            return;
        }
        if (rd32(0x8c0d35dcu + ((u32)param_3 << 2)) == 0u) {
            return;
        }
    }

    rec = 0x8c0c864cu + (u32)counter * 44u;
    wr32(rec, (u32)param_3);
    fr3 = (f32)param_4;
    wrf32(rec + 12u, fr3);
    fr3 = (f32)param_5;
    wrf32(rec + 16u, fr3);
    wr32(rec + 20u, (u32)param_1);
    wr32(rec + 24u, (u32)param_2);
    v = rd32(0x8c0a5a9cu);
    wr32(rec + 4u, v);
    v = rd32(0x8c0a5aa0u);
    wr32(rec + 8u, v);
    wr32(rec + 32u, (u32)param_6);
    wr32(rec + 36u, 0xffffffffu);
    wr32(rec + 40u, (u32)param_7);
    if (param_8 == 1) {
        wr32(rec + 28u, 1u);
    } else if (param_8 == 2) {
        wr32(rec + 28u, 4u);
    } else {
        wr32(rec + 28u, 0u);
    }
    wr32(0x8c0a5aa8u, 3u);
    v = rd32(0x8c0a5a98u);
    wr32(0x8c0a5aa4u, v);
    v = rd32(0x8c0a5a98u);
    wr32(0x8c0a5a98u, v + 1u);
}
