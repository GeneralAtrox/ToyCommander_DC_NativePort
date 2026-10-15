#include "tc_rt.h"

/* Argument block for one call. r4..r6 are the integer arguments. fr5 and fr7 are
 * the float arguments the original's callees read; the other fr registers are not
 * compared by any callee. */
static TcArgs targs(u32 r4, u32 r5, u32 r6, f32 fr5, f32 fr7)
{
    TcArgs t;

    t.r[0] = r4;
    t.r[1] = r5;
    t.r[2] = r6;
    t.r[3] = 0;
    t.fr[0] = 0.0f;
    t.fr[1] = fr5;
    t.fr[2] = 0.0f;
    t.fr[3] = fr7;
    t.fr[4] = 0.0f;
    t.fr[5] = 0.0f;
    t.fr[6] = 0.0f;
    t.fr[7] = 0.0f;
    return t;
}

void fn_8c01ba36(void)
{
    /* r15 at entry. Its value is not exposed by tc_rt.h. */
    u32 frame = 0x8cfff000u;
    /* r8: pointer to the current 0x26c-byte record, starts at 0x8c0d5904. */
    u32 r8 = 0x8c0d5904u;
    /* [frame+4]: loop index. */
    u32 idx;
    /* [frame+0]: record pointer a. [frame+0xc]: b. [frame+8]: c1. */
    u32 a = 0;
    u32 b = 0;
    u32 c1 = 0;
    u32 d = 0;
    u32 tag = 0;
    /* r11: return value of the 0x8c034978 call. */
    u32 ret34 = 0;
    u32 flag = 0;
    f32 fr0 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    /* fr7 is only set on the tag 11 path. Before that it is the caller's value, which tc_rt.h cannot read. */
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;
    /* [frame+0x10] and [frame+0x14]. */
    f32 slot10 = 0.0f;
    f32 slot14 = 0.0f;
    TcArgs ta;

    for (idx = 0; idx < 4; idx++, r8 += 0x26c) {
        if ((rd32(r8) & 0xb) == 0) {
            continue;
        }
        a = rd32(r8 + 0x84);
        if (a == 0) {
            continue;
        }
        b = rd32(a + 0x10c);
        if (rd32(b + 0x158) != 0) {
            continue;
        }

        c1 = rd32(r8 + 0x220);
        d = rd32(a + 0x108);
        tag = rd32(rd32(a + 0x100));
        ret34 = 0;

        if (tag == 10) {
            /* 0x8c01bac0 */
            slot10 = rdf32(d + 0x138);
            ta = targs(d + 0xa8, 0, 0, fr5, fr7);
            fr0 = tc_callf(0x8c0612e4u, &ta);
            slot14 = fr0;
            /* 0x8c01bb3c */
            ta = targs(b + 0xd8, d, 12000, fr5, fr7);
            ret34 = tc_call(0x8c034978u, &ta);
        } else if (tag == 11) {
            /* 0x8c01baea */
            slot10 = rdf32(d + 0x140);
            ta = targs(b + 0xd8, d + 0xa8, 0, fr5, fr7);
            fr0 = tc_callf(0x8c0612ccu, &ta);
            fr10 = fr0;
            fr6 = rdf32(b + 0xd8);
            fr9 = rdf32(d + 0xa8);
            fr7 = rdf32(b + 0xdc);
            fr8 = rdf32(d + 0xac);
            fr4 = rdf32(b + 0xe0);
            fr5 = rdf32(d + 0xb0);
            fr10 = -fr10;
            fr0 = fr10;
            fr5 = fr0 * fr4 + fr5;
            fr8 = fr0 * fr7 + fr8;
            fr9 = fr0 * fr6 + fr9;
            wrf32(frame + 0x20, fr5);
            wrf32(frame + 0x1c, fr8);
            wrf32(frame + 0x18, fr9);
            ta = targs(frame + 0x18, 0, 0, fr5, fr7);
            fr0 = tc_callf(0x8c0612e4u, &ta);
            slot14 = fr0;
            /* 0x8c01bb3c */
            ta = targs(b + 0xd8, d, 10000, fr5, fr7);
            ret34 = tc_call(0x8c034978u, &ta);
        } else if (tag == 12) {
            /* 0x8c01bb74 */
            slot10 = rdf32(d + 0x138);
            ta = targs(d + 0xa8, 0, 0, fr5, fr7);
            fr0 = tc_callf(0x8c0612e4u, &ta);
            slot14 = fr0;
            ta = targs(b + 0xd8, d, 5000, fr5, fr7);
            ret34 = tc_call(0x8c034978u, &ta);
        }

        /* 0x8c01bb9c */
        flag = 0;
        if ((rd32(a + 0x64) & 2) != 0) {
            flag = 1;
        } else if (ret34 == 1 && slot10 == 0.0f) {
            f32 mag = slot14;

            if (mag < 0.0f) {
                mag = -mag;
            }
            if (rdf32(0x8c01bbe8u) > mag) {
                ta = targs(a, 0, 0, fr5, fr7);
                if (tc_call(0x8c03b33eu, &ta) != 0) {
                    flag = 1;
                }
            }
        }
        wr32(r8 + 8, flag);

        /* 0x8c01bbf4 */
        if ((rd32(c1 + 0xc) & 0x20000) != 0 && rd32(r8 + 8) == 1) {
            u32 rv3;

            /* 0x8c01bc06 */
            ta = targs(idx, 0, 0, fr5, fr7);
            rv3 = tc_call(0x8c03d4e4u, &ta);
            a = rv3;
            if (rv3 == 0) {
                continue;
            }
            /* 0x8c01bc14 */
            if (rv3 != rd32(r8 + 0x84)) {
                ta = targs(rd32(r8 + 0x214), 0, 0, fr5, fr7);
                (void)tc_call(0x8c066e1au, &ta);
            }
            /* 0x8c01bc26 */
            wr32(r8 + 0x84, a);
            b = rd32(a + 0x10c);
        }

        /* 0x8c01bc34 */
        fr4 = rdf32(0x8c01bcc8u);
        fr5 = 0.0f;
        if ((rd32(a + 0x64) & 2) != 0) {
            /* 0x8c01bdbc */
            if (rd32(r8 + 0x224) == 0) {
                /* 0x8c01bdc6 */
                if (rd32(b + 0x2b8) == 0) {
                    wr32(b + 0x2b8, 1);
                }
                /* 0x8c01bdd8 */
                wr32(r8 + 0x23c, 0);
                wr32(r8 + 0x240, 0xffffffffu);
                wrf32(r8 + 0x254, fr5);
                wrf32(r8 + 0x24c, fr4);
                wr32(r8 + 0x224, rd32(0x8c0a76c4u));
                wr32(r8 + 0x230, 0);
                wr32(r8 + 0x238, 0);
            } else if (rd32(0x8c0a76c4u) > rd32(r8 + 0x224) + 3500u) {
                /* 0x8c01be0a */
                u32 rv5;

                ta = targs(idx, 0, 0, fr5, fr7);
                rv5 = tc_call(0x8c03d4e4u, &ta);
                if (rv5 != 0) {
                    if (rv5 == a) {
                        /* 0x8c01be1a */
                        wr32(r8 + 0x224, rd32(0x8c0a76c4u));
                    } else {
                        /* 0x8c01be22 */
                        wr32(r8 + 0x224, 0);
                        wr32(r8 + 0x84, rv5);
                    }
                }
            }
        } else {
            /* 0x8c01bc4a */
            u32 cnt = 0;
            u32 cls = 0;
            u32 z;
            u32 x;
            u32 dsp;

            if ((rd32(c1 + 8) & 0x400) != 0) {
                cnt++;
            }
            if ((rd32(c1 + 8) & 0x800) != 0) {
                cnt++;
            }
            if ((rd32(c1 + 8) & 0x1000) != 0) {
                cnt++;
            }
            if ((rd32(c1 + 8) & 0x2000) != 0) {
                cnt++;
            }
            if (cnt == 1) {
                /* 0x8c01bc86 */
                z = rd32(c1 + 0xc);
                if ((z & 0x400) != 0) {
                    cls = 1;
                } else if ((z & 0x800) != 0) {
                    cls = 2;
                } else if ((z & 0x1000) != 0) {
                    cls = 3;
                } else if ((z & 0x2000) != 0) {
                    cls = 4;
                }
                if (cls != 0) {
                    /* 0x8c01bcda */
                    wr32(r8 + 0x23c, 0);
                    wr32(r8 + 0x240, 0xffffffffu);
                    wrf32(r8 + 0x254, fr5);
                    wrf32(r8 + 0x24c, fr4);
                    if (rd32(b + 0x2b4) == cls) {
                        if ((s32)rd32(b + 0x2b8) >= 2) {
                            wr32(b + 0x2b8, 0);
                        } else {
                            wr32(b + 0x2b8, rd32(b + 0x2b8) + 1);
                        }
                    } else {
                        wr32(b + 0x2b4, cls);
                    }
                }
            }

            /* 0x8c01bd1a */
            ta = targs(a, 0, 0, fr5, fr7);
            if (tc_call(0x8c03b8bau, &ta) != 0) {
                /* 0x8c01bd24 */
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01b900u, &ta);
            } else {
                /* 0x8c01bd2e */
                if ((rd32(c1 + 0xc) & 0x8000) != 0) {
                    ta = targs(idx, 0, 0, fr5, fr7);
                    (void)tc_call(0x8c03d738u, &ta);
                }
                /* 0x8c01bd3e */
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01add8u, &ta);
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01af38u, &ta);
            }

            /* 0x8c01bd4a */
            x = rd32(r8 + 0x210);
            ta = targs(x + 0xc, x + 0x10, 0, fr5, fr7);
            (void)tc_call(0x8c01ac9au, &ta);
            x = rd32(r8 + 0x210);
            ta = targs(x + 0xc, x + 0x10, 0, fr5, fr7);
            (void)tc_call(0x8c01ac18u, &ta);

            dsp = rd32(r8 + 0x88);
            if (dsp == 1) {
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01b21cu, &ta);
            } else if (dsp == 2) {
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01b460u, &ta);
            } else if (dsp == 3) {
                ta = targs(idx, a, 0, fr5, fr7);
                (void)tc_call(0x8c01b6d4u, &ta);
            }
        }
    }
}
