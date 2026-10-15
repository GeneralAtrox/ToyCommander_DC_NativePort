#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {{r4, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    return tc_call(target, &a);
}

void fn_8c04e794(void)
{
    u32 sp = 0x8cffdff4u;
    u32 r0;
    u32 v;

    wr32(0x8c0e0078u, 0u);

    r0 = call_r4(0x8c0babeau, sp);
    if (r0 == 0u) {
        v = rd32(sp);
        if (v == 0u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x1u);
        }
    }

    r0 = call_r4(0x8c0bac38u, sp);
    if (r0 == 0u) {
        v = rd32(sp);
        if (v == 0x30u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x2u);
        } else if (v == 0x31u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x4u);
        } else if (v == 0x32u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x8u);
        }
    }

    r0 = call_r4(0x8c0bac68u, sp);
    if (r0 == 0u) {
        v = rd32(sp);
        if (v == 0u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x10u);
        } else if (v == 1u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x20u);
        } else if (v == 2u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x40u);
        } else if (v == 4u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x100u);
        } else if (v == 5u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x200u);
        } else if (v == 3u) {
            wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x80u);
        }
    }

    r0 = call_r4(0x8c0b0758u, 0u);
    if (r0 == 0u) {
        wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x00100000u);
    } else {
        r0 = call_r4(0x8c0bacf0u, sp);
        if (r0 == 0u) {
            v = rd32(sp);
            if (v == 0x30u) {
                wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x00010000u);
            } else if (v == 0x32u) {
                wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x00040000u);
            } else if (v == 0x33u) {
                wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x00080000u);
            } else if (v == 0x31u) {
                wr32(0x8c0e0078u, rd32(0x8c0e0078u) | 0x00020000u);
            }
        }
    }
}
