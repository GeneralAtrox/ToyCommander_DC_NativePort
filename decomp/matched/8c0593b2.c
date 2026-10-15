#include "tc_rt.h"

void fn_8c0593b2(s32 param_1)
{
    /* r15 at entry is 0x8cffe000; three pushes (-12) and r15 += -256 give the local buffer in r12. */
    const u32 frame_top = 0x8cffe000u;
    u32 buf = frame_top - 12u - 256u;
    u32 r0;
    u32 r5;
    TcArgs a;
    TcArgs b;
    TcArgs c;
    TcArgs d;
    TcArgs e;

    a.r[0] = (u32)param_1 + 0x200u;
    a.r[1] = buf;
    a.r[2] = 0;
    a.r[3] = 0;
    r0 = tc_call(0x8c04cb24u, &a);
    if (r0 != 0) {
        b.r[0] = buf;
        b.r[1] = 0x8c0a09c0u;
        b.r[2] = 0;
        b.r[3] = 0;
        r0 = tc_call(0x8c04f7b0u, &b);
        if (r0 != 0) {
            if (rd8(buf) == 0x2a) {
                r5 = buf + 1u;
            } else {
                r5 = buf;
            }
            c.r[0] = (u32)param_1 + 0x300u;
            c.r[1] = r5;
            c.r[2] = 0;
            c.r[3] = 0;
            (void)tc_call(0x8c04c9d6u, &c);
        }
    }

    d.r[0] = (u32)param_1;
    d.r[1] = 0;
    d.r[2] = 0;
    d.r[3] = 0;
    (void)tc_call(0x8c04d170u, &d);

    e.r[0] = (u32)param_1;
    e.r[1] = 0;
    e.r[2] = 0;
    e.r[3] = 0;
    (void)tc_call(0x8c0592c0u, &e);
}
