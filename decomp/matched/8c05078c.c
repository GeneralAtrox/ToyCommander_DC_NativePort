#include "tc_rt.h"

u32 fn_8c05078c(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 r12 = (u32)param_1;
    u32 r13;
    u32 p;
    u32 q;
    u32 p18;
    u32 n;
    u32 base;

    if (r12 == 0) {
        return 0;
    }
    r13 = rd32(r12 + 0x38);
    if (r13 == 0) {
        return 0;
    }
    if (rd32(r13 + 0x5c) == 0) {
        return 0;
    }
    if (param_2 < rd32(r13 + 0x4c)) {
        wr32(r13 + 0x4c, param_2);
        return 0;
    }

    p = rd32(r12 + 0x34);
    if (p == 0) {
        wr32(r13 + 0x38, rd32(r13 + 0x3c));
    } else {
        q = rd32(r13 + 0x3c);
        p18 = rd32(p + 0x18);
        if (q >= p18) {
            wr32(r13 + 0x38, p18);
        } else {
            wr32(r13 + 0x38, q);
        }
    }

    args.r[0] = r13;
    args.r[1] = param_2;
    tc_call(0x8c06f78c, &args);

    args.r[0] = r13;
    args.r[1] = r12;
    tc_call(0x8c06fbc0, &args);

    p = rd32(r12 + 0x34);
    if (p == 0) {
        return rd32(r13);
    }
    n = rd32(r13 + 0x38);
    if (n >= rd32(p + 0x18)) {
        return rd32(r13);
    }

    base = rd32(r13 + 0x44) + 0x20 + n * 0x18;
    while (n < rd32(rd32(r12 + 0x34) + 0x18)) {
        args.r[0] = base;
        tc_call(0x8c050fc0, &args);
        n = n + 1;
        base = base + 0x18;
    }
    return rd32(r13);
}
