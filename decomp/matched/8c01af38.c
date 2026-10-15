#include "tc_rt.h"

/* Calls 0x8c016980 with r4..r7 = (p2, r5, e, [g+0x14c]), then decrements the
 * counter at e+0x14. The original also pushes r9 (= 1) as a 5th, stack-passed
 * argument; that stack slot is not modelled here. */
static void call_016980(u32 p2, u32 r5, u32 e, u32 g)
{
    TcArgs a;
    a.r[0] = p2;
    a.r[1] = r5;
    a.r[2] = e;
    a.r[3] = rd32(g + 0x14cu);
    (void)tc_call(0x8c016980u, &a);
    wr32(e + 0x14u, rd32(e + 0x14u) - 1u);
}

void fn_8c01af38(s32 param_1, s32 param_2)
{
    u32 p2 = (u32)param_2;
    u32 g = (u32)param_1 * 0x26cu + 0x8c0d5904u;
    u32 slot = rd32(p2 + 0x10cu);
    u32 e = slot + 0x244u + 0x1cu * rd32(slot + 0x240u);
    u32 flags;
    u32 r5;
    u32 r7;
    u32 r8;
    u32 r13;
    u32 r4;
    u32 kind;
    u32 cnt;
    /* Stack frame base (original r15). Not available through tc_rt.h, so the
     * three local floats and the pointer passed to 0x8c0470e8 use this placeholder. */
    u32 sp = 0;
    f32 fr3;
    f32 fr4;
    f32 fr2;

    if (rd32(e + 0x18u) == 0) {
        return;
    }
    if (!(rd32(slot + 0x240u) == 1 && (rd32(p2 + 0x64u) & 0x08000000u) != 0) &&
        (s32)rd32(e + 0x14u) <= 0) {
        return;
    }

    flags = rd32(0x8c0a5544u);
    if ((flags & 1u) == 0) {
        r5 = rd32(g + 0x210u);
        if ((flags & 2u) == 0) {
            fr4 = rdf32(r5 + 0x1cu);
            r5 = 2;
        } else {
            fr4 = rdf32(r5 + 0x18u);
            r5 = 1;
        }
        fr3 = rdf32(0x8c01b068u);
        if (fr4 > fr3) {
            if ((rd32(g + 0x21cu) & r5) == 0) {
                wr32(g + 0x21cu, rd32(g + 0x21cu) | r5);
                r5 = 1;
            } else {
                r5 = 0;
            }
        } else {
            fr2 = rdf32(0x8c01b06cu);
            if (fr2 > fr4 && (rd32(g + 0x21cu) & r5) != 0) {
                wr32(g + 0x21cu, rd32(g + 0x21cu) & ~r5);
            }
            r5 = 0;
        }
    } else {
        r5 = rd32(rd32(g + 0x220u) + 0x0cu);
        r5 = ((r5 & 0x40000u) != 0) ? 1u : 0u;
    }
    if (r5 == 0) {
        return;
    }

    cnt = rd32(g + 0x238u);
    r13 = rd32(0x8c0a76c4u);
    r7 = 0;
    if (cnt != 0) {
        r5 = (rd32(slot + 0x240u) == 1) ? 0x96u : 0x1f4u;
        r5 = r5 + rd32(g + 0x238u);
        if (r13 < r5) {
            return;
        }
    }

    wr32(g + 0x238u, r13);
    if (rd32(slot + 0x20cu) != 0) {
        r5 = rd32(slot + 0x20cu);
        if ((rd32(r5 + 0x48u) & 0x8000u) != 0) {
            r7 = rd32(r5 + 0x88u);
        }
    }

    kind = rd32(slot + 0x240u);
    if (kind == 1) {
        TcArgs a;
        a.r[0] = p2;
        a.r[1] = e;
        a.r[2] = rd32(g + 0x14cu);
        a.r[3] = r7;
        (void)tc_call(0x8c03b820u, &a);
        return;
    }
    if (kind == 2) {
        r5 = (r7 != 0) ? rd32(r7) : 0u;
        call_016980(p2, r5, e, g);
        return;
    }
    if (kind == 3) {
        r13 = (r7 != 0) ? rd32(r7 + 0x4u) : 0u;
        r8 = rd32(p2 + 0x108u);
        if (r13 < rd32(rd32(r8 + 0x34u) + 0x40u)) {
            r4 = rd32(r8 + 0x44u) + 0x30u * r13;
        } else {
            r4 = 0;
        }
        if (r4 == 0) {
            return;
        }

        {
            TcArgs a;
            f32 x8 = rdf32(r8 + 0x24u);
            f32 x7 = rdf32(r4 + 0x24u);
            f32 x9 = rdf32(r8 + 0x28u);
            f32 x6 = rdf32(r4 + 0x28u);
            f32 x5 = rdf32(r8 + 0x2cu);
            f32 x4 = rdf32(r4 + 0x2cu);
            x8 = x8 + x7;
            x9 = x9 + x6;
            x5 = x5 + x4;
            wrf32(sp + 0x8u, x5);
            wrf32(sp + 0x4u, x9);
            wrf32(sp + 0x0u, x8);

            a.r[0] = p2;
            a.r[1] = sp;
            a.r[2] = r4;
            a.r[3] = sp;
            if (tc_call(0x8c0470e8u, &a) != 0) {
                a.r[0] = p2;
                a.r[1] = 0x40000006u;
                a.r[2] = r8 + 0x24u;
                a.r[3] = sp;
                (void)tc_call(0x8c041cfeu, &a);
            } else {
                call_016980(p2, r13, e, g);
            }
        }
    }
}
