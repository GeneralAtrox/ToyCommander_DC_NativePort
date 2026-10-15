#include "tc_rt.h"

s32 fn_8c05683e(s32 param_r4)
{
    u32 r11 = (u32)param_r4;
    f32 k_scale5 = 8.2258064516f; /* 255/31, literal pool 0x8c056928 */
    f32 k_offset = 0.5f;          /* literal pool 0x8c05692c */
    f32 k_scale6 = 4.0476190476f; /* 255/63, literal pool 0x8c056930 */
    f32 k_limit = 255.0f;         /* literal pool 0x8c056934 */
    u32 src;
    u32 dst;
    s32 count;

    if (r11 == 0) {
        return 0;
    }

    {
        TcArgs args = { { r11, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
        tc_call(0x8c056a0a, &args);
    }

    if (rd32(0x8c0fce28) == 0) {
        src = r11 + 0x95ffe;
        dst = r11 + 0xe0ffd;
        count = 0x4b000;
        while (count > 0) {
            u32 x = rd16(src);
            u8 c0;
            u8 c1;
            u8 c2;
            f32 blue = (f32)(x & 0x1f);
            f32 green = (f32)((x >> 5) & 0x3f);
            f32 red = (f32)((x >> 11) & 0x1f);
            f32 t0 = k_scale5 * blue + k_offset;
            f32 t1 = k_scale6 * green + k_offset;
            f32 t2 = k_scale5 * red + k_offset;

            if (t0 > k_limit) {
                c0 = 255;
            } else if (0.0f > t0) {
                c0 = 0;
            } else {
                c0 = (u8)sh4_ftrc(t0);
            }
            if (t1 > k_limit) {
                c1 = 255;
            } else if (0.0f > t1) {
                c1 = 0;
            } else {
                c1 = (u8)sh4_ftrc(t1);
            }
            if (t2 > k_limit) {
                c2 = 255;
            } else if (0.0f > t2) {
                c2 = 0;
            } else {
                c2 = (u8)sh4_ftrc(t2);
            }

            wr8(dst, c0);
            wr8(dst + 1, c1);
            wr8(dst + 2, c2);

            src -= 2;
            dst -= 3;
            count -= 1;
        }
    }

    return param_r4;
}
