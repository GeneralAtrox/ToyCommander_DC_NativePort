#include "tc_rt.h"

static s32 sgt(u32 a, u32 b)
{
    return ((s32)a > (s32)b) ? 1 : 0;
}

static s32 spl(u32 a)
{
    return ((s32)a > 0) ? 1 : 0;
}

static u32 call_067dc0(u32 a4, u32 a5, u32 a6, u32 p2)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.rlo[0] = rd32(p2 + 8u);
    a.rlo[1] = rd32(p2 + 12u);
    return tc_call(0x8c067dc0u, &a);
}

static u32 call_4arg(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    return tc_call(target, &a);
}

static s32 body_da9c(u32 p1, u32 p2, u32 p3)
{
    u32 r6 = p3;
    u32 r11;
    u32 r2;
    u32 r3;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    u32 r14;
    u32 mode;
    u32 mode1;
    u32 lim;
    u32 t;
    u32 b1;
    u32 b2;

    r11 = rd32(p1);
    if (r11 != 0u) {
        r2 = rd32(p1 + 0x20u);
        if (sgt(r6, r2) != 0) {
            r6 = rd32(p1 + 0x20u);
        }
        r2 = r2 - r6;
        wr32(p1 + 0x20u, r2);
    }
    r8 = r6;
    if (r6 == 0u) {
        return 0;
    }
    r10 = call_067dc0(p1, p2, r6, p2);
    r9 = 0u;
    mode = rd16(p1 + 0x4eu);
    if (mode == 8u) {
        r14 = rd32(p2);
        r13 = rd32(p2 + 4u);
        r14 = r14 + r10;
        if (rd32(p2 + 0x18u) == 2u) {
            r13 = r13 + r10;
        }
        for (;;) {
            lim = rd32(p2 + 8u);
            t = r6 + r10;
            if (sgt(t, lim) != 0) {
                r7 = lim - r10;
            } else {
                r7 = r6;
            }
            mode1 = rd32(p1 + 0x18u);
            r6 = r6 - r7;
            if (mode1 == 1u) {
                if (r11 == 0u) {
                    while (r7 != 0u) {
                        r7 = r7 - 1u;
                        wr8(r14, (u8)r9);
                        r14 = r14 + 1u;
                    }
                } else {
                    while (r7 != 0u) {
                        r7 = r7 - 1u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr8(r14, (u8)(b1 + 128u));
                        r14 = r14 + 1u;
                    }
                }
            } else if (mode1 == 2u) {
                if (r11 == 0u) {
                    while (r7 != 0u) {
                        r7 = r7 - 1u;
                        wr8(r14, (u8)r9);
                        r14 = r14 + 1u;
                        wr8(r13, (u8)r9);
                        r13 = r13 + 1u;
                    }
                } else {
                    while (r7 != 0u) {
                        r7 = r7 - 1u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr8(r14, (u8)(b1 + 128u));
                        r14 = r14 + 1u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr8(r13, (u8)(b1 + 128u));
                        r13 = r13 + 1u;
                    }
                }
            }
            r13 = rd32(p2 + 4u);
            r14 = rd32(p2);
            r10 = r9;
            if (spl(r6) == 0) {
                break;
            }
        }
    } else {
        r3 = r10 << 1;
        r13 = rd32(p2);
        r7 = rd32(p2 + 4u);
        wr32(0x8cffdfdcu, r3);
        r13 = r13 + r3;
        if (rd32(p2 + 0x18u) == 2u) {
            r7 = r7 + rd32(0x8cffdfdcu);
        }
        for (;;) {
            lim = rd32(p2 + 8u);
            t = r6 + r10;
            if (sgt(t, lim) != 0) {
                r12 = lim - r10;
            } else {
                r12 = r6;
            }
            mode1 = rd32(p1 + 0x18u);
            r6 = r6 - r12;
            if (mode1 == 1u) {
                if (r11 == 0u) {
                    while (r12 != 0u) {
                        r12 = r12 - 1u;
                        wr16(r13, (u16)r9);
                        r13 = r13 + 2u;
                    }
                } else {
                    while (r12 != 0u) {
                        r12 = r12 - 1u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        b2 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr16(r13, (u16)(b1 | (b2 << 8)));
                        r13 = r13 + 2u;
                    }
                }
            } else if (mode1 == 2u) {
                if (r11 == 0u) {
                    while (r12 != 0u) {
                        r12 = r12 - 1u;
                        wr16(r13, (u16)r9);
                        r13 = r13 + 2u;
                        wr16(r7, (u16)r9);
                        r7 = r7 + 2u;
                    }
                } else {
                    while (r12 != 0u) {
                        r12 = r12 - 1u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        b2 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr16(r13, (u16)(b1 | (b2 << 8)));
                        r13 = r13 + 2u;
                        b1 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        b2 = (u32)rd8(r11);
                        r11 = r11 + 1u;
                        wr16(r7, (u16)(b1 | (b2 << 8)));
                        r7 = r7 + 2u;
                    }
                }
            }
            r7 = rd32(p2 + 4u);
            r13 = rd32(p2);
            r10 = r9;
            if (spl(r6) == 0) {
                break;
            }
        }
    }

    wr32(p2 + 0xcu, rd32(p2 + 0xcu) + r8);
    wr32(p1, r11);
    return (s32)r8;
}

s32 fn_8c08dc52(u32 param_1, u32 param_2, s32 param_3)
{
    u32 p1 = param_1;
    u32 p2 = param_2;
    u32 p3 = (u32)param_3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 ret;
    u32 lim;
    u32 t;
    u32 mode;

    if (rd32(p1) != 0u && rd32(p1 + 8u) == 0u) {
        return 0;
    }
    if (rd16(p1 + 0x40u) == 1u || rd32(p1) == 0u) {
        return body_da9c(p1, p2, p3);
    }

    r5 = rd32(p2);
    r6 = rd32(p2 + 4u);
    ret = call_067dc0(p1, r5, r6, p2);
    r7 = ret << 1;
    r4 = ret;
    r5 = r5 + r7;
    r6 = r6 + r7;
    r11 = p3;
    r9 = 0u;
    r10 = 0u;
    for (;;) {
        lim = rd32(p2 + 8u);
        t = r11 + r4;
        if (sgt(t, lim) != 0) {
            r12 = lim - r4;
        } else {
            r12 = r11;
        }
        r11 = r11 - r12;
        r7 = r12;
        mode = rd16(p1 + 0x4eu);
        if (mode == 3u) {
            ret = call_4arg(0x8c09784cu, p1, r5, r6, r7);
        } else {
            if (rd32(p2 + 0x18u) != 2u) {
                r6 = r10;
            }
            ret = call_4arg(0x8c097988u, p1, r5, r6, r7);
        }
        r5 = rd32(p2);
        r6 = rd32(p2 + 4u);
        r7 = ret;
        r9 = r9 + ret;
        r4 = r10;
        if (spl(r11) == 0) {
            break;
        }
        if (r7 != r12) {
            break;
        }
    }
    wr32(p2 + 0xcu, rd32(p2 + 0xcu) + r9);
    return (s32)r9;
}
