#include "tc_rt.h"

/* Callee arguments r4..r7; everything else zero. */
static TcArgs regs4(u32 r4v, u32 r5v, u32 r6v, u32 r7v)
{
    TcArgs t = {0};

    t.r[0] = r4v;
    t.r[1] = r5v;
    t.r[2] = r6v;
    t.r[3] = r7v;
    return t;
}

/* Stack arguments: s[i] = word at sp + 4*i when the call is made. */
static void load_stack(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c022e04(u32 param_r5)
{
    /* r15 after the prologue: 0x8cffe000 - 7 pushes (28 bytes) - 0xc */
    u32 sp = 0x8cffdfd8u;
    TcArgs args;
    u32 blk;
    u32 a;
    u32 b;
    u32 diff;
    u32 bp;
    u32 w;
    u32 v;
    u32 i;
    u32 k;
    u32 p6;
    u32 p7;
    u32 lp;
    u32 kv;
    u32 l1;
    u32 l3;
    u32 q;
    u32 ret;
    s32 r2;

    wr32(0x8c0a60f4u, 0);
    wr32(0x8c0a5aecu, 0);
    wr32(0x8c0a5af0u, 0xffffffffu);

    args = regs4(0, param_r5, 0, 0);
    blk = tc_call(0x8c03ffa8u, &args);

    a = rd32(blk + 0x118u);
    b = rd32(blk + 0x11cu);
    if (b < a) {
        wr32(blk + 0x11cu, rd32(0x8c0a76c4u));
    }
    diff = rd32(blk + 0x11cu) - rd32(blk + 0x118u);

    if (rd32(0x8c0a5ac4u) != 0) {
        wr32(0x8c0a4110u, rd32(0x8c0a4110u) | 0x90u);
        wr8(0x8c0a4130u, 0);
        return 0;
    }

    args = regs4(diff, sp, sp + 4, sp + 8);
    tc_call(0x8c0163a4u, &args);

    wr32(sp - 4, rd32(sp + 8));
    wr32(sp - 8, rd32(sp + 4));
    wr32(sp - 12, rd32(sp));
    wr32(sp - 16, 0x8c09f730u);
    args = regs4(0x8c0c890cu, 0, 0, 0);
    load_stack(&args, sp - 16);
    tc_call(0x8c06829cu, &args);

    if ((rd8(0x8c0a4130u) & 1u) == 0) {
        wr32(0x8c0a4110u, rd32(0x8c0a4110u) | 0x90u);
        wr8(0x8c0a4130u, 0);
        return 0;
    }

    bp = 0x8c0c902cu + rd32(0x8c0a5e5cu) * 80u;
    w = rd32(bp + 0x20u);
    if (diff < w || w == 0) {
        wr32(bp + 0x20u, diff);
    }

    for (i = 0; i < 5; i++) {
        v = rd32(bp + 0x24u + 4u * i);
        if (diff >= v && v != 0) {
            continue;
        }
        k = 4;
        p6 = bp + 0x48u;
        p7 = bp + 0x44u;
        lp = bp + 0x30u;
        if (k > i) {
            do {
                wr32(bp + 0x24u + 4u * k, rd32(lp));
                args = regs4(i, k, p6, p7);
                args.rlo[0] = p6;
                args.rlo[1] = p7;
                args.rlo[2] = bp + 0x24u;
                args.rlo[3] = 0x8c067e88u;
                tc_call(0x8c067e88u, &args);
                k = k - 1;
                p7 = p7 - 4;
                p6 = p6 - 4;
                lp = lp - 4;
            } while (k > i);
        }
        wr32(bp + 0x24u + 4u * i, diff);
        wr32(0x8c0a5af0u, i);
        break;
    }

    args = regs4(rd32(0x8c0a5e58u), rd32(0x8c0a5e54u), 0, 0);
    r2 = (s32)tc_call(0x8c029f4eu, &args);

    kv = rd32(0x8c0a5e54u);
    l1 = rd32(0x8c0a5e58u);
    if ((s32)kv < 7 && (s32)l1 < 8) {
        q = rd32(bp + 0x4cu);
        if (diff < q) {
            if (r2 < 3) {
                args = regs4(l1, kv, 3, 2);
                tc_call(0x8c029f9au, &args);
                args = regs4(0, 0, 0, 0);
                tc_call(0x8c02a02cu, &args);
            }
            args = regs4(0, 0, 0, 0);
            ret = tc_call(0x8c022ddcu, &args);
            wr32(0x8c0a5adcu, ret);
            wr32(0x8c0a5aecu, 1);
        } else if (r2 < 2) {
            args = regs4(l1, kv, 2, 2);
            tc_call(0x8c029f9au, &args);
            args = regs4(0, 0, 0, 0);
            tc_call(0x8c02a02cu, &args);
        }
    } else {
        if (r2 < 2) {
            args = regs4(l1, kv, 2, 2);
            tc_call(0x8c029f9au, &args);
            args = regs4(0, 0, 0, 0);
            tc_call(0x8c02a02cu, &args);
        }
        l3 = rd32(0x8c0a5e58u);
        if (l3 == 8 && rd32(0x8c0a5e54u) == 2) {
            wr32(0x8c0a5aecu, 0);
            wr32(0x8c0a5b04u, 1);
        } else if ((s32)l3 < 8) {
            args = regs4(0, 0, 0, 0);
            ret = tc_call(0x8c022ddcu, &args);
            wr32(0x8c0a5adcu, ret);
            wr32(0x8c0a5aecu, 1);
        }
    }

    wr32(0x8c0a4110u, rd32(0x8c0a4110u) | 0x110u);
    wr8(0x8c0a4130u, 0);
    return 0;
}
