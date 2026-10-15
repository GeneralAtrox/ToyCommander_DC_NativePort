#include "tc_rt.h"

/* Calls an original function whose only compared argument is r4; returns its r0. */
static u32 call_r4(u32 target, u32 r4)
{
    TcArgs args = {0};
    args.r[0] = r4;
    return tc_call(target, &args);
}

u32 fn_8c04d170(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry: saved r13 and PR take 8 bytes, the local buffer 256 more.
       The buffer starts at the frame base, which the original keeps in r13. */
    u32 buf = 0x8cffdef8u;
    TcArgs args = {0};
    u32 n;
    u8 ch;

    if (param_1 == 0) {
        return 0;
    }
    if (rd32(0x8c0a758cu) != 0) {
        if (call_r4(0x8c04d82eu, (u32)param_1) != 0) {
            return 0;
        }
        return 1;
    }

    args.r[0] = (u32)param_1;
    args.rlo[0] = buf;
    args.rlo[1] = (u32)param_1;
    tc_call(0x8c067e88u, &args);

    n = call_r4(0x8c068320u, buf);
    if (n > 2) {
        n = call_r4(0x8c068320u, buf);
        ch = rd8(buf + n - 1);
        if (ch != 0x5c && ch != 0x2f) {
            wr8(buf + n - 1, 0x5c);
            wr8(buf + n, 0);
        }
    }

    if (call_r4(0x8c06ee64u, buf) != 0) {
        return 0;
    }
    return 1;
}
