#include "tc_rt.h"

void fn_8c0640e4(void)
{
    s32 n;
    u32 p;
    u32 q;
    u32 zero;

    n = (s32)rd32(0x8c0a84b4u);
    p = rd32(0x8c0fd670u);
    q = rd32(0x8c0fd674u);
    zero = 0;

    if (n > 0) {
        do {
            n = n - 1;
            wr32(p, zero);
            p = p + 0x60u;
        } while (n > 0);
    }

    n = (s32)rd32(0x8c0a84b8u);
    if (n > 0) {
        do {
            n = n - 1;
            wr32(q, zero);
            q = q + 0x5cu;
        } while (n > 0);
    }
}
