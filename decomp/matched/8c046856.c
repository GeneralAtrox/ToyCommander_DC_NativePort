#include "tc_rt.h"

void fn_8c046856(s32 param_1, s32 param_2)
{
    u32 frame = (u32)param_1;
    u32 r11 = (u32)param_2;
    u32 r12;
    u32 r0;
    u32 val;
    u32 base;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };

    r12 = rd32(frame + 0x108u);

    args.r[0] = frame;
    r0 = tc_call(0x8c0104feu, &args);

    args.r[0] = r12;
    args.r[1] = r0;
    args.r[2] = 3u;
    tc_call(0x8c05ba5au, &args);

    val = rd32(0x8c0fcfe0u);
    base = rd32(0x8c0c78a0u);
    wr32(base + 0xb8u, val);

    if (r11 != 0u) {
        args.r[0] = 0u;
        tc_call(0x8c053f54u, &args);
        tc_call(0x8c025ca0u, &args);
    }

    if ((rd32(frame + 0x64u) & 0x10u) == 0u) {
        args.r[0] = frame + 0xa4u;
        tc_call(0x8c044156u, &args);
        if (r11 == 0u) {
            return;
        }
        args.r[0] = frame + 0xa4u;
        tc_call(0x8c045d54u, &args);
    } else {
        wr32(frame + 0xacu, 0xffffffffu);
    }

    if (r11 != 0u) {
        args.r[0] = r12;
        tc_call(0x8c05d362u, &args);
        val = rd32(0x8c0fcfe0u);
        base = rd32(0x8c0c78a0u);
        wr32(base + 0xb8u, val);
    }
}
