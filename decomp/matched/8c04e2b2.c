#include "tc_rt.h"

s32 fn_8c04e2b2(u32 param_1)
{
    TcArgs a0 = {{0}, {0}, {0}, {0}};
    TcArgs a1 = {{0}, {0}, {0}, {0}};
    TcArgs a2 = {{0}, {0}, {0}, {0}};
    TcArgs a3 = {{0}, {0}, {0}, {0}};
    u32 sp = 0x8cffdee4; /* r15 after the prologue: 0x8cffe000 - 0x1c - 0x100 */
    u32 r13 = param_1;
    u32 g;
    u32 r10;
    u32 p;
    u32 t;
    u32 entry;
    u32 i;
    u32 r0v;
    s32 r11;
    u8 ch;

    if (rd32(0x8c0dfa38) == 0) {
        return -1;
    }
    if (rd32(0x8c0dfb3c) == 0) {
        return -1;
    }
    if (rd32(0x8c0dfb44) == 0) {
        return -1;
    }

    ch = rd8(r13);
    r11 = 0;
    if (ch == 0x5c || ch == 0x2f || ch == 0x3a) {
        r13 = r13 + 1;
    }

    a0.r[0] = r13;
    a0.r[1] = 0;
    a0.r[2] = 0;
    a0.r[3] = 0;
    r10 = tc_call(0x8c068320, &a0);

    a1.r[0] = r13;
    a1.r[1] = 0;
    a1.r[2] = 0;
    a1.r[3] = 0;
    a1.rlo[0] = sp;
    a1.rlo[1] = r13;
    a1.rlo[2] = 0x8c068320;
    a1.rlo[3] = 0x8c067e88;
    tc_call(0x8c067e88, &a1);

    a2.r[0] = sp;
    a2.r[1] = 0;
    a2.r[2] = 0;
    a2.r[3] = 0;
    tc_call(0x8c04f77c, &a2);

    g = 0x8c0dfb3c;
    for (i = 0; i < rd32(rd32(g) + 8); i++) {
        p = rd32(g);
        t = rd32(p + 4);
        entry = rd32(t + i * 4);
        if (entry == 0) {
            continue;
        }
        a3.r[0] = entry;
        a3.r[1] = sp;
        a3.r[2] = r10;
        a3.r[3] = 0;
        r0v = tc_call(0x8c068330, &a3);
        if (r0v == 0) {
            break;
        }
        r11 = r11 + 1;
    }

    if (r11 >= (s32)rd32(0x8c0dfb48)) {
        r11 = -1;
    }
    return r11;
}
