#include "tc_rt.h"

void fn_8c023148(s32 param_r4, s32 param_r5, s32 param_r6, s32 param_r7, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    /* Float literal-pool constants (asm.txt, mova annotations):
       0x8c02321c = 0x43800000 (256.0), 0x8c023220 = 0x3b007357 (0.0019599998),
       0x8c023224 = 0x3f7f7f8c (0.99803996), 0x8c023228 = 0x3f7fbe76 (0.99899995). */
    const f32 k_a = 256.0f;
    const f32 k_b = 0.0019599998f;
    const f32 k_c = 0.99803996f;
    const f32 k_d = 0.99899995f;
    f32 local[3];
    f32 t;
    s32 n;
    s32 r4;
    s32 r5;
    s32 i;
    u32 base;

    n = (s32)rd32(0x8c0a5a94u);
    if (n >= 16) {
        return;
    }

    base = 0x8c0c7e0cu + (u32)n * 28u;
    wrf32(base + 0u, (f32)param_r4);
    wrf32(base + 4u, (f32)param_r5);
    wrf32(base + 8u, (f32)param_r6);
    wrf32(base + 12u, (f32)param_r7);
    wrf32(base + 16u, param_fr4);

    /* Stack locals at r15 (fr5, fr6, fr7), read back by the loop below. */
    local[0] = param_fr5;
    local[1] = param_fr6;
    local[2] = param_fr7;

    if (param_fr8 > k_b) {
        if (k_c > param_fr8) {
            t = k_a * param_fr8;
            r5 = sh4_ftrc(t);
        } else {
            r5 = 255;
        }
    } else {
        r5 = 0;
    }

    for (i = 0; i < 3; i++) {
        r5 = (s32)((u32)r5 << 8);
        if (local[i] > k_b) {
            r4 = 255;
            if (k_c > local[i]) {
                t = k_a * local[i];
                r4 = sh4_ftrc(t);
            }
            r5 = (s32)((u32)r5 | (u32)r4);
        }
    }

    wr32(base + 20u, (u32)r5);
    if (k_d > param_fr8) {
        wr32(base + 24u, 1u);
    } else {
        wr32(base + 24u, 0u);
    }
    wr32(0x8c0a5aa8u, 0u);
    wr32(0x8c0a5aa4u, 0xffffffffu);
    wr32(0x8c0a5a94u, rd32(0x8c0a5a94u) + 1u);
}
