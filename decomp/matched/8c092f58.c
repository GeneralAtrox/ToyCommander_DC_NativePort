#include "tc_rt.h"

void fn_8c092f58(u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_12, u32 param_13, u32 param_14, f32 param_fr4)
{
    TcArgs args;
    u32 f;
    u32 ret;
    u32 w0;
    u32 w1;
    u32 dst;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    f32 fe;

    /* r15 after the prologue: entry r15 0x8cffe000 minus 4 saved regs and 0x24 locals */
    f = 0x8cffe000u - 0x34u;

    wr32(f, param_2);
    wr32(f + 0x8u, param_5);
    wr32(f - 0x4u, param_14);
    wr32(f - 0x8u, param_13);

    /* call 0x8c092d58(r4=f+0x18, r5=f+0xc, r6=[f+8], r7=p6, fr4, s0=[f-8], s1=[f-4]) */
    args.r[0] = f + 0x18u;
    args.r[1] = f + 0xcu;
    args.r[2] = rd32(f + 0x8u);
    args.r[3] = param_6;
    args.fr[0] = param_fr4;
    args.s[0] = rd32(f - 0x8u);
    args.s[1] = rd32(f - 0x4u);
    ret = tc_call(0x8c092d58u, &args);
    if (ret == 0u) {
        return;
    }

    /* call 0x8c092ea0(f+0x18, f+0xc, p7, p8) */
    args.r[0] = f + 0x18u;
    args.r[1] = f + 0xcu;
    args.r[2] = param_7;
    args.r[3] = param_8;
    ret = tc_call(0x8c092ea0u, &args);
    if (ret != 0u) {
        return;
    }

    /* call 0x8c092ea0(f+0x18, f+0xc, p9, p10) */
    args.r[0] = f + 0x18u;
    args.r[1] = f + 0xcu;
    args.r[2] = param_9;
    args.r[3] = param_10;
    ret = tc_call(0x8c092ea0u, &args);
    if (ret != 0u) {
        return;
    }

    /* call 0x8c092ea0(f+0x18, f+0xc, p11, p12) */
    args.r[0] = f + 0x18u;
    args.r[1] = f + 0xcu;
    args.r[2] = param_11;
    args.r[3] = param_12;
    ret = tc_call(0x8c092ea0u, &args);
    if (ret != 0u) {
        return;
    }

    /* A = 0x8c0612cc([f+8], p4) ; stored at [f+4] */
    args.r[0] = rd32(f + 0x8u);
    args.r[1] = param_4;
    fa = tc_callf(0x8c0612ccu, &args);
    wrf32(f + 0x4u, fa);

    /* B = 0x8c0612cc(f+0x18, p4) */
    args.r[0] = f + 0x18u;
    args.r[1] = param_4;
    fb = tc_callf(0x8c0612ccu, &args);

    /* D = B - A ; C = [p3] ; if (C > D) store D to [p3] and copy 3 words from f+0x18 to [p2] */
    fd = fb - rdf32(f + 0x4u);
    fc = rdf32(param_3);
    if (fc > fd) {
        wrf32(param_3, fd);
        w0 = rd32(f + 0x18u);
        dst = rd32(f);
        w1 = rd32(f + 0x1cu);
        wr32(dst, w0);
        wr32(dst + 0x4u, w1);
        w0 = rd32(f + 0x20u);
        wr32(dst + 0x8u, w0);
    }

    /* E = 0x8c0612cc(f+0xc, p4) */
    args.r[0] = f + 0xcu;
    args.r[1] = param_4;
    fe = tc_callf(0x8c0612ccu, &args);

    /* D = E - A ; C = [p3] ; if (C > D) store D to [p3] and copy 3 words from f+0xc to [p2] */
    fd = fe - rdf32(f + 0x4u);
    fc = rdf32(param_3);
    if (fc > fd) {
        wrf32(param_3, fd);
        w0 = rd32(f + 0xcu);
        dst = rd32(f);
        w1 = rd32(f + 0x10u);
        wr32(dst, w0);
        wr32(dst + 0x4u, w1);
        w0 = rd32(f + 0x14u);
        wr32(dst + 0x8u, w0);
    }
}
