#include "tc_rt.h"

static f32 bits_to_f32(u32 b)
{
    union {
        u32 u;
        f32 f;
    } c;
    c.u = b;
    return c.f;
}

void fn_8c03a134(s32 param_2)
{
    u32 r8 = (u32)param_2;
    const u32 f = 0x8cffdfd0u; /* r15 in the body (frame below the saved registers) */
    const u32 g = 0x8c0a76c4u; /* global, literal pool 0x8c03a27c */
    u32 r9;
    u32 r10, r11, r12, r13;
    u32 r2, r3, r4v, r5, r6;
    u32 call0, u, v, x;
    s32 ftr;
    f32 fr0, fr1, fr2, fr3, fr4;
    int do_body;

    r10 = rd32(r8 + 0x10cu);
    r11 = rd32(r10 + 0x20cu);
    if (r11 == 0u) {
        return;
    }
    if (rd32(r11 + 8u) == 0u) {
        return;
    }

    r3 = rd32(r10 + 0x210u);
    wr32(f, r3);
    r12 = rd32(r8 + 0x108u);
    r13 = r12;
    {
        TcArgs a = {0};
        f32 t6 = rdf32(r13 + 0x20u);
        f32 t5 = rdf32(r13 + 0x14u);
        f32 t4 = rdf32(r13 + 0x8u);
        a.r[0] = r12 + 0xa8u;
        a.fr[0] = t4;
        a.fr[1] = t5;
        a.fr[2] = t6;
        fr0 = tc_callf(0x8c061394u, &a);
    }

    fr3 = 100.0f;
    fr0 = fr0 * fr3;
    r9 = 0x4000u;
    wrf32(f + 4u, fr0);
    if (0.0f > fr0) {
        r9 = 0xffffc000u;
        fr2 = rdf32(f + 4u);
        fr2 = -fr2;
        wrf32(f + 4u, fr2);
    }

    {
        TcArgs a = {0};
        r13 = rd32(f);
        r13 = rd32(r13 + 4u);
        r12 = rd32(r11 + 0xcu);
        a.r[0] = r8;
        call0 = tc_call(0x8c0104feu, &a);
    }
    wr32(f + 0xcu, call0);

    r2 = 1u;
    r3 = rd32(r10 + 0x214u);
    wr32(f + 0x10u, r3);
    wr32(f + 8u, r2);
    r3 = rd32(r11 + 8u);
    r11 = 5000u;
    wr32(f, r3);
    r10 = 0u;
    if (!((s32)r3 > 0)) {
        return;
    }

    for (;;) {
        do_body = 1;
        v = rd32(r12);
        if (v == 0xffffffffu) {
            do_body = 0;
        } else {
            fr2 = rdf32(r12 + 4u);
            if (!(fr2 > 0.0f)) {
                do_body = 0;
            }
        }

        if (do_body) {
            r3 = rd32(r12);
            r2 = rd32(f + 0xcu);
            x = r2 + r3 * 24u + 0x24u;
            wr32(f - 4u, x);
            {
                TcArgs a = {0};
                a.r[0] = r13;
                a.s[0] = x;
                u = tc_call(0x8c014aecu, &a);
            }
            wr16(x, (u16)u);

            r2 = rd32(f + 0x10u);
            r3 = rd32(f + 8u);
            if ((r2 & r3) != 0u) {
                fr3 = bits_to_f32(0x40490fdau);
                wr32(r13 + 0x14u, r10);
                fr2 = rdf32(r12 + 4u);
                fr1 = rdf32(f + 4u);
                fr2 = fr2 * fr3;
                r6 = rd32(r13 + 0xcu) + r9;
                fr1 = fr1 / fr2;
                fr2 = bits_to_f32(0x4622f983u);
                fr1 = fr1 * fr2;
                ftr = sh4_ftrc(fr1);
                r5 = (u32)ftr;
            } else {
                r2 = rd32(r13 + 0x14u);
                if (r2 == 0u) {
                    fr3 = bits_to_f32(0x40490fdau);
                    r3 = rd32(g);
                    fr2 = rdf32(r12 + 4u);
                    fr1 = rdf32(f + 4u);
                    fr2 = fr2 * fr3;
                    fr1 = fr1 / fr2;
                    fr2 = bits_to_f32(0x4622f983u);
                    wr32(r13 + 0x14u, r3);
                    fr1 = fr1 * fr2;
                    ftr = sh4_ftrc(fr1);
                    wr32(r13 + 0x18u, (u32)ftr);
                }

                r2 = rd32(r13 + 0x14u);
                r4v = rd32(g);
                r2 = r2 + 5000u;
                if (r4v > r2) {
                    r6 = rd32(r13 + 0xcu);
                    r5 = r10;
                } else {
                    r3 = rd32(r13 + 0x14u);
                    r4v = r4v - r3;
                    {
                        TcArgs a = {0};
                        a.rlo[0] = 5000u;
                        a.rlo[1] = r4v;
                        u = tc_call(0x8c067d18u, &a);
                    }
                    fr3 = (f32)(s32)u;
                    if ((s32)u < 0) {
                        fr2 = 4294967296.0f;
                        fr3 = fr3 + fr2;
                    }
                    r3 = rd32(r13 + 0x18u);
                    fr3 = -fr3;
                    fr4 = fr3;
                    fr2 = 1.0f;
                    fr4 = fr4 + fr2;
                    fr3 = (f32)(s32)r3;
                    r6 = rd32(r13 + 0xcu) + r9;
                    fr1 = fr3;
                    fr1 = fr1 * fr4;
                    r5 = (u32)sh4_ftrc(fr1);
                }
            }

            {
                TcArgs a = {0};
                a.r[0] = r13;
                a.r[1] = r5;
                a.r[2] = r6;
                (void)tc_call(0x8c014a74u, &a);
            }
        }

        r2 = rd32(f + 8u);
        r12 = r12 + 0xcu;
        r2 = r2 << 1;
        wr32(f + 8u, r2);
        r3 = rd32(f) - 1u;
        wr32(f, r3);
        r13 = r13 + 0x1cu;
        if (!((s32)r3 > 0)) {
            break;
        }
    }
}
