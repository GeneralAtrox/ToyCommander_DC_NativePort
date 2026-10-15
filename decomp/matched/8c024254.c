#include "tc_rt.h"

/* Calls a callee with r4..r7 set as given and the words at sp+0..sp+28 as its stack arguments. */
static u32 call_tc(u32 sp, u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {{0}};
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    return tc_call(target, &args);
}

u32 fn_8c024254(s32 param_1)
{
    u32 sp = 0x8cffdfccu;
    u32 uVar27;
    u32 state;
    u32 st;
    u32 s0;
    u32 a4;
    u32 a5;
    u32 a6;
    u32 a7;
    u32 v;
    u32 p;
    u32 r7v;
    u32 g;
    u32 h;
    u32 old;
    u32 k;

    /* Prologue: frame locals. The register saves (r8-r13, PR) are not modelled. */
    wr32(sp + 0x10u, 0u);
    wr32(sp + 0x0cu, 0u);
    wr32(sp + 0x08u, 0u);
    wr32(sp + 0x04u, rd32(0x8c0a5ae0u));
    wr32(sp + 0x00u, rd32(0x8c0a76c4u));
    wr32(sp + 0x14u, rd32(0x8c0a7298u));
    uVar27 = rd32(0x8c0a5a6cu);
    state = rd32(0x8c0a5bacu);

    switch (param_1) {
    case 1:
        return call_tc(sp, 0x8c0234dau, 0x101u, 0u, 0x8c0a5bb0u, 2u);

    case 2:
        return call_tc(sp, 0x8c0234dau, 0x201u, 3u, 0x8c0a5bc0u, 2u);

    case 3:
        return call_tc(sp, 0x8c0234dau, 0x801u, 4u, 0x8c0a5bc4u, 2u);

    case 4:
        if (rd32(0x8c0df500u) == 0u) {
            return call_tc(sp, 0x8c0234dau, 0x1001u, 3u, 0x8c0a5bc8u, 2u);
        }
        return call_tc(sp, 0x8c0234dau, 0x1001u, 2u, 0x8c0a5bc8u, 2u);

    case 5:
        return call_tc(sp, 0x8c0234dau, 0x4001u, 4u, sp + 0x10u, 2u);

    case 6:
        wr32(0x8c0d221cu, 0x8c0a6118u);
        wr32(0x8c0d2220u, 0x31u);
        return call_tc(sp, 0x8c0234dau, 0x8001u, 0x31u, 0x8c0a6118u, 2u);

    case 7:
        return call_tc(sp, 0x8c0234dau, 0x10001u, 4u, sp + 0x0cu, 2u);

    case 8:
        wr32(0x8c0d221cu, 0x8c0a6118u);
        v = rd32(0x8c0a6134u);
        wr32(0x8c0d2220u, v);
        return call_tc(sp, 0x8c0234dau, 0x8001u, v, 0x8c0a5bbcu, 2u);

    case 9:
        if (rd32(sp + 0x04u) == 0u) {
            return 0xfffffffdu;
        }
        if ((uVar27 & 0x20000u) == 0u || rd32(0x8c0a5bacu) == 2u) {
            wr32(0x8c0a5bacu, 1u);
            a4 = rd32(0x8c0a5ae0u);
            a6 = rd32(0x8c0cdcbcu);
            a7 = rd32(0x8c0a76c4u);
            call_tc(sp, 0x8c0506fcu, a4, 0x8c0cdcd4u, a6, a7);
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x20000u);
            return 0xfffffffdu;
        }
        s0 = call_tc(sp, 0x8c05078cu, rd32(sp + 0x04u), rd32(sp + 0x00u), uVar27, 2u);
        if ((s0 & 1u) == 0u) {
            return 0xfffffffdu;
        }
        st = rd32(0x8c0a5bacu);
        if (st != 1u && st != 4u) {
            return 0xfffffffdu;
        }
        wr32(0x8c0a5bacu, 3u);
        a4 = rd32(0x8c0a5ae0u);
        a5 = rd32(0x8c0cdcc0u);
        a6 = rd32(0x8c0a76c4u);
        call_tc(sp, 0x8c05083eu, a4, a5, a6, 2u);
        return 0xfffffffdu;

    case 10:
        if (rd32(sp + 0x04u) == 0u) {
            return 0xfffffffdu;
        }
        if ((uVar27 & 0x20000u) == 0u) {
            return 0xfffffffdu;
        }
        if (state != 2u) {
            wr32(0x8c0a5bacu, 2u);
            a4 = rd32(0x8c0a5ae0u);
            a5 = rd32(0x8c0cdcb8u);
            a6 = rd32(0x8c0a76c4u);
            call_tc(sp, 0x8c05083eu, a4, a5, a6, 2u);
            return 0xfffffffdu;
        }
        a4 = rd32(sp + 0x04u);
        a5 = rd32(sp + 0x00u);
        s0 = call_tc(sp, 0x8c05078cu, a4, a5, uVar27, 2u);
        if ((s0 & 1u) == 0u) {
            return 0xfffffffdu;
        }
        wr32(0x8c0a5bacu, 0u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) & 0xfffdffffu);
        return 0xfffffffdu;

    case 11:
        wr32(0x8c0a5bacu, 0u);
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) & 0xfffdffffu);
        return 0xfffffffdu;

    case 12:
    case 13:
    case 14:
    case 15:
        if ((uVar27 & 0x20000u) == 0u) {
            return 0xfffffffdu;
        }
        if ((s32)state < 3) {
            return 0xfffffffdu;
        }
        a5 = ((u32)param_1 - 12u) * 4u;
        a5 = rd32(0x8c0cdcc4u + a5);
        a4 = rd32(sp + 0x04u);
        a6 = rd32(sp + 0x00u);
        call_tc(sp, 0x8c05083eu, a4, a5, a6, 2u);
        wr32(0x8c0a5bacu, 4u);
        return 0xfffffffdu;

    case 16:
        /* Four blocks, one pass: r7v keeps the last nonzero block value. */
        r7v = 0u;
        for (k = 0u; k < 4u; k++) {
            p = 0x8c0d5904u + k * 0x26cu;
            v = rd32(rd32(p + 0x220u) + 0x0cu);
            if (v != 0u) {
                r7v = v;
            }
        }
        if (r7v == 0u) {
            if ((uVar27 & 0x20000000u) != 0u) {
                return 0u;
            }
            wr32(0x8c0ce62cu, 1u);
            a4 = rd32(0x8c0a5ae4u);
            a6 = rd32(0x8c0ce60cu);
            a7 = rd32(0x8c0a76c4u);
            call_tc(sp, 0x8c0506fcu, a4, 0x8c0cdcd4u, a6, a7);
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x20000000u);
            return 0u;
        }
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) & 0xdfffffffu);
        g = rd32(0x8c0a72d4u);
        if (g != 0u) {
            wr32(rd32(g + 0x220u) + 0x0cu, 0u);
        }
        return 1u;

    case 17:
        return 0xfffffffdu;

    case 18:
        wr32(0x8c0a61b0u, 0u);
        st = rd32(0x8c0a5a6cu);
        if ((st & 4u) != 0u) {
            wr32(0x8c0a5a70u, rd32(0x8c0a76c4u) + rd32(0x8c0a5a74u));
            wr32(0x8c0a5a6cu, (rd32(0x8c0a5a6cu) & 0xfffffffbu) | 2u);
        } else {
            if ((st & 2u) != 0u) {
                if (rd32(0x8c0a76c4u) > rd32(0x8c0a5a70u)) {
                    return 0xfffffffdu;
                }
            }
        }
        if (rd32(0x8c0a5bd4u) == 0u) {
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 0x100001u);
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) & 0xffffff7fu);
            wr32(0x8c0a5bd4u, 1u);
            return 0u;
        }
        if ((rd32(0x8c0a5a6cu) & 0x100000u) != 0u) {
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 1u);
            return 0u;
        }
        wr32(0x8c0a5bd4u, 0u);
        return 1u;

    case 19:
        return call_tc(sp, 0x8c0234dau, 0x200001u, 0u, 0x8c0a5bb4u, 2u);

    case 20:
        return call_tc(sp, 0x8c0234dau, 0x400001u, 0u, 0x8c0a5bb8u, 2u);

    case 21:
        return call_tc(sp, 0x8c0334d0u, (u32)param_1, state, uVar27, 2u);

    case 22:
        h = call_tc(sp, 0x8c067a00u, rd32(sp + 0x14u), state, uVar27, 2u);
        if ((rd32(h + 0x04u) & 4u) == 0u) {
            return 0xffffffffu;
        }
        return call_tc(sp, 0x8c0234dau, 0x2000001u, 0u, sp + 0x08u, 2u);

    case 23:
        h = call_tc(sp, 0x8c067a00u, rd32(sp + 0x14u), state, uVar27, 2u);
        if ((rd32(h + 0x04u) & 4u) == 0u) {
            return 0xffffffffu;
        }
        return call_tc(sp, 0x8c0234dau, 0x4000001u, 0u, sp + 0x08u, 2u);

    case 24:
        wr32(0x8c0a5b08u, 4u);
        return call_tc(sp, 0x8c0234dau, 0x40000001u, 4u, 0x8c0a5b0cu, 2u);

    case 25:
        return call_tc(sp, 0x8c0234dau, 0x80000001u, 1u, sp + 0x0cu, 2u);

    case 26:
        if (rd32(0x8c0a5b50u) == 0u) {
            wr32(0x8c0a5b50u, rd32(sp + 0x00u));
            wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 1u);
            a4 = rd32(0x8c0a5ae0u);
            a6 = rd32(0x8c0cdcc0u);
            a7 = rd32(0x8c0a76c4u);
            call_tc(sp, 0x8c0506fcu, a4, 0x8c0cdcd4u, a6, a7);
            return 0u;
        }
        old = rd32(0x8c0a5b50u);
        if (rd32(sp + 0x00u) > old + 5000u) {
            wr32(0x8c0a5b50u, 0u);
            return 1u;
        }
        wr32(0x8c0a5a6cu, rd32(0x8c0a5a6cu) | 1u);
        return 0u;

    case 27:
        return call_tc(sp, 0x8c0234dau, 1u, 0u, 0x8c0a5bccu, 2u);

    case 28:
        wr32(0x8c0a5b74u, 1u);
        return call_tc(sp, 0x8c0234dau, 1u, 4u, 0x8c0a5bd0u, 2u);

    default:
        return 0xfffffffdu;
    }
}
