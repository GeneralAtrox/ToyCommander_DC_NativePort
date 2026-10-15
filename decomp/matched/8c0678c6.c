#include "tc_rt.h"

s32 fn_8c0678c6(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs call_a = {{0}};
    TcArgs call_b = {{0}};
    TcArgs call_c = {{0}};
    TcArgs call_d = {{0}};
    u32 r4;
    u32 r13;

    call_a.r[0] = param_1;
    call_a.r[1] = param_2;
    r4 = tc_call(0x8c0679aa, &call_a);
    if (r4 == 0) {
        return 0;
    }

    call_b.r[0] = r4;
    r13 = tc_call(0x8c04f0cc, &call_b);
    if (r13 == 0) {
        return 0;
    }

    call_c.r[0] = param_1;
    call_c.r[1] = param_2;
    call_c.r[2] = r13;
    call_c.r[3] = param_3;
    call_c.s[0] = param_4;
    r4 = tc_call(0x8c06784c, &call_c);
    if (r4 != 0) {
        return (s32)r13;
    }

    call_d.r[0] = r13;
    (void)tc_call(0x8c04f102, &call_d);
    return 0;
}
