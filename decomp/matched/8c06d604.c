#include "tc_rt.h"

/* Call helper: r4..r7, stack words s0..s2, and r0..r2 for the SHC helpers. */
static u32 call_gen(u32 target, u32 r4, u32 r5, u32 r6, u32 r7,
                    u32 s0, u32 s1, u32 s2, u32 r0v, u32 r1v, u32 r2v)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = s0;
    a.s[1] = s1;
    a.s[2] = s2;
    a.rlo[0] = r0v;
    a.rlo[1] = r1v;
    a.rlo[2] = r2v;
    return tc_call(target, &a);
}

/* mov.b load (sign-extended into 32 bits). */
static u32 sx8(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

u32 fn_8c06d604(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 sp0 = 0x8cffe000u;
    u32 sp = sp0 - 0x44u;
    u32 r9 = 0x9000u;
    u32 r11 = 0u;
    u32 k = 0u;
    u32 v = 0u;
    u32 ret = 0u;
    u32 ra = 0u;
    u32 rb = 0u;
    u32 t = 0u;
    u32 prod = 0u;
    u32 flag = 0u;
    u32 sv = 0u;
    u32 use72a = 0u;

    /* prologue: saves of r13, r12, r11, r10, r9, r8 (PR is not reproducible and is not written) */
    wr32(sp0 - 0x04u, sh4_r(13));
    wr32(sp0 - 0x08u, sh4_r(12));
    wr32(sp0 - 0x0cu, sh4_r(11));
    wr32(sp0 - 0x10u, sh4_r(10));
    wr32(sp0 - 0x14u, sh4_r(9));
    wr32(sp0 - 0x18u, sh4_r(8));

    /* 8c06d61e: call 8c08e672 */
    wr32(sp + 0x0cu, r11);
    ra = rd32(r13 + 0x08u);
    rb = rd32(r13 + 0x14u);
    (void)call_gen(0x8c08e672u, ra, rb, r13 + 0xa0u, sp + 0x0cu, 0u, 0u, 0u, 0u, 0u, 0u);

    wr32(r13 + 0x94u, 0x1000u);
    wr32(r13 + 0x21cu, r11);
    wr32(r13 + 0x70u, 0xffffffffu);
    if ((rd8(r13 + 0xbau) & 0x40u) != 0u) {
        goto RET0;
    }
    if (rd32(r13 + 0x14u) == 0u) {
        goto RET0;
    }
    if (rd32(r13 + 0x18u) == 0u) {
        /* LAB_65a: call 8c08e22c(0, 0, 0x9000, 8, 2, 0) */
        wr32(sp - 0x04u, r11);
        wr32(sp - 0x08u, 2u);
        ret = call_gen(0x8c08e22cu, 0u, 0u, r9, 8u, 2u, r11, 0u, 0u, 0u, 0u);
        wr32(r13 + 0x18u, ret);
        if (ret != 0u) {
            /* LAB_676 loop: runs once (k = 0 and k = 4) */
            k = 0u;
            do {
                wr32(sp - 0x04u, r13 + 0x228u + k);
                ret = call_gen(0x8c04c164u, 0x12020u, 0u, 0u, 0u,
                               r13 + 0x228u + k, 0u, 0u, 0u, 0u, 0u);
                wr32(r13 + 0x228u + k, ret);
                v = rd32(r13 + 0x228u + k);
                wr32(r13 + 0x220u + k, (v + 0x1fu) & 0xffffffe0u);
                k += 4u;

                wr32(sp - 0x04u, r13 + 0x228u + k);
                ret = call_gen(0x8c04c164u, 0x12020u, 0u, 0u, 0u,
                               r13 + 0x228u + k, 0u, 0u, 0u, 0u, 0u);
                wr32(r13 + 0x228u + k, ret);
                v = rd32(r13 + 0x228u + k);
                wr32(r13 + 0x220u + k, (v + 0x1fu) & 0xffffffe0u);
                k += 4u;
            } while (k < 8u);
        }
    }

    /* LAB_6d2: call 8c08e59c */
    wr32(sp - 0x04u, sp + 0x08u);
    ra = rd32(r13 + 0x14u);
    ret = call_gen(0x8c08e59cu, ra, r13 + 0x5cu, r13 + 0x58u, sp + 0x04u,
                   sp + 0x08u, 0u, 0u, 0u, 0u, 0u);
    if (ret == 0u) {
        goto RET0;
    }

    /* LAB_6f6 */
    ra = ret;
    if (rd32(r13 + 0x1cu) == 0u) {
        ret = call_gen(0x8c08e13au, ra, 0xffffffffu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        wr32(r13 + 0x1cu, ret);
        if (ret == 0u) {
            goto RET0;
        }
    }

    /* LAB_710 */
    use72a = 0u;
    if (rd32(sp + 0x08u) == 1u) {
        ret = call_gen(0x8c067c64u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
                       rd32(r13 + 0x5cu), rd32(sp + 0x04u), 0u);
        if (ret == rd32(r13 + 0x58u)) {
            use72a = 1u;
        }
    }

    /* LAB_72a / LAB_780 (differ only in the third pushed word and the r7/fn-pointer choice) */
    sv = (use72a != 0u) ? 8u : 0x10u;
    wr32(sp - 0x04u, rd32(r13 + 0x58u));
    wr32(sp - 0x08u, rd32(r13 + 0x5cu));
    wr32(sp - 0x0cu, sv);
    wr32(sp, r13 + 0x220u);
    t = rd32(sp);
    ra = rd32(r13 + 0x18u);
    rb = rd32(t);
    v = rd32(t + 4u);
    ret = call_gen(0x8c08e1d0u, ra, rb, v, r9, sv,
                   rd32(r13 + 0x5cu), rd32(r13 + 0x58u), 0u, 0u, 0u);

    /* LAB_7a4 */
    if (rd32(r13 + 0x14u) != 0u) {
        /* LAB_7ac */
        ra = rd32(r13 + 0x1cu);
        rb = rd32(r13 + 0x220u);
        ret = call_gen(0x8c08e0eau, ra, rb, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        if ((s32)rd32(r13 + 0x1b4u) > 0) {
            /* LAB_7c0 */
            prod = rd32(r13 + 0x58u) * rd32(r13 + 0x1b4u);
            ret = call_gen(0x8c067c64u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
                           rd32(r13 + 0xa0u), prod, 0u);
            if ((s32)ret > 0) {
                /* LAB_7da */
                flag = ((rd8(r13 + 0xbau) & 0x40u) != 0u) ? 1u : 0u;
                wr32(sp, flag);
                wr8(r13 + 0xbau, (u8)(rd8(r13 + 0xbau) | 0x40u));
                (void)call_gen(0x8c06da5au, r13, ret, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
                (void)call_gen(0x8c067c2cu, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
                               rd32(sp), 0x901u, r13 + 0xb8u);
            }
        }
    }

    /* LAB_802: call 8c069bf8(r13+0x23c, r5<<17, 4, 2, 0) */
    wr32(sp - 0x04u, r11);
    ret = call_gen(0x8c069bf8u, r13 + 0x23cu, rd32(r13 + 0x5cu) << 17, 4u, 2u,
                   0u, 0u, 0u, 0u, 0u, 0u);
    if (ret == 0u) {
        goto L8e2;
    }

    /* LAB_81e */
    ret = call_gen(0x8c04a860u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    wr8(r13 + 0x238u, (u8)ret);
    if (sx8(r13 + 0x238u) == 0xffffffffu) {
        goto L8da;
    }

    /* LAB_832 */
    wr32(sp + 0x10u, r11);
    t = rd32(r13 + 0x58u);
    wr32(sp + 0x14u, t);
    wr32(sp + 0x1cu, 0x20000u);
    t = rd32(r13 + 0x23cu);
    wr32(sp + 0x24u, t);
    (void)call_gen(0x8c04a700u, sx8(r13 + 0x238u), sp + 0x10u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    (void)call_gen(0x8c04a7a0u, sx8(r13 + 0x238u), 0x7fu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    if (rd32(r13 + 0x5cu) == 1u) {
        /* 864 */
        (void)call_gen(0x8c04a758u, sx8(r13 + 0x238u), 0x40u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        wr32(r13 + 0x240u, r11);
        goto L920;
    }

    /* 8ac */
    (void)call_gen(0x8c04a758u, sx8(r13 + 0x238u), 0x7fu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    ra = r13 + 0x23cu;
    rb = rd32(ra) + 0x20000u;
    wr32(r13 + 0x240u, rb);
    ret = call_gen(0x8c04a860u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    wr8(r13 + 0x239u, (u8)ret);
    if (sx8(r13 + 0x239u) == 0xffffffffu) {
        /* 8d2 */
        (void)call_gen(0x8c04a6c6u, sx8(r13 + 0x238u), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
        goto L8da;
    }

    /* 8fc */
    t = rd32(r13 + 0x240u);
    wr32(sp + 0x24u, t);
    (void)call_gen(0x8c04a700u, sx8(r13 + 0x239u), sp + 0x10u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    (void)call_gen(0x8c04a7a0u, sx8(r13 + 0x239u), 0x7fu, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    (void)call_gen(0x8c04a758u, sx8(r13 + 0x239u), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    goto L920;

L8da:
    /* call 8c069e74(rd32(r13+0x23c)) */
    (void)call_gen(0x8c069e74u, rd32(r13 + 0x23cu), 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);

L8e2:
    wr32(r13 + 0x23cu, r11);
    wr32(r13 + 0x240u, r11);
    sh4_set_r(14, sh4_r(14));
    (void)call_gen(0x8c0580b8u, rd32(0x8c0dfc74u), 0x8c0a26dcu, 0u, 0u,
                   0u, 0u, 0u, 0u, 0u, 0u);
    goto RET0;

L920:
    wr32(r13 + 0x24cu, r11);
    wr32(r13 + 0x244u, r11);
    wr32(r13 + 0x248u, r11);
    goto RET0;

RET0:
    return 0u;
}
