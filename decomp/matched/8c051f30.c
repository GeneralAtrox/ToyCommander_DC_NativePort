#include "tc_rt.h"

u32 fn_8c051f30(u32 param_1)
{
    u32 p = param_1;
    u32 flags;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r6;
    f32 fr1;
    f32 fr3;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}};

    flags = rd32(p + 0x18);
    if ((flags & 1u) != 0) {
        return 1;
    }
    if ((flags & 4u) == 0) {
        wr32(p + 0x18, 4);
        wr32(p, rd32(0x8c0a76c4u));
        wr32(p + 0x14, (rd32(p + 8) >> 24) & 0xff);
    }
    r4 = rd32(0x8c0a76c4u) - rd32(p);
    fr3 = (f32)(s32)r4;
    if ((s32)r4 < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr1 = rdf32(p + 0x10);
    fr1 = fr1 * fr3;
    r4 = (u32)sh4_ftrc(fr1);
    if ((s32)r4 > 0) {
        r2 = (rd32(p + 8) >> 24) & 0xff;
        r4 = r2 - r4;
        if ((s32)r4 < 0) {
            r4 = 0;
        }
        r6 = rd32(p + 8);
        r4 = ((r4 & 0xff) << 24) | (((r6 >> 16) & 0xff) << 16) |
             (((r6 >> 8) & 0xff) << 8) | (r6 & 0xff);
        wr32(p + 8, r4);
        wr32(p, rd32(0x8c0a76c4u));
    }
    args.r[0] = p;
    tc_call(0x8c051fd8u, &args);
    r3 = (rd32(p + 8) >> 24) & 0xff;
    if (r3 == 0) {
        wr32(p + 0x18, 1);
        return 1;
    }
    return 0;
}
