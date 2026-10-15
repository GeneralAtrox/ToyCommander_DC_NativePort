#include "tc_rt.h"

/* jsr 0x8c040e98 with r4 = arg. Returns the callee's r0. */
static u32 call_8c040e98(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    return tc_call(0x8c040e98u, &args);
}

/* jsr 0x8c015920 with r4 = arg, fr4 = fr4, fr5 = fr5, fr6 = fr6. */
static void call_8c015920(u32 arg, f32 fr4, f32 fr5, f32 fr6)
{
    TcArgs args = {0};
    args.r[0] = arg;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    tc_call(0x8c015920u, &args);
}

void fn_8c03bd02(s32 param_r4, s32 param_r5)
{
    u32 base4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 r6;
    u32 c;
    u32 d;
    u32 e;
    u32 n;
    u32 i;
    u32 f;
    u32 r9;
    u32 ret;
    u32 p;
    u32 h;
    s32 cnt;
    f32 local0;
    f32 local1;
    f32 fr2;
    f32 fr3;

    r5 = rd32(r5 + 0x10c);
    r6 = rd32(r5 + 0x20c);
    c = rd32(r5 + 0x210);
    d = rd32(r6 + 0x4c);
    fr3 = rdf32(base4 + 0x74);
    local0 = fr3;
    fr3 = rdf32(0x8c03bd5c);
    fr2 = rdf32(base4 + 0x80);
    fr2 = fr2 + fr3;
    local1 = fr2;
    e = rd32(c + 0x24);
    n = rd32(d);
    i = 0;

    if ((s32)n > 0) {
        do {
            f = rd32(c + 0x20);
            if (i == f) {
                r9 = rd32(d + 0xc);
            } else {
                r9 = rd32(d + 0x8);
            }
            ret = call_8c040e98(r9);
            call_8c015920(ret, local0, local1, rdf32(0x8c03bee8));

            p = rd32(e);
            if (p != 0) {
                h = rd32(p + 0x10c);
                cnt = (s32)rd32(h + 0x11c);
                if (cnt > 0) {
                    ret = call_8c040e98((u32)cnt);
                    call_8c015920(ret, local0, local1, rdf32(0x8c03beec));
                }
            }

            fr2 = local0;
            fr3 = rdf32(0x8c03bef0);
            fr2 = fr2 + fr3;
            local0 = fr2;
            i = i + 1;
            e = e + 4;
            n = rd32(d);
        } while ((s32)i < (s32)n);
    }
}
