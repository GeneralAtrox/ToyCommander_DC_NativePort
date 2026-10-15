#include "tc_rt.h"

u32 fn_8c07c2b4(s32 param_r4)
{
    TcArgs a = {0};
    u32 sp0 = 0x8cffe000u;
    u32 sp = sp0 - 0x2cu;
    u32 lc = sp0 - 0x20u;
    u32 local20;
    u32 st;
    u32 p;
    u32 resv;
    u32 st2;
    u32 obj;
    u32 p2;

    /* prologue: save r13..r8 and PR */
    wr32(sp0 - 0x04u, sh4_r(13));
    wr32(sp0 - 0x08u, sh4_r(12));
    wr32(sp0 - 0x0cu, sh4_r(11));
    wr32(sp0 - 0x10u, sh4_r(10));
    wr32(sp0 - 0x14u, sh4_r(9));
    wr32(sp0 - 0x18u, sh4_r(8));
    wr32(sp0 - 0x1cu, 0u);

    local20 = (u32)param_r4;
    if (local20 == 0u) {
        local20 = rd32(0x8c1128b8u);
    }
    wr32(lc, local20);
    wr32(0x8c0ad6c0u, 1u);
    st = (u32)rd8(0x8c0ad6d0u);
    p = rd32(0x8c1128f0u);

    if (st == 1u || st == 2u || st == 3u) {
        if (p != 0u) {
            wr32(0x8c1128c4u, p);
            wr32(0x8c0ad6a0u, 0xffffffffu);
        } else {
            s32 r6v;
            s32 r5v;
            u32 r0v;
            f32 fyv = rdf32(0x8c0a7808u);
            f32 fxv;
            r6v = sh4_ftrc(fyv);
            fxv = rdf32(0x8c0a7804u);
            r5v = sh4_ftrc(fxv);
            a.r[0] = rd32(0x8c1128b8u);
            a.r[1] = (u32)r5v;
            a.r[2] = (u32)r6v;
            r0v = tc_call(0x8c07c768u, &a);
            wr32(0x8c1128c4u, r0v);
            if (r0v == 0u) {
                wr32(0x8c0ad6a0u, 0xfffffffeu);
            } else {
                wr32(0x8c0ad6a0u, 0xffffffffu);
            }
        }
    } else {
        a.r[0] = rd32(lc);
        wr32(0x8c0ad6a0u, tc_call(0x8c07c1b4u, &a));
    }

    /* 332: */
    obj = rd32(0x8c1128c4u);
    if ((rd32(0x8c0fc48cu) & 3u) != 0u) {
        if ((s32)rd32(0x8c0ad6a0u) > -2) {
            if (rd32(0x8c1128bcu) != obj) {
                TcArgs b = {0};
                b.r[0] = obj;
                tc_call(0x8c07c8d8u, &b);
            }
        } else {
            wr32(0x8c1128bcu, 0u);
        }
    }

    /* 358: dispatch on the result state */
    resv = rd32(0x8c0ad6a0u);
    st2 = (u32)rd8(0x8c0ad6d0u);
    obj = rd32(0x8c1128c4u);
    p2 = rd32(0x8c1128f0u);

    if (resv == 0x70000000u) {
        /* 3f4 */
        TcArgs b = {0};
        u32 ret;
        u32 o;
        b.r[0] = obj;
        b.r[1] = 0x70000000u;
        b.r[2] = p2;
        ret = tc_call(0x8c077098u, &b);
        if (ret != 0u) {
            wr32(ret + 0x14u, rd32(ret + 0x14u) & 0xfffffffeu);
        }
        /* 40a */
        o = rd32(0x8c1128c4u);
        if (rd32(0x8c1128c8u) == o) {
            wr32(0x8c0ad6b8u, 0xffffffffu);
            wr32(0x8c1128c8u, 0u);
        }
        wr32(o + 0x5cu, rd32(o + 0x5cu) | 0x400u);
        wr32(0x8c1128ccu, 1u);
        while (rd32(0x8c0fc48cu) != 0u) {
            TcArgs c = {0};
            tc_call(0x8c04f1feu, &c);
        }
    }
    else if (resv == 0x70000001u) {
        /* 44a */
        if (rd32(0x8c1128c0u) != obj) {
            TcArgs b = {0};
            u32 o2;
            f32 v;
            f32 f3;
            f32 v2;
            b.r[0] = obj;
            tc_call(0x8c07c8d8u, &b);
            o2 = rd32(0x8c1128c4u);
            wr32(0x8c1128c0u, o2);
            o2 = rd32(0x8c1128c4u);
            if ((rd32(o2 + 0x5cu) & 0x8u) == 0u) {
                v = rdf32(0x8c0a7804u);
                v = v - rdf32(o2 + 0x3cu);
                wrf32(0x8c1129e8u, v);
            } else {
                v = rdf32(0x8c0a7804u);
                v = v - rdf32(o2 + 0x44u);
                wrf32(0x8c1129e8u, v);
            }
            /* 488 */
            o2 = rd32(0x8c1128c4u);
            if ((rd32(o2 + 0x5cu) & 0x20u) == 0u) {
                f3 = rdf32(o2 + 0x40u);
            } else {
                f3 = rdf32(o2 + 0x48u);
            }
            v2 = rdf32(0x8c0a7808u);
            v2 = v2 - f3;
            wrf32(0x8c1129ecu, v2);
        }
    }
    else if (resv == 0x70000005u) {
        /* 4ae */
        if (p2 != obj) {
            TcArgs b = {0};
            b.r[0] = obj;
            tc_call(0x8c07c8d8u, &b);
            wr32(0x8c1128f0u, rd32(0x8c1128c4u));
            wr8(0x8c0ad6d0u, (u8)4u);
        }
    }
    else if (resv == 0x70000002u) {
        /* 4c4 */
        TcArgs b = {0};
        b.r[0] = 0u;
        tc_call(0x8c04ea24u, &b);
    }
    else if (resv == 0x70000003u) {
        /* 4ce */
        TcArgs b = {0};
        u32 o;
        b.r[0] = obj;
        tc_call(0x8c07d154u, &b);
        o = rd32(0x8c0ad6a4u);
        wr32(o + 0x14u, rd32(o + 0x14u) & 0xfffffffeu);
    }
    else if (resv == 0x70000004u) {
        /* 4e2 */
        TcArgs b = {0};
        b.r[0] = obj;
        tc_call(0x8c07d3f6u, &b);
    }
    else if (resv == 0x70000006u) {
        /* 51c */
        TcArgs b = {0};
        b.r[0] = obj;
        tc_call(0x8c07d570u, &b);
    }
    else if (resv == 0x70000007u) {
        /* 526 */
        TcArgs b = {0};
        b.r[0] = obj;
        tc_call(0x8c07d68cu, &b);
    }
    else {
        /* 530 */
        if (p2 == 0u && rd32(0x8c0ad6bcu) == 0u && rd32(0x8c0ad6b8u) == 0xffffffffu) {
            if (obj != 0u && (rd32(obj + 0x5cu) & 0x20000u) != 0u) {
                /* 552: float compares, store flags at sp+0 */
                f32 c = rdf32(0x8c07c63cu);
                f32 fx3 = rdf32(0x8c0a7804u);
                f32 f2 = rdf32(obj + 0x44u);
                u32 t1;
                u32 t2;
                u32 flag;
                f32 fy3;
                f32 f2b;
                f2 = f2 - fx3;
                t1 = (f2 > c) ? 0u : 1u;
                wr8(sp, (u8)t1);
                fy3 = rdf32(0x8c0a7808u);
                f2b = rdf32(obj + 0x48u);
                f2b = f2b - fy3;
                t2 = (f2b > c) ? 0u : 2u;
                flag = ((u32)rd8(sp) | t2) & 0xffu;
                wr8(sp, (u8)flag);
                if (flag != st2) {
                    /* 58a */
                    if (st2 == 0u) {
                        TcArgs b = {0};
                        b.r[0] = 0x8c1129acu;
                        tc_call(0x8c054cecu, &b);
                    }
                    /* 596 */
                    wr8(0x8c0ad6d0u, rd8(sp));
                    if (rd8(0x8c0ad6d0u) != 0u) {
                        TcArgs b = {0};
                        b.r[0] = 0x8c1128f8u + ((u32)rd8(0x8c0ad6d0u) - 1u) * 0x38u;
                        tc_call(0x8c054cfcu, &b);
                    } else {
                        TcArgs b = {0};
                        b.r[0] = 0x8c1129acu;
                        tc_call(0x8c054cfcu, &b);
                    }
                }
                /* 5c0 */
                if (rd8(0x8c0ad6d0u) != 0u && (rd32(0x8c0fc48cu) & 3u) != 0u) {
                    TcArgs b = {0};
                    b.r[0] = rd32(0x8c1128c4u);
                    tc_call(0x8c07c8d8u, &b);
                    wr32(0x8c1128f0u, rd32(0x8c1128c4u));
                }
            } else if (st2 != 0u) {
                /* 5d8 / 5dc */
                TcArgs b = {0};
                b.r[0] = 0x8c1129acu;
                tc_call(0x8c054cfcu, &b);
                wr8(0x8c0ad6d0u, (u8)0u);
            }
        }
    }

    /* 5e6: common tail */
    {
        u32 r4t = rd32(0x8c1128c0u);
        u32 r5t = rd32(0x8c0fc48cu) & 3u;
        f32 fy = rdf32(0x8c0a7808u);
        f32 fx;
        wrf32(sp + 4u, fy);
        fx = rdf32(0x8c0a7804u);
        wrf32(sp + 8u, fx);

        if (r4t != 0u) {
            if (r5t != 0u) {
                /* 608 */
                TcArgs b = {0};
                f32 f4;
                f32 f5;
                f4 = fx - rdf32(0x8c1129e8u);
                f5 = fy - rdf32(0x8c1129ecu);
                b.r[0] = r4t;
                b.fr[0] = f4;
                b.fr[1] = f5;
                tc_call(0x8c07c964u, &b);
            } else {
                wr32(0x8c1128c0u, 0u);
            }
        } else {
            /* 660 */
            p = rd32(0x8c1128f0u);
            if (p != 0u) {
                if (r5t == 0u) {
                    /* 704 */
                    wr32(0x8c1128f0u, 0u);
                    if (rd8(0x8c0ad6d0u) == 4u) {
                        wr8(0x8c0ad6d0u, (u8)0u);
                    }
                } else {
                    /* 66a */
                    f32 c4 = rdf32(0x8c07c758u);
                    f32 fr7 = 1.0f;
                    f32 fr6;
                    f32 fr5;
                    u32 st3;
                    u32 r5n;
                    u32 r6n;
                    fr7 = fr7 + fr7;
                    fr6 = rdf32(0x8c0fc5dcu + 0x81cu);
                    fr6 = fr6 * fr7;
                    fr5 = rdf32(0x8c0fc5dcu + 0x820u);
                    fr5 = fr5 * fr7;
                    st3 = (u32)rd8(0x8c0ad6d0u);
                    if (st3 == 1u) {
                        f32 a3 = rdf32(p + 0x3cu);
                        f32 t = fx - a3;
                        t = t + c4;
                        t = t / fr6;
                        r5n = (u32)sh4_ftrc(t) + 1u;
                        r6n = rd32(p + 0x28u);
                    } else if (st3 == 2u) {
                        f32 a3 = rdf32(p + 0x40u);
                        f32 t = fy - a3;
                        t = t + c4;
                        t = t / fr5;
                        r6n = (u32)sh4_ftrc(t) + 1u;
                        r5n = rd32(p + 0x24u);
                    } else {
                        f32 a3 = rdf32(p + 0x3cu);
                        f32 t = fx - a3;
                        s32 f1;
                        f32 a4;
                        f32 t2;
                        t = t + c4;
                        t = t / fr6;
                        f1 = sh4_ftrc(t);
                        a4 = rdf32(p + 0x40u);
                        t2 = fy - a4;
                        t2 = t2 + c4;
                        t2 = t2 / fr5;
                        r5n = (u32)f1 + 1u;
                        r6n = (u32)sh4_ftrc(t2) + 1u;
                    }
                    if (r5n != rd32(p + 0x24u) || r6n != rd32(p + 0x28u)) {
                        TcArgs b = {0};
                        b.r[0] = p;
                        b.r[1] = r5n;
                        b.r[2] = r6n;
                        b.r[3] = 1u;
                        tc_call(0x8c07ca3cu, &b);
                    }
                }
            }
        }
    }

    /* 710: */
    {
        u32 o = rd32(0x8c1128c4u);
        if (o != 0u && rd32(o + 0x7cu) != 0u) {
            TcArgs b = {0};
            u32 target;
            b.r[1] = rd32(0x8c0ad6a0u);
            target = rd32(o + 0x7cu);
            b.r[0] = o;
            tc_call(target, &b);
        }
    }
    /* 726: */
    wr32(0x8c0ad6c0u, 0u);
    if (rd32(0x8c1128ccu) != 0u) {
        TcArgs b = {0};
        b.r[0] = rd32(lc);
        tc_call(0x8c07adb6u, &b);
        wr32(0x8c1128ccu, 0u);
    }
    return rd32(0x8c0ad6a0u);
}
