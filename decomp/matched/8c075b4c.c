#include "tc_rt.h"

/* Call a callee with r4..r7 set, stack words @(0..28,sp) copied into s[], and r0..r3 in rlo[]. */
static u32 callx(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7,
                 u32 r0v, u32 r1v, u32 r2v, u32 r3v)
{
    TcArgs a;
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (k = 0u; k < 8u; k++) {
        a.fr[k] = 0.0f;
        a.s[k] = rd32(sp + 4u * k);
    }
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    a.rlo[2] = r2v;
    a.rlo[3] = r3v;
    return tc_call(target, &a);
}

void fn_8c075b4c(s32 param_1)
{
    /* P = r12 (param), S = r15 after prologue: 0x8cffe000 - 28 (saved regs) - 1336 (frame) */
    u32 P = (u32)param_1;
    u32 S = 0x8cffdaacu;
    u32 fd;
    u32 iv;
    u32 t;
    u32 res;
    u32 r8;
    u32 ptr;
    u32 bvar1;

    wr32(S + 4u, rd32(P + 0x200u));
    wr32(P + 0x208u, 0u);

    if (rd32(0x8c0a758cu) == 0u) {
        fd = callx(0x8c04d2c4u, S, 0x8c0a2770u, S + 0x324u, 0u, 0u, 0u, 0u, 0u, 0u);
    } else {
        fd = callx(0x8c04de22u, S, 0x8c0a2770u, S + 0x324u, 0u, 0u, 0u, 0u, 0u, 0u);
    }

    if (fd != 0xffffffffu) {
        iv = 0u;
        while (iv == 0u) {
            if ((rd32(S + 0x324u) & 0x10u) != 0u) {
                t = callx(0x8c067ed8u, S, S + 0x338u, 0x8c0a2778u, 0u, 0u, 0u, 0u, 0u, 0u);
                if (t != 0u) {
                    wr16(S + 0x438u, rd16(0x8c0a277cu));
                    (void)callx(0x8c0682e4u, S, S + 0x438u, S + 0x338u, 0u, 0u, 0u, 0u, 0u, 0u);
                    (void)callx(0x8c0682e4u, S, S + 0x438u, 0x8c0a2780u, 0u, 0u, 0u, 0u, 0u, 0u);
                    t = rd32(P + 0x214u);
                    (void)callx(0x8c075942u, S, P, S + 0x438u, t, 0u, 0u, 0u, 0u, 0u);
                    wr32(P + 0x208u, rd32(P + 0x208u) + 1u);
                }
            }
            if (rd32(0x8c0a758cu) == 0u) {
                iv = callx(0x8c04d30eu, S, fd, S + 0x324u, 0u, 0u, 0u, 0u, 0u, 0u);
            } else {
                iv = callx(0x8c04de9cu, S, fd, S + 0x324u, 0u, 0u, 0u, 0u, 0u, 0u);
            }
        }
        if (rd32(0x8c0a758cu) == 0u) {
            (void)callx(0x8c06ef32u, S, fd, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        } else {
            (void)callx(0x8c04dec6u, S, fd, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        }
    }

    if ((rd32(P + 0x21cu) & 0x10u) != 0u) {
        if ((s32)rd32(P + 0x208u) > 1) {
            wr32(0x8c1128b0u, rd32(P + 0x234u));
            t = rd32(P + 0x240u) + rd32(S + 4u) * rd32(P + 0x244u);
            res = rd32(P + 0x208u);
            (void)callx(0x8c094960u, S, t, res, 4u, 0x8c075928u, 0u, 0u, 0u, 0u);
        }
    }

    if ((rd32(P + 0x21cu) & 0x20u) != 0u) {
        wr32(0x8c1128b0u, rd32(P + 0x234u));
        for (r8 = rd32(S + 4u);
             (s32)r8 < (s32)(rd32(S + 4u) + rd32(P + 0x208u));
             r8 = r8 + 1u) {
            /* cf8: store-address and value for the 0x8c067e88 call */
            t = rd32(P + 0x240u) + r8 * rd32(P + 0x244u);
            res = rd32(t) + rd32(0x8c1128b0u) + 1u;
            (void)callx(0x8c067e88u, S, P + 0x240u, t, r8, 0u,
                        S + 0x438u, res, 0x8c1128b0u, 0x8c067e88u);

            res = callx(0x8c068320u, S, S + 0x438u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
            ptr = P + 0x100u;
            wr8(res + S + 0x437u, (u8)0u);
            wr32(S, S + 0x438u);

            if (rd8(ptr) == 0u) {
                wr32(S + 0x124u, rd32(0x8c0a2770u));
            } else {
                ptr = callx(0x8c04cb24u, S, ptr, S + 0x124u, 0u, 0u, 0u, 0u, 0u, 0u);
            }

            bvar1 = 0u;
            while (ptr != 0u) {
                wr32(S - 4u, S + 0x124u);
                (void)callx(0x8c04cc28u, S - 4u, S + 0x124u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
                wr32(S - 8u, S + 0x124u);
                t = rd32(S);
                (void)callx(0x8c04ce18u, S - 8u, S + 0x224u, 0u, t, 0x8c0a2774u,
                            0u, 0u, 0u, 0u);

                if (rd32(0x8c0a758cu) == 0u) {
                    t = callx(0x8c04d2c4u, S, S + 0x224u, S + 0x10u, 0u, 0u, 0u, 0u, 0u, 0u);
                } else {
                    t = callx(0x8c04de22u, S, S + 0x224u, S + 0x10u, 0u, 0u, 0u, 0u, 0u, 0u);
                }

                if (t != 0xffffffffu) {
                    if (rd32(0x8c0a758cu) == 0u) {
                        (void)callx(0x8c06ef32u, S, t, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
                    } else {
                        (void)callx(0x8c04dec6u, S, t, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
                    }
                    bvar1 = 1u;
                    break;
                }
                ptr = callx(0x8c04cb24u, S, ptr, S + 0x124u, 0u, 0u, 0u, 0u, 0u, 0u);
            }

            if (bvar1 != 0u) {
                u32 use92 = 1u;
                u32 wa;

                wr32(S, r8);
                if ((s32)r8 >= (s32)rd32(P + 0x254u)) {
                    u32 r4a = rd32(P + 0x250u);
                    u32 r5b = rd32(S) + 1u;
                    u32 r1a = (r4a * r5b + 0xfffu) & 0xfffff000u;
                    u32 r4f;

                    res = callx(0x8c067c64u, S, r4a, r5b, 0xfffff000u, 0xfffu,
                                r4a, r1a, r8, 0x8c067c64u);
                    t = rd32(P + 0x254u);
                    if (res == t) {
                        r4f = rd32(P + 0x24cu);
                    } else {
                        u32 k4;
                        u32 r6v;
                        u32 m;
                        u32 r6f;

                        k4 = callx(0x8c04f0ccu, S, res * rd32(P + 0x250u),
                                   0u, 0u, 0u, 0u, 0u, 0u, 0u);
                        wr32(S + 8u, k4);
                        if (k4 != 0u) {
                            r6v = rd32(P + 0x254u);
                            wr32(S + 0xcu, r6v);
                            if ((s32)res >= (s32)r6v) {
                                m = r6v;
                            } else {
                                m = res;
                            }
                            r6f = m * rd32(P + 0x250u);
                            t = rd32(S + 8u);
                            (void)callx(0x8c04efa8u, S, t, rd32(P + 0x24cu), r6f,
                                        0u, 0u, 0u, 0u, 0u);
                            (void)callx(0x8c04f102u, S, rd32(P + 0x24cu),
                                        0u, 0u, 0u, 0u, 0u, 0u, 0u);
                            wr32(P + 0x24cu, rd32(S + 8u));
                            wr32(P + 0x254u, res);
                            r4f = rd32(P + 0x24cu);
                        } else {
                            r4f = 0u;
                        }
                    }
                    use92 = (r4f != 0u) ? 1u : 0u;
                }

                if (use92 != 0u) {
                    wa = rd32(P + 0x24cu) + rd32(S) * rd32(P + 0x250u);
                } else {
                    wa = 0u;
                }
                wr32(wa, 0xffffff57u);
            }
        }
    }
}
