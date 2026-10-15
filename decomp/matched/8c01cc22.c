#include "tc_rt.h"

u32 fn_8c01cc22(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    u32 p = param_r4;
    u32 a;
    u32 q;
    u32 s;
    u32 b;
    u32 c;
    u32 tmp;
    u32 idx;
    u32 target;
    u32 r0;
    s32 sval;
    TcArgs args = { { 0 }, { 0 } };
    TcArgs args2 = { { 0 }, { 0 } };

    for (;;) {
        a = rd32(p);
        q = (a + 1U) & 0xFFFFFFFEU;
        wr32(p, q);
        tmp = rd32(p);
        sval = (s16)rd16(q);
        wr32(p, tmp + 2U);

        if (sval != 162) {
            wr32(p, rd32(p) - 2U);
            return 0U;
        }

        s = rd32(p);
        b = (s + 3U) & 0xFFFFFFFCU;
        wr32(p, b + 4U);
        c = (rd32(p) + 1U) & 0xFFFFFFFEU;
        wr32(p, c);
        tmp = rd32(p);
        sval = (s16)rd16(c);
        wr32(p, tmp + 2U);

        idx = ((u32)sval + 0xFFFFFF51U) << 2;
        target = rd32(0x8c0a57bcU + idx);

        args.r[0] = p;
        args.r[1] = 0xFFFFFFFEU;
        args.r[2] = 162U;
        args.r[3] = 0U;
        args.fr[0] = param_fr4;
        r0 = tc_call(target, &args);

        if (r0 == 0U) {
            wr32(p, rd32(b) + b);
            continue;
        }

        args2.r[0] = rd32(p);
        args2.r[1] = param_r5;
        r0 = tc_call(0x8c01e97cU, &args2);
        if (r0 == 1U) {
            return 1U;
        }
    }
}
