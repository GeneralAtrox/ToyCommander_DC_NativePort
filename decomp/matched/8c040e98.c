#include "tc_rt.h"

s32 fn_8c040e98(u32 param_1)
{
    u32 r4 = param_1;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr3;
    TcArgs args = {0};

    if (r4 == 0xfffffffeu) {
        return (s32)rd32(0x8c0fc3a4u);
    }
    if (r4 == 0xffffffffu) {
        return 0;
    }

    if ((r4 & 0x20000000u) != 0) {
        r4 = (r4 - 1u) & 0xdfffffffu;
        r5 = r4 * 60u;
        r7 = 1u;
        r3 = rd32(0x8c0d6468u);
    } else {
        r7 = 0u;
        r4 = r4 - 1u;
        if ((r4 & 0x40000000u) == 0) {
            r6 = 0x8c0c73d8u;
        } else {
            r6 = 0x8c0c763cu;
            r4 = r4 & 0xbfffffffu;
        }
        r5 = r4 * 60u;
        r3 = rd32(r6 + 460u);
    }

    r5 = r5 + r3;
    fr3 = rdf32(r5 + 0x28u);

    if (fr3 == 0.0f && r7 == 0u) {
        args.r[0] = rd32(0x8c0dfc74u);
        args.r[1] = 0x8c09fb88u;
        args.r[2] = 0u;
        args.r[3] = 0u;
        (void)tc_call(0x8c0580b8u, &args);
        return 0;
    }

    return (s32)r5;
}
