#include "tc_rt.h"

u32 fn_8c01cae6(u32 param_1, u32 param_2, u32 param_3)
{
    u32 pos;
    u32 aligned;
    u32 pos2;
    u32 target;
    u32 result;
    s16 tag;
    s16 index;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    for (;;) {
        /* 8c01cafa: cursor = (cursor + 1) & ~1, then read the 16-bit tag there */
        pos = (rd32(param_1) + 1u) & 0xfffffffeu;
        wr32(param_1, pos);
        tag = (s16)rd16(pos);
        wr32(param_1, pos + 2u);
        if (tag != 162) {
            wr32(param_1, pos);
            return 0;
        }

        /* 8c01cb18: cursor = ((cursor + 3) & ~3) + 4, then read the 16-bit index */
        aligned = (pos + 5u) & 0xfffffffcu;
        wr32(param_1, aligned + 4u);
        pos2 = (aligned + 5u) & 0xfffffffeu;
        wr32(param_1, pos2);
        index = (s16)rd16(pos2);
        wr32(param_1, pos2 + 2u);

        /* function table at 0x8c0a57a4, entry index is index - 175 */
        target = rd32(0x8c0a57a4u + ((u32)((s32)index - 175) << 2));
        args.r[0] = param_1;
        args.r[1] = param_2;
        result = tc_call(target, &args);
        if (result == 0) {
            wr32(param_1, rd32(aligned) + aligned);
            continue;
        }

        args.r[0] = rd32(param_1);
        args.r[1] = param_3;
        result = tc_call(0x8c01e97cu, &args);
        if (result == 1) {
            return 1;
        }
    }
}
