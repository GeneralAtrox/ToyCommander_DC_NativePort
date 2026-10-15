#include "tc_rt.h"

s32 fn_8c0591c8(void)
{
    TcArgs a = {0};
    u32 r13;
    u32 r0;

    a.r[0] = 0x5acu;
    r13 = tc_call(0x8c04f0cc, &a);
    if (r13 != 0) {
        a.r[0] = r13;
        a.r[1] = 0x5acu;
        tc_call(0x8c04eed8, &a);
        wr32(r13 + 0x598u, 0x70000008u);
        a.r[0] = 0x8cu;
        r0 = tc_call(0x8c04f0cc, &a);
        wr32(r13 + 0x554u, r0);
        if (r0 == 0) {
            a.r[0] = r13;
            tc_call(0x8c04f102, &a);
            return 0;
        }
    }
    return (s32)r13;
}
