#include "tc_rt.h"

u32 fn_8c051e8c(u32 param_1)
{
    u32 r13 = param_1;
    u32 r4;
    u32 r5;
    u32 d;
    s32 q;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    TcArgs args = { { 0 }, { 0 } };

    if ((rd32(r13 + 0x18) & 0x2) != 0) {
        return 1;
    }

    if ((rd32(r13 + 0x18) & 0x8) == 0) {
        wr32(r13 + 0x18, 0x8);
        wr32(r13, rd32(0x8c0a76c4));
        wr32(r13 + 0x14, (rd32(r13 + 0x8) >> 24) & 0xff);
    }

    d = rd32(0x8c0a76c4) - rd32(r13);
    fr3 = (f32)(s32)d;
    if ((s32)d < 0) {
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }

    fr1 = rdf32(r13 + 0x10);
    fr1 = fr1 * fr3;
    q = sh4_ftrc(fr1);
    r4 = (u32)q;
    if (q > 255) {
        r4 = 255;
    }

    r5 = rd32(r13 + 0x8);
    r4 = ((r4 & 0xff) << 24) | (((r5 >> 16) & 0xff) << 16) | (((r5 >> 8) & 0xff) << 8) | (r5 & 0xff);
    wr32(r13 + 0x8, r4);

    args.r[0] = r13;
    tc_call(0x8c051fd8, &args);

    if (((rd32(r13 + 0x8) >> 24) & 0xff) != 0xff) {
        return 0;
    }
    wr32(r13 + 0x18, 0x2);
    return 1;
}
