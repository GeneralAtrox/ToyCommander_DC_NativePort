#include "tc_rt.h"

/* Builds the call frame: r[0..3] = r4..r7, s[k] = word at @(4k,r15) at the call. */
static TcArgs make_args(u32 sp, u32 a0, u32 a1, u32 a2)
{
    TcArgs a;
    u32 k;
    a.r[0] = a0;
    a.r[1] = a1;
    a.r[2] = a2;
    a.r[3] = 0u;
    for (k = 0u; k < 8u; k++) {
        a.fr[k] = 0.0f;
        a.s[k] = rd32(sp + 4u * k);
    }
    return a;
}

void fn_8c036898(s32 param_2)
{
    /* r15 after the prologue (5 pushes, add #-8) is 0x8cffdfe4. The pushes themselves are
       not written: the entry values of r10-r13 and PR are not visible through the runtime. */
    u32 p = (u32)param_2;
    u32 sp = 0x8cffdfe4u;
    u32 r13 = rd32(p + 268u);
    u32 r11 = 0u;
    u32 r10;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r5;
    u32 q;
    u32 ret;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    if (rd32(r13 + 324u) == 0u) {
        return;
    }

    wr32(sp, rd32(p + 264u));
    r10 = rd32(rd32(p + 256u));
    if (r10 == 12u && (rd32(p + 100u) & 0x20000u) == 0u) {
        wrf32(sp + 4u, rdf32(0x8c036980u));
    } else {
        TcArgs a = make_args(sp, rd32(sp) + 168u, 0u, 0u);
        wrf32(sp + 4u, tc_callf(0x8c0612e4u, &a));
    }

    {
        TcArgs a = make_args(sp, r13 + 552u, 0u, 0u);
        ret = tc_call(0x8c014c48u, &a);
    }
    wr32(r13 + 548u, ret);
    if ((s32)rd32(r13 + 548u) <= 0) {
        if ((rd32(p + 100u) & 0x10000u) == 0u) {
            wr32(r13 + 548u, r11);
            {
                TcArgs a = make_args(sp, r10, r13, 0u);
                tc_call(0x8c036830u, &a);
            }
            wr32(p + 100u, rd32(p + 100u) | 0x10000u);
        }
    }

    if ((rd32(p + 100u) & 1u) != 0u) {
        q = rd32(rd32(p + 268u) + 320u);
        if (q != 0u) {
            r2 = rd32(r13 + 544u);
            if ((s32)r2 > 0) {
                r1 = rd32(r13 + 548u);
                r3 = rd32(r13 + 544u);
                fr3 = (f32)(s32)r1;
                fr2 = (f32)(s32)r3;
                fr4 = fr3;
                fr3 = rdf32(0x8c036990u);
                fr4 = fr4 / fr2;
                if (fr3 > fr4) {
                    if (rd32(q + 552u) == 0u) {
                        wr32(q + 552u, rd32(0x8c0a76c4u));
                        wr32(q + 556u, r11);
                    }
                } else if (rd32(q + 552u) != 0u) {
                    wr32(q + 552u, r11);
                }
            }

            r5 = rd32(q + 552u);
            if (r5 != 0u && (s32)rd32(q + 556u) < 3) {
                r3 = rd32(q + 556u) * 1000u + r5;
                if (rd32(0x8c0a76c4u) >= r3) {
                    r1 = rd32(p + 264u);
                    wr32(sp, r1);
                    wr32(q + 556u, rd32(q + 556u) + 1u);
                    {
                        TcArgs a = make_args(sp, p, 0x40000002u, rd32(sp) + 36u);
                        tc_call(0x8c041cfeu, &a);
                    }
                }
            }
        }
    }

    fr3 = rdf32(0x8c036aacu);
    fr2 = rdf32(sp + 4u);
    if (fr3 > fr2) {
        r5 = r11;
    } else {
        r5 = 0x32u;
    }
    {
        /* tail call: r15 is back at the caller's frame (0x8cffe000) at the jmp */
        TcArgs a = make_args(0x8cffe000u, r13 + 552u, r5, 0u);
        tc_call(0x8c014c10u, &a);
    }
}
