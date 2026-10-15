#include "tc_rt.h"

void fn_8c039dbc(s32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r4 = (u32)param_2;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 g;
    u32 ret;
    u32 w12;
    /* r15 after the prologue (entry 0x8cffe000, minus 0x10 for the saves, minus 0x10 for the frame). */
    u32 sp = 0x8cffe000u - 0x20u;

    r5 = rd32(r4 + 0x10c);
    r3 = rd32(r5 + 0x20c);
    if (r3 == 0) {
        return;
    }
    r6 = rd32(r5 + 0x20c);
    if ((rd32(r6 + 0x48) & 0x10000) == 0) {
        return;
    }
    r5 = rd32(r5 + 0x210);
    r12 = rd32(r5 + 0x28);
    r13 = rd32(r6 + 0x8c);
    r3 = rd32(r13);
    r11 = rd32(r4 + 0x108);
    if ((s32)r3 > 0 && rd32(r12) == 0) {
        args.r[0] = rd32(r13);
        args.s[0] = r11 + 0x24;
        args.s[1] = 0;
        args.s[2] = 0x8c0421bau;
        args.s[3] = (u32)param_2;
        args.s[4] = rd32(sp + 0x10);
        args.s[5] = rd32(sp + 0x14);
        args.s[6] = rd32(sp + 0x18);
        args.s[7] = rd32(sp + 0x1c);
        ret = tc_call(0x8c040ff2u, &args);
        args.fr[0] = 0.0f;
        args.r[0] = ret;
        args.r[1] = r11 + 0x24;
        args.r[2] = 0x8c0421bau;
        args.r[3] = (u32)param_2;
        args.s[0] = 0;
        args.s[1] = r11 + 0x24;
        args.s[2] = 0;
        args.s[3] = 0x8c0421bau;
        args.s[4] = (u32)param_2;
        args.s[5] = rd32(sp + 0x10);
        args.s[6] = rd32(sp + 0x14);
        args.s[7] = rd32(sp + 0x18);
        ret = tc_call(0x8c04ba3au, &args);
        wr32(r12, ret);
    }
    if ((s32)rd32(r13 + 0x8) > 0 && (s32)rd32(r13 + 0x10) > 0) {
        r3 = rd32(r12 + 0x4);
        g = rd32(0x8c0a76c4u);
        if (r3 == 0) {
            wr32(r12 + 0x4, g + rd32(r13 + 0x10));
        } else {
            if (g < rd32(r12 + 0x4)) {
                return;
            }
            wr32(r12 + 0x4, rd32(r12 + 0x4) + rd32(r13 + 0x10));
        }
        args.r[0] = rd32(r13 + 0x8);
        args.r[3] = r11;
        args.s[0] = 0;
        args.s[1] = r11;
        w12 = rd32(r13 + 0xc);
        args.s[2] = w12;
        args.s[3] = 0;
        args.s[4] = 0x8c011502u;
        args.s[5] = r11 + 0x24;
        args.s[6] = 0;
        args.s[7] = 0x8c0421bau;
        ret = tc_call(0x8c040f5au, &args);
        args.r[0] = ret;
        args.r[1] = 0;
        args.r[2] = r11;
        args.r[3] = r11;
        args.s[0] = w12;
        args.s[1] = 0;
        args.s[2] = 0x8c011502u;
        args.s[3] = r11 + 0x24;
        args.s[4] = 0;
        args.s[5] = 0x8c0421bau;
        args.s[6] = (u32)param_2;
        args.s[7] = rd32(sp + 0x10);
        tc_call(0x8c065df6u, &args);
    }
}
