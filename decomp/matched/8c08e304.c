#include "tc_rt.h"

static TcArgs make_args(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = a3;
    return a;
}

u32 fn_8c08e304(s32 param_1, u32 param_r4)
{
    u32 r12;
    u32 r13;
    u32 r14;
    u32 fp;
    u32 ret1;
    u32 v;
    u32 t;
    u32 g;
    TcArgs args;

    r12 = (u32)param_1;
    if (r12 == 0) {
        return 0xffffffffu;
    }

    /* r15 after the prologue: 0x8cffe000 - 0x14 (5 saved regs) - 0x18 (locals) */
    fp = 0x8cffdfd4u;

    r13 = rd32(r12 + 4);
    args = make_args(param_r4, 0, 0, 0);
    ret1 = tc_call(0x8c06de2cu, &args);
    r14 = 0;

    wr32(fp, ret1);
    args = make_args(fp + 4, 0x8c0af938u, 0, 0);
    (void)tc_call(0x8c08e2e8u, &args);

    v = rd32(r12 + 0x14);
    if (v == 3) {
        r14 = 0x8c0af834u;
    } else if (v == 0xc) {
        r14 = 0x8c0af848u;
    } else if (v == 2) {
        r14 = 0x8c0af85cu;
    } else if (v == 7) {
        r14 = 0x8c0af870u;
    } else if (v == 8) {
        r14 = 0x8c0af898u;
    } else if (v == 9) {
        r14 = 0x8c0af8acu;
    } else if (v == 0xe) {
        r14 = 0x8c0af8c0u;
    }

    g = rd32(r14);
    wr32(r13, g);
    g = rd32(r14 + 4);
    wr32(r13 + 0x20, g);
    g = rd32(r14 + 8);
    wr32(r13 + 0x40, g);
    g = rd32(r14 + 0xc);
    wr32(r13 + 0x60, g);
    g = rd32(r14 + 0x10);
    wr32(r13 + 0x80, g);

    t = (u32)(s32)(s16)rd16(r12 + 0x1c);
    t = t << 1;
    r13 = r13 + t;

    v = rd32(r12 + 0x18);
    if (v == 0) {
        r14 = 0x8c0af8fcu;
    } else if (v == 3) {
        r14 = 0x8c0af8d4u;
    } else if (v == 5) {
        r14 = 0x8c0af8e8u;
    }

    ret1 = rd32(fp);
    if (ret1 == 0) {
        args = make_args(fp + 4, r14, 0, 0);
        (void)tc_call(0x8c08e2e8u, &args);
    } else {
        args = make_args(r14, 0x8c0af910u, fp + 4, 0);
        (void)tc_call(0x8c08e2b8u, &args);
    }

    g = rd32(fp + 4);
    wr32(r13, g);
    g = rd32(fp + 8);
    wr32(r13 + 0x20, g);
    g = rd32(fp + 0xc);
    wr32(r13 + 0x40, g);
    g = rd32(fp + 0x10);
    wr32(r13 + 0x60, g);
    g = rd32(fp + 0x14);
    wr32(r13 + 0x80, g);

    return 0;
}
