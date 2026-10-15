#include "tc_rt.h"

/* Byte-swap a 32-bit value. */
static u32 bswap32(u32 x)
{
    return (x >> 24) | ((x >> 8) & 0x0000ff00u) | ((x << 8) & 0x00ff0000u) | (x << 24);
}

/* Big-endian 16-bit read assembled from bytes (as the original does). */
static u32 be16(u32 a)
{
    return ((u32)rd8(a) << 8) | (u32)rd8(a + 1u);
}

/* Big-endian 32-bit read assembled from bytes (as the original does). */
static u32 be32(u32 a)
{
    return ((u32)rd8(a) << 24) | ((u32)rd8(a + 1u) << 16) |
           ((u32)rd8(a + 2u) << 8) | (u32)rd8(a + 3u);
}

static TcArgs args3(u32 r4, u32 r5, u32 r6)
{
    TcArgs a;
    u32 i;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

static void call_f102(u32 p)
{
    TcArgs a;
    a = args3(p, 0u, 0u);
    (void)tc_call(0x8c04f102u, &a);
}

u32 fn_8c06ae88(u32 param_2, u32 param_3)
{
    u32 P = param_2;
    u32 Q = param_3;
    u32 S = 0x8cffdf78u; /* r15 after the prologue */
    u32 B;
    u32 END;
    u32 comm_sz;
    u32 numCh;

    wr16(S + 0x14u, 0u);
    wr32(S + 0x0cu, 0xffffffffu);
    wr32(S + 0x08u, 0xffffffffu);
    if (P == 0u || Q == 0u) {
        return 0u;
    }

    if (rd32(0x8c0da2b0u) != 0u) {
        B = P;
    } else {
        TcArgs a;
        if (rd8(P) == 0u) {
            return 0u;
        }
        a = args3(P, 0xffffffffu, 0u);
        B = tc_call(0x8c04ead0u, &a);
        if (B == 0u) {
            return 0u;
        }
    }

    if (rd32(B) != 0x4d524f46u || rd32(B + 4u) == 0u || rd32(B + 8u) != 0x46464941u) {
        if (rd32(0x8c0da2b0u) == 0u) {
            call_f102(B);
        }
        return 0u;
    }

    END = bswap32(rd32(B + 4u)) + B + 8u;
    wr32(S + 0x24u, END);
    wr32(S + 0x00u, B + 12u);
    comm_sz = bswap32(rd32(B + 16u));
    wr32(S + 0x20u, comm_sz);
    if (rd32(B + 12u) != 0x4d4d4f43u || comm_sz != 0x12u) {
        if (rd32(0x8c0da2b0u) == 0u) {
            call_f102(B);
        }
        return 0u;
    }

    /* COMM chunk */
    numCh = be16(B + 20u);
    wr16(S + 0x28u, (u16)numCh);
    {
        u32 nf = be32(B + 22u);
        u32 smp;
        u32 prod;
        u32 expo;
        u32 mh;
        u32 ml;

        wr32(Q + 0x10u, nf);
        wr32(Q + 0x10u, ((s32)nf >= 65532) ? 65532u : nf);
        smp = be16(B + 26u);
        wr32(Q + 0x08u, smp);
        prod = rd32(Q + 0x08u) * rd32(Q + 0x10u);
        if ((s32)prod < 0) {
            prod = prod + 7u;
        }
        wr32(Q + 0x0cu, (u32)(((s32)prod) >> 3));

        /* 80-bit extended sample rate at B+28 */
        expo = (((u32)rd8(B + 28u) & 0x7fu) << 8) | (u32)rd8(B + 29u);
        wr32(S + 0x04u, expo);
        mh = be32(B + 30u);
        wr32(S + 0x18u, mh);
        ml = be32(B + 34u);
        wr32(S + 0x1cu, ml);

        if (expo == 0u && mh == 0u && ml == 0u) {
            wrf32(S + 0x10u, 0.0f);
        } else if (expo == 0x7fffu) {
            wrf32(S + 0x10u, rdf32(0x8c0a3888u));
        } else {
            f32 fr2 = 2147483648.0f;
            f32 fr3;
            f32 fr4;
            f32 v1;
            f32 v2;
            u32 e1 = expo - 16414u;
            TcArgs a1;
            TcArgs a2;

            wr32(S + 0x04u, e1);
            fr3 = (f32)(s32)(mh + 0x80000000u);
            fr4 = fr3 + fr2;
            a1 = args3(e1, 0u, 0u);
            a1.fr[0] = fr4;
            v1 = tc_callf(0x8c094800u, &a1);
            wrf32(S + 0x10u, v1);

            fr3 = (f32)(s32)(ml + 0x80000000u);
            fr4 = fr3 + fr2;
            a2 = args3(e1 - 32u, 0u, 0u);
            a2.fr[0] = fr4;
            v2 = tc_callf(0x8c094800u, &a2);
            wrf32(S + 0x10u, v1 + v2);
        }

        {
            f32 val = rdf32(S + 0x10u);
            s32 iv;
            if ((rd8(B + 28u) & 0x80u) != 0u) {
                val = -val;
            }
            iv = sh4_ftrc(val);
            wr32(Q + 0x04u, (u32)iv);
        }

        if (numCh == 1u && (rd32(Q + 0x08u) == 16u || rd32(Q + 0x08u) == 8u)) {
            u32 cur = rd32(S + 0x00u) + rd32(S + 0x20u) + 8u;
            wr32(S + 0x00u, cur);
            wr32(S + 0x04u, be32(cur + 4u));

            for (;;) {
                u32 cs = rd32(S + 0x00u);
                u32 csz = rd32(S + 0x04u);
                u32 nxt;

                if (csz != 0u) {
                    u32 id = rd32(cs);
                    u32 dp = cs + 8u;

                    if (id == 0x444e5353u) {
                        /* SSND */
                        u32 p = dp;
                        u32 dp2 = p + 8u;
                        if (rd32(p) != 0u || rd32(p + 4u) != 0u) {
                            if (rd32(0x8c0da2b0u) == 0u) {
                                call_f102(B);
                            }
                            return 0u;
                        }
                        wr32(Q + 0x14u, dp2);
                        {
                            TcArgs a3 = args3(Q + 0x14u, Q + 0x0cu, Q);
                            (void)tc_call(0x8c049ec6u, &a3);
                        }
                        if (rd32(Q + 0x0cu) == 0u) {
                            if (rd32(0x8c0da2b0u) == 0u) {
                                call_f102(B);
                            }
                            return 0u;
                        }
                        if (rd32(Q + 0x08u) == 16u) {
                            u32 src = dp2;
                            u32 dst;
                            s32 cnt;
                            wr32(Q + 0x00u, 0u);
                            dst = rd32(Q + 0x14u);
                            cnt = (s32)rd32(Q + 0x10u);
                            while (cnt > 0) {
                                cnt = cnt - 1;
                                wr16(dst, (u16)be16(src));
                                dst = dst + 2u;
                                src = src + 2u;
                            }
                        } else {
                            TcArgs a4;
                            wr32(Q + 0x00u, 1u);
                            a4 = args3(rd32(Q + 0x14u), dp2, rd32(Q + 0x10u));
                            (void)tc_call(0x8c04efa8u, &a4);
                        }
                    } else if (id == 0x4b52414du) {
                        /* MARK */
                        u32 p = dp;
                        u32 nm = be16(p);
                        u32 i;
                        u32 dp3;
                        if (nm > 8u) {
                            nm = 8u;
                        }
                        wr16(S + 0x14u, (u16)nm);
                        dp3 = p + 2u;
                        for (i = 0u; i < nm; i++) {
                            u32 slot = S + 0x2cu + 8u * i;
                            u32 t;
                            wr32(slot, be16(dp3));
                            dp3 = dp3 + 2u;
                            wr32(slot + 4u, be32(dp3));
                            if (rd32(Q + 0x08u) == 16u) {
                                wr32(slot + 4u, rd32(slot + 4u) << 1);
                            }
                            dp3 = dp3 + 4u;
                            t = (u32)rd8(dp3) + 1u;
                            if ((t & 1u) != 0u) {
                                t = t + 1u;
                            }
                            dp3 = dp3 + (t & 0xffu);
                        }
                    } else if (id == 0x54534e49u) {
                        /* INST */
                        u32 R = dp;
                        if (rd16(R + 8u) != 0u) {
                            wr32(S + 0x0cu, be16(R + 10u));
                            wr32(S + 0x08u, be16(R + 12u));
                        }
                    }
                }

                nxt = rd32(S + 0x00u) + rd32(S + 0x04u) + 8u;
                wr32(S + 0x00u, nxt);
                wr32(S + 0x04u, be32(nxt + 4u));
                if (nxt >= rd32(S + 0x24u)) {
                    break;
                }
            }

            if (rd32(0x8c0da2b0u) == 0u) {
                call_f102(B);
            }
            return 1u;
        } else {
            if (rd32(0x8c0da2b0u) == 0u) {
                call_f102(B);
            }
            return 0u;
        }
    }
}
