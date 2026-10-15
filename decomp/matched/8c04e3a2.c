#include "tc_rt.h"

s32 fn_8c04e3a2(u32 param_1)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}, {0u}, {0u}};
    u32 sp = 0x8cffdfd8u; /* r15 after the prologue */
    u32 a;
    u32 idx;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 a2;
    u32 a3;
    u32 a4;
    u32 blk;
    u32 v;
    u32 l20;
    u32 l1c;
    u32 u;
    s32 lt;

    wr32(sp + 0x00u, param_1);

    a = rd32(0x8c0dfb4cu);
    if (a == 0u) {
        return 0;
    }

    /* 8c04e3c0 */
    args.r[0] = param_1;
    idx = tc_call(0x8c04e2b2u, &args);
    if (idx == 0xffffffffu) {
        return 0;
    }

    /* 8c04e3ce */
    wr32(sp + 0x04u, 0u);
    b = rd32(0x8c0dfb44u);
    c = rd32(0x8c0a7588u);
    d = rd32(b + (idx << 2));
    a2 = rd32(0x8c0dfb4cu);

    if (c != 0u) {
        /* 8c04e3e4 */
        args.r[0] = a2;
        args.r[1] = d;
        args.r[2] = 0u;
        tc_call(0x8c06e66eu, &args);
    } else {
        /* 8c04e3f2 */
        e = rd32(0x8c0a758cu);
        args.r[0] = a2;
        args.r[1] = d;
        args.r[2] = 0u;
        if (e != 0u) {
            tc_call(0x8c04db8cu, &args);
        } else {
            tc_call(0x8c04f89cu, &args);
        }
    }

    /* 8c04e412 */
    a3 = rd32(0x8c0dfb4cu);
    args.r[0] = a3;
    args.r[1] = sp + 0x08u;
    args.r[2] = 10u;
    tc_call(0x8c04cfacu, &args);

    args.r[0] = 0x114u;
    blk = tc_call(0x8c04f0ccu, &args);
    if (blk == 0u) {
        return 0;
    }

    /* 8c04e42c */
    args.rlo[0] = blk;
    args.rlo[1] = rd32(sp + 0x00u);
    tc_call(0x8c067e88u, &args);

    l20 = rd32(sp + 0x08u);
    wr32(blk + 0x100u, l20);
    args.r[0] = l20 + 0x805u;
    v = tc_call(0x8c04f0ccu, &args);
    wr32(blk + 0x104u, v);

    if (v != 0u) {
        /* 8c04e456 */
        wr32(blk + 0x10cu, 1u);
        wr32(blk + 0x110u, 0u);
        wr32(blk + 0x108u, v);
        lt = (s16)rd16(sp + 0x10u);
        a4 = rd32(0x8c0dfb4cu);

        if (lt == 0) {
            /* 8c04e47c */
            args.r[0] = a4;
            args.r[1] = v;
            args.r[2] = l20;
            tc_call(0x8c04cfacu, &args);
            return (s32)blk;
        }
        if (lt == 1 || lt == 2) {
            /* 8c04e4bc */
            l1c = rd32(sp + 0x0cu);
            u = (v + l20 - l1c + 0x800u + 3u) & 0xfffffffcu;
            args.r[0] = a4;
            args.r[1] = u;
            args.r[2] = l1c;
            tc_call(0x8c04cfacu, &args);

            lt = (s16)rd16(sp + 0x10u);
            sh4_set_r(8, sh4_r(8));
            args.r[0] = rd32(blk + 0x104u);
            args.r[1] = u;
            args.r[2] = rd32(sp + 0x08u);
            args.r[3] = (u32)(lt + 1);
            tc_call(0x8c04c928u, &args);
            return (s32)blk;
        }

        /* 8c04e4ec */
        args.r[0] = v;
        tc_call(0x8c04f102u, &args);
    }

    /* 8c04e4f4 */
    args.r[0] = blk;
    tc_call(0x8c04f102u, &args);
    return 0;
}
