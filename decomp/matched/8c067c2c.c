#include "tc_rt.h"

/* SHLD Rm,Rn: left by Rm[4:0] when Rm >= 0, logical right by -Rm when Rm < 0 (a count of 32 gives 0). */
static u32 shld(u32 v, u32 s)
{
    u32 c;

    if ((s & 0x80000000u) == 0) {
        return v << (s & 0x1f);
    }
    c = ((~s) & 0x1f) + 1;
    if (c >= 32) {
        return 0;
    }
    return v >> c;
}

u32 fn_8c067c2c(u32 param_r0, u32 param_r1, u32 param_r2)
{
    u32 a = param_r1 & 0xff;
    u32 b = (param_r1 >> 8) & 0xff;
    u32 n = 32 - a;
    u32 m = rd32(param_r2);
    u32 t = shld(param_r0, n);
    u32 r1v = shld(m, b) ^ t;
    u32 negn = 0 - n;
    u32 r0v;

    r1v = shld(r1v, negn);
    r0v = shld(t, negn);
    r1v = shld(r1v, n - b);
    r1v ^= m;
    wr32(param_r2, r1v);
    return r0v;
}
