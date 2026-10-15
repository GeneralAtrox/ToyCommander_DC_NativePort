#include "tc_rt.h"

void fn_8c0764e4(s32 param_1)
{
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r1;
    u32 r2;
    u32 r0;
    u32 i;
    TcArgs args;

    r11 = (u32)param_1;
    r13 = rd32(0x8c0ad6a4u);
    if (r13 == 0u) {
        return;
    }
    if (rd32(r13 + 0x10u) != 0x1000u) {
        return;
    }
    r13 = rd32(r13 + 0x20u);
    if (r13 == 0u) {
        return;
    }
    r12 = rd32(r13 + 0x34u);
    if (r12 == 0u) {
        return;
    }
    if ((rd32(r11 + 0x18u) & 0x100u) != 0u) {
        r1 = rd32(r11 + 0x18u);
        r1 = r1 | 0x1000u;
        wr32(r11 + 0x18u, r1);
    }
    if ((rd32(r11 + 0x18u) & 0x200u) != 0u) {
        r1 = rd32(r13 + 0x10u);
        r2 = rd32(r12 + 0x224u);
        if (r2 == r1) {
            for (i = 0u; i < 4u; i++) {
                args.r[i] = 0u;
            }
            for (i = 0u; i < 8u; i++) {
                args.fr[i] = 0.0f;
                args.s[i] = 0u;
            }
            for (i = 0u; i < 4u; i++) {
                args.rlo[i] = 0u;
            }
            args.r[0] = r12;
            r0 = tc_call(0x8c076324u, &args);
            if (r0 == 0u) {
                r2 = rd32(r11 + 0x18u);
                r2 = r2 | 0x2000u;
                wr32(r11 + 0x18u, r2);
            }
        }
    }
    r1 = rd32(r13 + 0x10u);
    wr32(r12 + 0x224u, r1);
}
