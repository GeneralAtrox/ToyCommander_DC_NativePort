#include "tc_rt.h"

u32 fn_8c04d1fe(void)
{
    TcArgs a = {0};
    u32 r0;
    u32 sp;

    /* sts.l PR,@-r15 then add r0,r15 with r0 = 0xffffff00 (-256) */
    sp = 0x8cffe000u - 4u;
    sp = sp + 0xffffff00u;

    if (rd32(0x8c0a758cu) == 0) {
        a.r[0] = sp;
        a.r[1] = 256u;
        r0 = tc_call(0x8c06ee38u, &a);
    } else {
        a.r[0] = sp;
        a.r[1] = 256u;
        r0 = tc_call(0x8c04d8bcu, &a);
    }

    if (r0 != 0u && rd32(0x8c0df714u) == 0u) {
        a.r[0] = 0x8c0df708u;
        a.r[1] = 256u;
        a.r[2] = 5u;
        r0 = tc_call(0x8c06ec10u, &a);
        if (r0 != 0u) {
            a.r[0] = 0x8c0df708u;
            a.r[1] = sp;
            r0 = tc_call(0x8c06ec80u, &a);
            return r0;
        }
    }

    return 0u;
}
