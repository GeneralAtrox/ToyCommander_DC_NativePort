#include "tc_rt.h"

static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c017f18(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 0x94u;
    u32 a = (u32)param_r4;
    u32 b = (u32)param_r5;
    u32 c = (u32)param_r6;
    u32 d = param_r7;
    u32 d0;
    u32 g;
    u32 p;
    u32 qv;
    u32 rv;
    u32 n0;
    u32 node;
    u32 type;
    u32 it;
    u32 x;
    u32 xo;
    u32 dd;
    u32 ret;
    f32 best;
    f32 res;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;

    /* prologue: saved r13..r8 and PR (PR has no accessor in tc_rt.h) */
    wr32(sp + 0x90, sh4_r(13));
    wr32(sp + 0x8c, sh4_r(12));
    wr32(sp + 0x88, sh4_r(11));
    wr32(sp + 0x84, sh4_r(10));
    wr32(sp + 0x80, sh4_r(9));
    wr32(sp + 0x7c, sh4_r(8));
    wr32(sp + 0x78, 0);

    wr32(sp + 0x10, a);
    wr32(sp + 0x0c, b);
    wr32(sp + 0x14, c);
    wr32(sp + 0x1c, 0);
    wr32(sp + 0x18, 0);
    wr32(sp + 0x00, d);
    d0 = rd32(d);
    wr32(sp + 0x08, d0);
    best = rdf32(d + 0x20);
    wrf32(sp + 0x04, best);

    g = rd32(0x8c0c78a0u);
    p = rd32(g + 0xcc);
    qv = rd32(p + 0x40);
    rv = rd32(p + 0x3c);
    n0 = 172 + p + 12 * (c * qv * rv + b * rv + a);
    node = rd32(n0);

    /* first list: candidates of type 1 and 5 */
    while (node != 0) {
        type = rd32(node + 8);
        if (type == 1) {
            it = rd32(node + 4);
            if (rd32(it + 0x6c) != rd32(p)) {
                wr32(it + 0x6c, rd32(p));
                x = rd32(it + 0x64);
                if (it != rd32(d0 + 4) && (x & 2) == 0 && (x & 4) != 0) {
                    args.r[0] = rd32(it + 0x108);
                    args.r[1] = sp + 0x6c;
                    args.r[2] = d + 4;
                    args.r[3] = d + 0x10;
                    load_stack_args(&args, sp);
                    res = tc_callf(0x8c05ff2c, &args);
                    if (rdf32(sp + 4) > res) {
                        wr32(sp + 0x18, 0);
                        wr32(sp + 0x1c, it);
                        wrf32(sp + 0x04, res);
                        wr32(sp + 0x60, rd32(sp + 0x6c));
                        wr32(sp + 0x64, rd32(sp + 0x70));
                        wr32(sp + 0x68, rd32(sp + 0x74));
                    }
                }
            }
        } else if (type == 5) {
            it = rd32(node + 4);
            if ((rd32(it + 0x1b4) & 8) == 0) {
                args.r[0] = it;
                args.r[1] = sp + 0x6c;
                args.r[2] = d + 4;
                args.r[3] = d + 0x10;
                load_stack_args(&args, sp);
                res = tc_callf(0x8c05ff2c, &args);
                if (rdf32(sp + 4) > res) {
                    wr32(sp + 0x1c, 0);
                    wr32(sp + 0x18, it);
                    wrf32(sp + 0x04, res);
                    wr32(sp + 0x60, rd32(sp + 0x6c));
                    wr32(sp + 0x64, rd32(sp + 0x70));
                    wr32(sp + 0x68, rd32(sp + 0x74));
                }
            }
        }
        node = rd32(node);
    }

    /* second list: type 7 nodes, then type 9 */
    node = rd32(n0 + 4);
    while (node != 0) {
        if (rd32(node + 8) == 7) {
            xo = rd32(node + 4);
            if (rd32(xo) != rd32(p)) {
                wr32(xo, rd32(p));
                it = rd32(xo + 0x60);
                if (rd32(it + 4) == 9) {
                    f6 = rdf32(it + 0x0c);
                    f8 = rdf32(d + 0x04);
                    f7 = rdf32(it + 0x10);
                    f9 = rdf32(d + 0x08);
                    f4 = rdf32(it + 0x14);
                    f5 = rdf32(d + 0x0c);
                    f8 = f8 - f6;
                    f9 = f9 - f7;
                    f5 = f5 - f4;
                    wrf32(sp + 0x5c, f5);
                    wrf32(sp + 0x58, f9);
                    wrf32(sp + 0x54, f8);
                    args.r[0] = sp + 0x6c;
                    args.r[1] = sp + 0x54;
                    args.r[2] = d + 0x10;
                    args.r[3] = it + 0x4c;
                    load_stack_args(&args, sp);
                    res = tc_callf(0x8c05dd10, &args);
                    if (rdf32(sp + 4) > res) {
                        f7 = rdf32(sp + 0x6c);
                        f8 = rdf32(it + 0x0c);
                        f6 = rdf32(sp + 0x70);
                        f9 = rdf32(it + 0x10);
                        f7 = f7 + f8;
                        f5 = rdf32(sp + 0x74);
                        f4 = rdf32(it + 0x14);
                        f6 = f6 + f9;
                        f5 = f5 + f4;
                        wrf32(sp + 0x74, f5);
                        wrf32(sp + 0x70, f6);
                        wrf32(sp + 0x6c, f7);

                        args.r[0] = rd32(d0 + 0x0c);
                        args.r[1] = rd32(it + 0x18);
                        args.r[2] = rd32(d0 + 0x10);
                        args.r[3] = it + 0x4c;
                        load_stack_args(&args, sp);
                        dd = tc_call(0x8c0396f6, &args);
                        if (dd == 0) {
                            goto final;
                        }
                        if (rd32(dd) != 0) {
                            wr32(sp + 0x48, rd32(sp + 0x6c));
                            wr32(sp + 0x4c, rd32(sp + 0x70));
                            wr32(sp + 0x50, rd32(sp + 0x74));

                            args.r[0] = sp + 0x24;
                            args.r[1] = rd32(it + 0x18);
                            args.r[2] = rd32(d0 + 0x10);
                            args.r[3] = it + 0x4c;
                            args.fr[0] = 1.0f;
                            load_stack_args(&args, sp);
                            (void)tc_call(0x8c0622f6, &args);

                            /* pushes: four zeros, then sp+0x24, then zero */
                            wr32(sp - 0x04, 0);
                            wr32(sp - 0x08, 0);
                            wr32(sp - 0x0c, 0);
                            wr32(sp - 0x10, 0);
                            wr32(sp - 0x14, sp + 0x24);
                            wr32(sp - 0x18, 0);
                            args.r[0] = rd32(dd);
                            load_stack_args(&args, sp - 0x18);
                            ret = tc_call(0x8c040f5a, &args);

                            /* pops, then the stack is back at sp-0x0c for the call */
                            args.r[0] = ret;
                            args.r[1] = rd32(sp - 0x18);
                            args.r[2] = rd32(sp - 0x14);
                            args.r[3] = rd32(sp - 0x10);
                            load_stack_args(&args, sp - 0x0c);
                            (void)tc_call(0x8c065df6, &args);
                        }

                        if (rd32(dd + 4) == 0) {
                            goto final;
                        }
                        if (rd32(0x8c0a7304u) != 0) {
                            goto final;
                        }

                        wrf32(sp + 0x20, 0.0f);
                        args.r[0] = rd32(dd + 4);
                        args.fr[0] = 0.0f;
                        load_stack_args(&args, sp);
                        ret = tc_call(0x8c040ff2, &args);

                        wr32(sp - 0x04, 1);
                        f4 = rdf32(sp + 0x20);
                        args.r[0] = ret;
                        args.r[1] = sp + 0x6c;
                        args.r[2] = 0;
                        args.r[3] = 0;
                        args.fr[0] = f4;
                        load_stack_args(&args, sp - 0x04);
                        (void)tc_call(0x8c04ba3a, &args);
                        goto final;
                    }
                }
            }
        }
        node = rd32(node);
    }

final:
    if (rd32(sp + 0x1c) != 0 || rd32(sp + 0x18) != 0) {
        if (rdf32(d + 0x20) > rdf32(sp + 0x04)) {
            wr32(d + 0x30, rd32(sp + 0x1c));
            wr32(d + 0x34, rd32(sp + 0x18));
            wrf32(d + 0x20, rdf32(sp + 0x04));
            wr32(d + 0x24, rd32(sp + 0x60));
            wr32(d + 0x28, rd32(sp + 0x64));
            wr32(d + 0x2c, rd32(sp + 0x68));
        }
    }

    if (rd32(d + 0x30) != 0 || rd32(d + 0x34) != 0) {
        args.r[0] = sp + 0x54;
        args.r[1] = d + 0x24;
        load_stack_args(&args, sp);
        (void)tc_call(0x8c04365e, &args);

        if (rd32(sp + 0x54) != rd32(sp + 0x10)) {
            return 1;
        }
        if (rd32(sp + 0x58) != rd32(sp + 0x0c)) {
            return 1;
        }
        if (rd32(sp + 0x5c) != rd32(sp + 0x14)) {
            return 1;
        }
        return 0;
    }
    return 1;
}
