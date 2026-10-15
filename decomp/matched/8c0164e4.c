#include "tc_rt.h"

void fn_8c0164e4(void)
{
    u32 r2;
    u32 r3;
    u32 r13;
    u32 p;
    u32 ret;
    f32 fr2;
    f32 fr3;
    TcArgs args = {0};

    r2 = rd32(0x8c0a76c4u);
    fr3 = (f32)(s32)r2;
    if ((s32)r2 < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr2 = rdf32(0x8c01655cu);
    fr3 = fr3 * fr2;
    r13 = (u32)sh4_ftrc(fr3) & 0xfu;
    r3 = rd32(0x8c0c6c88u);
    if (r13 == r3) {
        return;
    }
    wr32(0x8c0c6c88u, r13);
    p = rd32(0x8c0c6c84u);
    if (p == 0) {
        return;
    }
    if (r13 == 0) {
        r3 = rd32(0x8c0c6c8cu);
        wr32(p + 4, r3);
        r3 = rd32(0x8c0c6c8cu + 4);
        p = rd32(0x8c0c6c84u);
        wr32(p + 0x24, r3);
        return;
    }
    args.r[0] = 0x40000011u + r13;
    ret = tc_call(0x8c040e98u, &args);
    if (ret == 0) {
        return;
    }
    r2 = rd32(ret + 4);
    p = rd32(0x8c0c6c84u);
    wr32(p + 4, r2);
    r3 = rd32(ret + 0x24);
    p = rd32(0x8c0c6c84u);
    wr32(p + 0x24, r3);
}
