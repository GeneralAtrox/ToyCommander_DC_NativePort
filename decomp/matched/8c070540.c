#include "tc_rt.h"

void fn_8c070540(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 sp;
    u32 r14;
    u32 g0;
    u32 t;
    u32 ret;
    u32 a;
    u32 b;
    u32 p;
    u32 w;
    u32 r1v;
    u32 r2v;
    f32 fr3;
    TcArgs args;

    sp = 0x8cffe000u - 0x24u;
    r14 = sh4_r(14);

    /* locals: r4..r7 and fr4 stored in the frame */
    wr32(sp + 0x0u, param_2);
    wr32(sp + 0x4u, param_3);
    wr32(sp + 0xcu, param_4);
    wr32(sp + 0x10u, param_5);
    wr32(sp + 0x8u, param_1);

    g0 = rd32(0x8c110df0u);
    t = g0 >> 1;
    if ((s32)rd32(param_2 + 0xcu) < 0) {
        t = t | 4u;
    }
    wr32(0x8c110df0u, t);

    args.r[0] = g0;
    args.r[1] = 0u;
    args.r[2] = t;
    args.r[3] = param_5;
    args.fr[0] = rdf32(sp + 0x8u);
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    sh4_set_r(14, r14);
    ret = tc_call(0x8c0703f4u, &args);

    a = rd32(0x8c110df4u);
    wr32(0x8c110df4u, a ^ 1u);

    b = rd32(param_2 + 0x4u);
    a = rd32(param_2 + 0x0u);
    p = rd32(0x8c110de4u);
    wr32(p + 0x0u, a);
    wr32(p + 0x4u, b);
    b = rd32(param_2 + 0xcu);
    a = rd32(param_2 + 0x8u);
    wr32(p + 0x8u, a);
    wr32(p + 0xcu, b);

    a = rd32(0x8c110de8u);
    p = rd32(0x8c110de4u);
    wr32(0x8c110de4u, a);
    a = rd32(0x8c110decu);
    wr32(0x8c110de8u, a);
    wr32(0x8c110decu, p);

    a = rd32(0x8c110dacu);
    w = rd32(0x8c110da8u);
    wr32(0x8c110da8u, a);
    a = rd32(0x8c110db0u);
    wr32(0x8c110dacu, a);
    wr32(0x8c110db0u, w);

    /* copy param_5 block to w+0..+8 */
    a = rd32(param_5 + 0x0u);
    b = rd32(param_5 + 0x4u);
    wr32(w + 0x0u, a);
    wr32(w + 0x4u, b);
    b = rd32(param_5 + 0x8u);
    wr32(w + 0x8u, b);

    /* copy param_4 block to db0+0xc..+0x14 */
    r1v = rd32(0x8c110db0u);
    a = rd32(param_4 + 0x0u);
    wr32(r1v + 0xcu, a);
    a = rd32(param_4 + 0x4u);
    wr32(r1v + 0x10u, a);
    a = rd32(param_4 + 0x8u);
    wr32(r1v + 0x14u, a);

    /* copy param_3 block to db0+0x18..+0x1c */
    r2v = rd32(0x8c110db0u);
    b = rd32(param_3 + 0x4u);
    a = rd32(param_3 + 0x0u);
    wr32(r2v + 0x18u, a);
    wr32(r2v + 0x1cu, b);

    fr3 = rdf32(sp + 0x8u);
    r1v = rd32(0x8c110db0u);
    wrf32(r1v + 0x20u, fr3);

    if (ret == 0u) {
        /* LAB_8c070606 */
        if (rd32(0x8c110df0u) == 0u) {
            TcArgs args2;
            args2.r[0] = 0u;
            args2.r[1] = 0u;
            args2.r[2] = 0u;
            args2.r[3] = 0u;
            args2.fr[0] = rdf32(sp + 0x8u);
            args2.fr[1] = 0.0f;
            args2.fr[2] = 0.0f;
            args2.fr[3] = 0.0f;
            args2.fr[4] = 0.0f;
            args2.fr[5] = 0.0f;
            args2.fr[6] = 0.0f;
            args2.fr[7] = 0.0f;
            args2.s[0] = 0u;
            args2.s[1] = 0u;
            args2.s[2] = 0u;
            args2.s[3] = 0u;
            args2.s[4] = 0u;
            args2.s[5] = 0u;
            args2.s[6] = 0u;
            args2.s[7] = 0u;
            args2.rlo[0] = 0u;
            args2.rlo[1] = 0u;
            args2.rlo[2] = 0u;
            args2.rlo[3] = 0u;
            r1v = rd32(0x8c110db0u);
            args2.r[1] = r1v;
            args2.r[0] = rd32(0x8c110decu);
            sh4_set_r(14, r14);
            (void)tc_call(0x8c075810u, &args2);
            wr32(0x8c0a89a0u, 0x8c070340u);
        }
    } else {
        /* LAB_8c0705ee */
        wr32(r14 - 0x40u, 0xf0000000u);
        if (rd32(0x8c110df0u) == 7u) {
            wr32(0x8c0a89a0u, 0x8c070626u);
        }
    }
}
