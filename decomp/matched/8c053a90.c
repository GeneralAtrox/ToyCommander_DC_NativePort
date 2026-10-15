#include "tc_rt.h"

void fn_8c053a90(u32 param_1)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}};
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 base;
    s32 t1;
    s32 t2;
    f32 f;

    if (rd32(0x8c0fc438) == 0) {
        wr32(0x8c0a89ac, 1);
    } else {
        wr32(0x8c0a89ac, 0);
    }

    if ((param_1 & 0x10) == 0) {
        wr32(0x8c0a779c, 0);
    } else {
        wr32(0x8c0a779c, 1);
    }

    (void)tc_call(0x8c0538a0, &a);
    (void)tc_call(0x8c0734a0, &a);

    r5 = rd32(0x8c11122c);
    r2 = rd32(0x8c111230);
    if ((s32)r2 > (s32)r5) {
        wr32(0x8c111230, r5 - 1);
    }
    r3 = rd32(0x8c111230);
    if ((s32)r3 < 0) {
        wr32(0x8c111230, 0);
    }

    (void)tc_call(0x8c073aee, &a);

    r4 = rd32(0x8c111ee8);
    r3 = rd32(0x8c111eec);
    if ((s32)r3 > (s32)r4) {
        wr32(0x8c111eec, r4 - 1);
    }
    r3 = rd32(0x8c111eec);
    if ((s32)r3 < 0) {
        wr32(0x8c111eec, 0);
    }

    (void)tc_call(0x8c07301c, &a);

    r2 = rd32(0x8c111eec);
    base = 0x8c111268 + (r2 << 6);

    f = rdf32(base + 0x38);
    t1 = sh4_ftrc(f);
    f = rdf32(base + 0x34);
    r6 = rd32(base + 0x3c);
    t2 = sh4_ftrc(f);

    a.r[0] = (u32)t2;
    a.r[1] = (u32)t1;
    a.r[2] = r6;
    (void)tc_call(0x8c0539bc, &a);
    return;
}
