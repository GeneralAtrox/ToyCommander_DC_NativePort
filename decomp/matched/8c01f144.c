#include "tc_rt.h"

void fn_8c01f144(s32 param_r4, f32 param_fr4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfe0u; /* r15 after the prologue; the r11-r13/PR saves sit above it */
    u32 r4;
    u32 idx;
    u32 q;
    u32 o;
    u32 v;
    u32 a;
    u32 b;
    u32 flags;
    u32 r4f;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wrf32(sp, param_fr4);
    if (param_r4 == 0) {
        return;
    }
    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    idx = (r4 - 1u) << 2;
    q = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + idx);
    o = rd32(q + 0x108u);
    v = rd32(rd32(q + 0x100u));
    if ((s32)v < 2) {
        return;
    }
    if ((s32)v < 5) {
        /* 0x8c01f25c */
        fr3 = rdf32(sp);
        wrf32(o + 0x28u, fr3);
    } else {
        flags = rd32(o + 0x30u);
        if ((flags & 1u) == 0) {
            r4f = 0;
        } else {
            if (rd32(o + 0x34u) != 0 && (rd8(o + 0x30u) & 1u) != 0) {
                /* 0x8c01f1ae */
                args.r[0] = sp + 4u;
                args.r[1] = o;
                args.r[2] = rd32(o + 0x34u) + 0xcu;
                tc_call(0x8c062d38u, &args);
                a = o + 0x24u;
                b = sp + 4u;
                fr6 = rdf32(a);
                fr8 = rdf32(b);
                fr7 = rdf32(a + 4u);
                fr9 = rdf32(b + 4u);
                fr6 = fr6 - fr8;
                fr5 = rdf32(a + 8u);
                fr4 = rdf32(b + 8u);
                fr7 = fr7 - fr9;
                fr5 = fr5 - fr4;
                wrf32(a + 8u, fr5);
                wrf32(a + 4u, fr7);
                wrf32(a, fr6);
                wr32(o + 0x30u, rd32(o + 0x30u) & 0xfffffffeu);
            }
            r4f = 1;
        }
        /* 0x8c01f1ec */
        fr3 = rdf32(sp);
        wrf32(o + 0x28u, fr3);
        if (r4f != 0 && rd32(o + 0x34u) != 0 && (rd8(o + 0x30u) & 1u) == 0) {
            /* 0x8c01f20a */
            args.r[0] = sp + 4u;
            args.r[1] = o;
            args.r[2] = rd32(o + 0x34u) + 0xcu;
            tc_call(0x8c062d38u, &args);
            a = o + 0x24u;
            b = sp + 4u;
            fr6 = rdf32(a);
            fr8 = rdf32(b);
            fr5 = rdf32(a + 4u);
            fr9 = rdf32(b + 4u);
            fr6 = fr6 + fr8;
            fr7 = rdf32(a + 8u);
            fr4 = rdf32(b + 8u);
            fr5 = fr5 + fr9;
            fr7 = fr7 + fr4;
            wrf32(a + 8u, fr7);
            wrf32(a + 4u, fr5);
            wrf32(a, fr6);
            wr32(o + 0x30u, rd32(o + 0x30u) | 1u);
        }
    }
    /* 0x8c01f262 */
    wr32(q + 0x68u, rd32(q + 0x68u) | 0x10u);
    if ((rd32(q + 0x64u) & 0x10u) == 0) {
        /* 0x8c01f274 */
        args.r[0] = q + 0xa4u;
        tc_call(0x8c04472au, &args);
    }
}
