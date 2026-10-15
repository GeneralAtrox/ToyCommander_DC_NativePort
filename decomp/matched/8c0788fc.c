#include "tc_rt.h"

static f32 sh_fabs(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* jsr 0x8c04f16c: args fr4..fr7, returns fr0 */
static f32 call_f16c(f32 a4, f32 a5, f32 a6, f32 a7)
{
    TcArgs a = {0};
    a.fr[0] = a4;
    a.fr[1] = a5;
    a.fr[2] = a6;
    a.fr[3] = a7;
    return tc_callf(0x8c04f16cu, &a);
}

/* jsr 0x8c067f80: arg r4, returns r0 */
static u32 call_067f80(u32 r4v)
{
    TcArgs a = {0};
    a.r[0] = r4v;
    return tc_call(0x8c067f80u, &a);
}

/* jsr 0x8c08f1f2: args r4, r5, fr4..fr7 */
static void call_08f1f2(u32 r4v, u32 r5v, f32 a4, f32 a5, f32 a6, f32 a7)
{
    TcArgs a = {0};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.fr[0] = a4;
    a.fr[1] = a5;
    a.fr[2] = a6;
    a.fr[3] = a7;
    (void)tc_call(0x8c08f1f2u, &a);
}

/* common tail of the 0x100 and 0x10 paths */
static void tail_ab(u32 p, u32 sp, u32 r10)
{
    u32 r2 = rd32(p + 0x14u) & 0xfffffffeu;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    wr32(sp + 0x10u, r2);
    f6 = rdf32(sp + 0x4u);
    f7 = rdf32(sp + 0x28u);
    f5 = rdf32(sp + 0x24u);
    f4 = rdf32(sp + 0x20u);
    call_08f1f2(r2 & 0x00080001u, r10, f4, f5, f6, f7);
}

/* common tail of the 0x800 and 0x8000 paths (0x8c078b7c .. 0x8c078c84) */
static void tail_cd(u32 p, u32 sp, u32 r10)
{
    u32 r2 = rd32(p + 0x14u) & 0xfffffffeu;
    f32 f3 = 1.0f;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    wr32(sp + 0x10u, r2);
    f7 = rdf32(sp + 0xcu);
    f6 = rdf32(sp + 0x4u);
    f7 = f7 + f3;
    f6 = f6 + f3;
    f3 = -f3;
    f4 = rdf32(sp + 0x0u);
    f5 = rdf32(sp + 0x8u);
    f4 = f4 + f3;
    f5 = f5 + f3;
    call_08f1f2(r2 & 0x00080001u, r10, f4, f5, f6, f7);
}

void fn_8c0788fc(s32 param_3, u32 param_4)
{
    const u32 sp = 0x8cffdf9cu;
    const u32 p = (u32)param_3;
    const u32 q = param_4;
    u32 mode = 0u;
    u32 flags = 0u;
    u32 r10 = 0u;
    u32 r2v = 0u;
    u32 nv = 0u;
    u32 mv = 0u;
    u32 kv = 0u;
    u32 km = 0u;
    u32 rv = 0u;
    u32 o = 0u;
    f32 fr0 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;

    /* block at 0x8c07890c .. 0x8c078986 */
    fr3 = rdf32(q + 0x0u);
    wrf32(sp + 0x0u, fr3);
    fr3 = rdf32(q + 0x4u);
    wrf32(sp + 0x8u, fr3);
    fr3 = rdf32(q + 0x8u);
    wrf32(sp + 0x4u, fr3);
    fr3 = rdf32(q + 0xcu);
    fr7 = 0.0f;
    wrf32(sp + 0xcu, fr3);
    fr5 = rdf32(sp + 0x4u);
    fr6 = rdf32(sp + 0x0u);
    fr4 = fr6;
    fr3 = 1.0f;
    fr4 = fr4 + fr3;
    fr5 = fr5 + fr3;
    fr2 = rdf32(sp + 0xcu);
    fr2 = fr2 + fr3;
    fr3 = -fr3;
    wrf32(sp + 0x28u, fr2);
    fr2 = rdf32(sp + 0x8u);
    fr2 = fr2 + fr3;
    fr3 = 1.0f;
    fr3 = -fr3;
    wrf32(sp + 0x24u, fr2);
    fr2 = fr6;
    fr2 = fr2 + fr3;
    wrf32(sp + 0x20u, fr2);
    fr3 = rdf32(sp + 0x8u);
    fr2 = rdf32(sp + 0xcu);
    fr2 = fr2 - fr3;
    wrf32(sp + 0x38u, fr2);
    fr3 = rdf32(sp + 0x4u);
    fr3 = fr3 - fr6;
    wrf32(sp + 0x3cu, fr3);

    r10 = rd32(p + 0x38u);
    mode = rd32(p + 0x10u);

    if (mode == 0x100u) {
        /* 0x8c0789a6 */
        u32 pa = rd32(p + 0x30u);
        fr3 = rdf32(pa);
        wrf32(sp + 0x34u, fr3);
        fr3 = rdf32(p + 0x88u);
        wrf32(sp + 0x2cu, fr3);
        fr2 = rdf32(sp + 0x34u);
        if (fr2 > fr3) {
            /* 0x8c0789c2 */
            fr3 = rdf32(p + 0xdcu);
            wrf32(sp + 0x40u, fr3);
            fr3 = rdf32(sp + 0x2cu);
            fr7 = rdf32(sp + 0x34u);
            fr6 = rdf32(sp + 0x40u);
            fr7 = fr7 - fr3;
            fr6 = fr6 - fr3;
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x4u, fr0);
            tail_ab(p, sp, r10);
        }
    } else if (mode == 0x10u) {
        /* 0x8c078a04 */
        r2v = rd32(p + 0x28u);
        nv = rd32(r2v);
        wr32(sp + 0x1cu, nv);
        mv = rd32(p + 0x80u);
        wr32(sp + 0x10u, mv);
        if ((s32)nv > (s32)mv) {
            /* 0x8c078a1a */
            kv = rd32(p + 0xd4u);
            wr32(sp + 0x30u, kv);
            fr3 = (f32)(s32)(nv - mv);
            fr2 = (f32)(s32)(kv - mv);
            fr7 = fr3;
            fr6 = fr2;
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x4u, fr0);
            tail_ab(p, sp, r10);
        }
    } else if (mode == 0x800u) {
        /* 0x8c078a74 */
        r2v = rd32(p + 0x28u);
        nv = rd32(r2v);
        wr32(sp + 0x30u, nv);
        mv = rd32(p + 0x80u);
        wr32(sp + 0x1cu, mv);
        kv = rd32(p + 0xd4u);
        wr32(sp + 0x44u, kv);
        fr7 = 0.0f;
        wrf32(sp + 0x18u, fr7);
        wr32(sp + 0x10u, kv - mv);
        rv = call_067f80(kv - mv + 1u);
        if (rv != 0u) {
            /* 0x8c078a9e */
            fr3 = (f32)(s32)rv;
            fr4 = fr3;
            flags = rd32(p + 0x14u);
            if ((flags & 0x30u) == 0u) {
                fr3 = rdf32(sp + 0x3cu);
            } else {
                fr3 = rdf32(sp + 0x38u);
            }
            fr3 = fr3 / fr4;
            wrf32(sp + 0x18u, fr3);
        }
        /* 0x8c078aba */
        fr3 = rdf32(0x8c078c50u);
        fr2 = rdf32(sp + 0x18u);
        if (fr3 > fr2) {
            wrf32(sp + 0x18u, fr3);
        }
        /* 0x8c078aca */
        nv = rd32(sp + 0x30u);
        mv = rd32(sp + 0x1cu);
        flags = rd32(p + 0x14u);
        fr3 = (f32)(s32)(nv - mv);
        fr7 = fr3;
        if ((flags & 0x20u) != 0u) {
            /* 0x8c078adc */
            km = rd32(sp + 0x10u);
            fr2 = rdf32(sp + 0x18u);
            fr5 = rdf32(sp + 0x8u);
            fr3 = (f32)(s32)km;
            fr5 = fr5 + fr2;
            fr6 = fr3;
            fr4 = rdf32(sp + 0xcu);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0xcu, fr0);
            fr3 = rdf32(sp + 0x18u);
            wrf32(sp + 0x8u, fr0 - fr3);
        } else if ((flags & 0x10u) != 0u) {
            /* 0x8c078b08 */
            km = rd32(sp + 0x10u);
            fr2 = rdf32(sp + 0x18u);
            fr5 = rdf32(sp + 0xcu);
            fr3 = (f32)(s32)km;
            fr5 = fr5 - fr2;
            fr6 = fr3;
            fr4 = rdf32(sp + 0x8u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x8u, fr0);
            fr3 = rdf32(sp + 0x18u);
            wrf32(sp + 0xcu, fr0 + fr3);
        } else if ((flags & 0x8u) != 0u) {
            /* 0x8c078b36 */
            km = rd32(sp + 0x10u);
            fr2 = rdf32(sp + 0x18u);
            fr5 = rdf32(sp + 0x0u);
            fr3 = (f32)(s32)km;
            fr5 = fr5 + fr2;
            fr6 = fr3;
            fr4 = rdf32(sp + 0x4u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x4u, fr0);
            fr3 = rdf32(sp + 0x18u);
            wrf32(sp + 0x0u, fr0 - fr3);
        } else {
            /* 0x8c078b5a */
            km = rd32(sp + 0x10u);
            fr2 = rdf32(sp + 0x18u);
            fr5 = rdf32(sp + 0x4u);
            fr3 = (f32)(s32)km;
            fr5 = fr5 - fr2;
            fr6 = fr3;
            fr4 = rdf32(sp + 0x0u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x0u, fr0);
            fr3 = rdf32(sp + 0x18u);
            wrf32(sp + 0x4u, fr0 + fr3);
        }
        tail_cd(p, sp, r10);
    } else if (mode == 0x8000u) {
        /* 0x8c078b94 */
        fr3 = 1.0f;
        fr5 = rdf32(p + 0x88u);
        fr6 = rdf32(p + 0xdcu);
        fr6 = fr6 - fr5;
        r2v = rd32(p + 0x30u);
        fr8 = rdf32(r2v);
        fr2 = fr6;
        fr2 = fr2 + fr3;
        fr2 = sh_fabs(fr2);
        fr4 = fr2;
        fr7 = 0.0f;
        wrf32(sp + 0x14u, fr7);
        if (!(fr4 == 0.0f)) {
            /* 0x8c078bb4 */
            flags = rd32(p + 0x14u);
            if ((flags & 0x30u) == 0u) {
                fr2 = rdf32(sp + 0x3cu);
            } else {
                fr2 = rdf32(sp + 0x38u);
            }
            fr2 = fr2 / fr4;
            wrf32(sp + 0x14u, fr2);
        }
        /* 0x8c078bca */
        fr3 = rdf32(0x8c078c50u);
        fr2 = rdf32(sp + 0x14u);
        if (fr3 > fr2) {
            wrf32(sp + 0x14u, fr3);
        }
        fr7 = fr8;
        fr7 = fr7 - fr5;
        /* 0x8c078bdc */
        flags = rd32(p + 0x14u);
        if ((flags & 0x20u) != 0u) {
            /* 0x8c078be4 */
            fr3 = rdf32(sp + 0x14u);
            fr5 = rdf32(sp + 0x8u);
            fr5 = fr5 + fr3;
            fr4 = rdf32(sp + 0xcu);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0xcu, fr0);
            fr3 = rdf32(sp + 0x14u);
            wrf32(sp + 0x8u, fr0 - fr3);
        } else if ((flags & 0x10u) != 0u) {
            /* 0x8c078c08 */
            fr3 = rdf32(sp + 0x14u);
            fr5 = rdf32(sp + 0xcu);
            fr5 = fr5 - fr3;
            fr4 = rdf32(sp + 0x8u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x8u, fr0);
            fr3 = rdf32(sp + 0x14u);
            wrf32(sp + 0xcu, fr0 + fr3);
        } else if ((flags & 0x8u) != 0u) {
            /* 0x8c078c2e */
            fr5 = rdf32(sp + 0x0u);
            fr3 = rdf32(sp + 0x14u);
            fr5 = fr5 + fr3;
            fr4 = rdf32(sp + 0x4u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x4u, fr0);
            fr3 = rdf32(sp + 0x14u);
            wrf32(sp + 0x0u, fr0 - fr3);
        } else {
            /* 0x8c078c54 */
            fr3 = rdf32(sp + 0x14u);
            fr5 = rdf32(sp + 0x4u);
            fr5 = fr5 - fr3;
            fr4 = rdf32(sp + 0x0u);
            fr0 = call_f16c(fr4, fr5, fr6, fr7);
            wrf32(sp + 0x0u, fr0);
            fr3 = rdf32(sp + 0x14u);
            wrf32(sp + 0x4u, fr0 + fr3);
        }
        tail_cd(p, sp, r10);
    }

    /* 0x8c078c98 */
    flags = rd32(p + 0x14u);
    if ((flags & 0x01000000u) != 0u) {
        /* 0x8c078ca0 */
        fr10 = rdf32(sp + 0x0u);
        fr4 = rdf32(0x8c078ea4u);
        fr3 = rdf32(sp + 0x4u);
        fr3 = fr3 - fr10;
        fr0 = fr4;
        fr6 = fr10;
        fr5 = fr10;
        fr6 = fr0 * fr3 + fr6;
        fr0 = rdf32(sp + 0x8u);
        fr3 = rdf32(sp + 0xcu);
        fr9 = rdf32(0x8c078ea8u);
        fr3 = fr3 - fr0;
        fr8 = rdf32(0x8c078eacu);
        fr5 = fr5 + fr8;
        fr2 = fr3;
        fr3 = fr0;
        fr0 = fr4;
        fr3 = fr0 * fr2 + fr3;
        fr4 = fr6;
        fr4 = fr4 + fr9;
        fr7 = fr3;
        if (fr5 > fr4) {
            fr4 = fr5;
        }
        /* 0x8c078cdc */
        fr5 = fr7;
        fr5 = fr5 + fr9;
        fr9 = rdf32(sp + 0x8u);
        fr9 = fr9 + fr8;
        if (fr9 > fr5) {
            fr5 = fr9;
        }
        /* 0x8c078cec */
        fr10 = rdf32(0x8c078eb0u);
        fr9 = 1.0f;
        fr9 = fr9 + fr9;
        fr8 = rdf32(sp + 0x4u);
        fr8 = fr8 + fr10;
        fr6 = fr6 + fr9;
        fr7 = fr7 + fr9;
        if (fr6 > fr8) {
            fr6 = fr8;
        }
        /* 0x8c078d04 */
        fr8 = rdf32(sp + 0xcu);
        fr8 = fr8 + fr10;
        if (fr7 > fr8) {
            fr7 = fr8;
        }
        /* 0x8c078d10 */
        if (fr6 > fr4) {
            /* 0x8c078d14 */
            if (fr7 > fr5) {
                /* 0x8c078d18 */
                flags = rd32(p + 0x14u);
                o = flags | 1u;
                wr32(sp + 0x10u, o);
                call_08f1f2(o & 0x00080001u, r10, fr4, fr5, fr6, fr7);
            }
        }
    }

    /* 0x8c078d26 */
    flags = rd32(p + 0x14u);
    if ((flags & 0x40000000u) != 0u) {
        /* 0x8c078d2e */
        fr3 = rdf32(sp + 0x0u);
        wrf32(q + 0x0u, fr3);
        fr3 = rdf32(sp + 0x8u);
        wrf32(q + 0x4u, fr3);
        fr3 = rdf32(sp + 0x4u);
        wrf32(q + 0x8u, fr3);
        fr3 = rdf32(sp + 0xcu);
        wrf32(q + 0xcu, fr3);
    }
}
