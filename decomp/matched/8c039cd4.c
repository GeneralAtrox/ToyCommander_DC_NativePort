#include "tc_rt.h"

static f32 sh4_fabs(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

void fn_8c039cd4(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 frame = 0x8cffdfecu; /* r15 after the prologue: 0x8cffe000 - 20 */
    u32 a, b, d, e, f, g, p, q, s, t, ret;
    f32 k, x;
    TcArgs args;

    a = rd32(base + 0x10c);
    b = rd32(a + 0x20c);
    if (b == 0) {
        return;
    }
    if ((rd32(b + 0x48) & 0x10) == 0) {
        return;
    }
    if (rd32(a + 0x214) == 0) {
        return;
    }

    d = rd32(base + 0x108);
    k = rdf32(0x8c039da8u);
    e = rd32(d + 0x38);
    x = sh4_fabs(rdf32(e + 0x146c));
    if (!(x > k)) {
        x = sh4_fabs(rdf32(e + 0x1470));
        if (!(x > k)) {
            return;
        }
    }

    f = rd32(a + 0x210);
    p = rd32(b + 0x5c);
    t = rd32(f + 0x30);
    g = rd32(t);
    wr32(frame, g);
    if (g != 0) {
        args.r[0] = g;
        args.r[1] = b;
        args.r[2] = e;
        args.r[3] = 0;
        args.fr[0] = 0.0f;
        args.fr[1] = 0.0f;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        args.s[0] = g;
        args.s[1] = 0;
        args.s[2] = 0;
        args.s[3] = 0;
        args.s[4] = 0;
        args.s[5] = 0;
        args.s[6] = 0;
        args.s[7] = 0;
        ret = tc_call(0x8c04b1e0u, &args);
        if (ret != 0) {
            return;
        }
    }

    q = rd32(p);
    if ((s32)q <= 0) {
        return;
    }

    s = rd32(base + 0x108);
    wr32(frame, s);
    q = rd32(p);
    args.r[0] = base;
    args.r[1] = q;
    args.r[2] = s + 0x24;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = s;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    ret = tc_call(0x8c041cfeu, &args);
    wr32(t, ret);
}
