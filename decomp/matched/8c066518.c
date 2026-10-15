#include "tc_rt.h"

u32 fn_8c066518(u32 param_1, u32 param_2)
{
    u32 r12 = 0;
    u32 r11 = 0;
    u32 r13 = param_1;
    u32 type;
    u32 mask;
    u32 entry;
    u32 flag;
    TcArgs args;

    if (r13 == 0 || param_2 == 0) {
        return r12;
    }

    do {
        type = rd32(r13 + 4);
        if (type == 2) {
            if ((rd32(0x8c0fc48cu) & rd32(r13 + 8)) != 0) {
                r12 |= rd32(r13);
            }
        } else if (type == 3) {
            entry = rd32(r13 + 12);
            entry = 0x8c0fd7c8u + entry * 48u;

            args.r[0] = 0;
            args.r[1] = param_2;
            args.r[2] = 0;
            args.r[3] = 0;
            args.fr[0] = 0.0f;
            args.fr[1] = 0.0f;
            args.fr[2] = 0.0f;
            args.fr[3] = 0.0f;
            args.fr[4] = 0.0f;
            args.fr[5] = 0.0f;
            args.fr[6] = 0.0f;
            args.fr[7] = 0.0f;
            tc_call(0x8c066ada, &args);

            flag = rd32(entry);
            mask = rd32(r13 + 8);
            if ((flag & mask) == mask) {
                r12 |= rd32(r13);
            }
        }
        r11 += 1;
        r13 += 16;
    } while (r11 < param_2);

    return r12;
}
