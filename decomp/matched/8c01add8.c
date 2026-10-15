#include "tc_rt.h"

static u32 call_8c039634(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(0x8c039634u, &a);
}

static void call_8c039b5c(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    (void)tc_call(0x8c039b5cu, &a);
}

static f32 call_8c04f16c(u32 r4, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a = { { r4, 0u, 0u, 0u }, { fr4, fr5, fr6, fr7, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_callf(0x8c04f16cu, &a);
}

void fn_8c01add8(s32 param_2, s32 param_3)
{
    u32 q = (u32)param_3;
    u32 d = (u32)param_2 * 620u + 0x8c0d5904u;
    u32 s = rd32(q + 0x10cu) + 0x244u;
    u32 v;
    u32 f;
    u32 flag;
    u32 off;
    u32 x4;
    u32 pv;
    u32 a4;
    u32 rem;
    u32 r9;
    u32 r12;
    s32 n;
    f32 fn;
    f32 res;

    if (rd32(s + 0x18u) == 0u) {
        return;
    }
    v = rd32(s + 0x18u);
    f = rd32(0x8c0a5544u);
    if ((f & 1u) == 0u) {
        off = ((f & 2u) == 0u) ? 0x18u : 0x1cu;
        x4 = rd32(d + 0x210u);
        flag = (rdf32(x4 + off) > rdf32(0x8c01ae84u)) ? 1u : 0u;
    } else {
        x4 = rd32(d + 0x220u);
        flag = ((rd32(x4 + 8u) & 0x80000u) != 0u) ? 1u : 0u;
    }

    if (flag != 0u && rd32(d + 0x230u) == 0u) {
        wr32(d + 0x230u, rd32(0x8c0a76c4u));
        wr32(d + 0x234u, rd32(0x8c0a76c4u));
        call_8c039b5c(q, s);
    } else if (flag == 0u && rd32(d + 0x230u) != 0u) {
        wr32(d + 0x230u, 0u);
    }

    if (rd32(d + 0x230u) != 0u) {
        pv = call_8c039634(v, rd32(s + 0x10u));
        a4 = rd32(0x8c0a76c4u) - rd32(d + 0x230u);
        rem = rd32(0x8c0a76c4u) - rd32(d + 0x234u);
        if (a4 > rd32(pv)) {
            n = (s32)(a4 - rd32(pv));
            fn = (f32)n;
            if (n < 0) {
                fn = fn + 4294967296.0f;
            }
            res = call_8c04f16c((u32)n,
                                (f32)(s32)rd32(pv + 4u),
                                (f32)(s32)rd32(pv + 0xcu),
                                (f32)(s32)rd32(pv + 8u),
                                fn);
            r12 = (u32)sh4_ftrc(res);
        } else {
            r12 = rd32(pv + 4u);
        }
        r9 = rem;
        if (r9 >= r12) {
            do {
                call_8c039b5c(q, s);
                r9 = r9 - r12;
                wr32(d + 0x234u, rd32(d + 0x234u) + r12);
            } while (r9 >= r12);
        }
    }
}
