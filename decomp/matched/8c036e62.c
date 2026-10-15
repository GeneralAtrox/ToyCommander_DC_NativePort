#include "tc_rt.h"

void fn_8c036e62(void)
{
    u32 p;
    u32 r13;
    u32 target;
    u32 next;
    TcArgs args;

    p = rd32(0x8c0c78a0);
    if (rd32(p + 512) != 0) {
        r13 = rd32(p + 504);
        while (r13 != 0) {
            target = rd32(r13 + 276);
            if (target != 0) {
                args.r[0] = r13;
                args.r[1] = 0;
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
                (void)tc_call(target, &args);
            }
            next = rd32(r13 + 268);
            r13 = rd32(next + 4);
        }
    }
}
