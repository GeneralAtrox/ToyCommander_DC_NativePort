#include "tc_rt.h"

/* Calls a guest function. r4..r7 and fr4 are the argument registers, and the
 * words at sp (the function's frame, @(0..28,r15)) become the callee's stack words.
 */
static u32 call_int(u32 target, u32 sp, f32 fr4, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args;
    u32 i;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4 * i);
    }
    args.fr[0] = fr4;
    return tc_call(target, &args);
}

u32 fn_8c010f98(u32 param_r4, s32 param_r5, s32 param_r6, s32 param_r7, u32 param_7)
{
    /* r15 after the prologue: 0x8cffe000 - 0x30 */
    const u32 sp = 0x8cffdfd0u;
    /* global 8c0c78a0 holds the object base pointer */
    const u32 g = 0x8c0c78a0u;
    /* global 8c0a76c4 */
    const u32 g2 = 0x8c0a76c4u;
    /* global 8c0fcfe0 */
    const u32 g3 = 0x8c0fcfe0u;
    u32 base;
    u32 obj;
    s32 cnt;
    u32 ret;
    u32 r13;
    u32 t;
    u32 w0;
    u32 w1;
    f32 p4;
    f32 p5;
    f32 p6;
    f32 p7;
    f32 p8;
    f32 p9;

    wr32(sp + 0x8, param_r4);
    wr32(sp + 0x0, (u32)param_r5);
    wr32(sp + 0x4, (u32)param_r6);

    base = rd32(g);
    if (rd32(base + 0x110) == rd32(base + 0x114)) {
        return 0;
    }
    if (param_r5 == 0) {
        return 0;
    }
    if (param_r7 < 1 || param_r7 >= 9) {
        return 0;
    }

    obj = rd32(base + 0x104);
    cnt = 0;
    if (rd32(base + 0x10c) != 0) {
        obj = rd32(base + 0x10c);
        wr32(base + 0x10c, 0);
    } else if ((s32)rd32(base + 0x110) > 0) {
        do {
            if (rd32(obj + 0xc0) == 0) {
                break;
            }
            cnt += 1;
            obj += 0xa54;
        } while (cnt < (s32)rd32(base + 0x110));
    }

    /* LAB_8c011014 */
    wr32(obj + 0xa50, rd32(rd32(g) + 0x108));
    wr32(rd32(g) + 0x108, obj);
    base = rd32(g);
    wr32(base + 0x114, rd32(base + 0x114) + 1);

    wr32(obj + 0xc0, 1);
    wr32(obj + 0xc4, (u32)param_r7);
    wr32(obj + 0xc8, param_7);
    wr32(obj + 0x0, 0);
    wr32(obj + 0x4, 6);
    wr32(obj + 0x8, obj);
    wr32(obj + 0x24, obj + 0xcc);
    wr32(obj + 0x58, 0x8c043a14u);
    wr32(obj + 0x5c, 0x8c044190u);
    wrf32(obj + 0x4c, 0.0f);
    wrf32(obj + 0x54, 0.0f);
    wrf32(obj + 0x50, 0.0f);
    call_int(0x8c0622f6u, sp, 1.0f, obj + 0x28, obj + 0x4c, 0, 0);

    ret = call_int(0x8c040f38u, sp, 0.0f, (u32)param_r5, 0, 0, 0);

    wr32(obj + 0x100, ret);
    wr32(obj + 0xfc, 2);
    wr32(obj + 0x104, 0);
    r13 = obj + 0x118;
    call_int(0x8c050fe8u, sp, 0.0f, 0x1e, r13 + 0x68, 0, 0);
    call_int(0x8c050fe8u, sp, 0.0f, 0x1e, r13 + 0x358, 0, 0);
    call_int(0x8c050fe8u, sp, 0.0f, 0x1e, r13 + 0x648, 0, 0);

    if ((s32)param_r6 > 0) {
        ret = call_int(0x8c040fae, sp, 0.0f, (u32)param_r6, 0, 0, 0);
    } else {
        ret = 0;
    }

    call_int(0x8c0506fcu, sp, 0.0f, obj + 0xcc, obj + 0x118, ret, rd32(g2));

    w0 = rd32(param_r4);
    w1 = rd32(param_r4 + 4);
    wr32(obj + 0xf0, w0);
    wr32(obj + 0xf4, w1);
    wr32(obj + 0xf8, rd32(param_r4 + 8));

    call_int(0x8c0622f6u, sp, 1.0f, obj + 0xcc, 0, 0, 0);

    r13 = obj + 0xcc;
    if (rd32(r13 + 0x34) != 0 && (rd8(r13 + 0x30) & 1u) != 1u) {
        t = rd32(r13 + 0x34);
        call_int(0x8c062d38u, sp, 0.0f, sp + 0xc, r13, t + 0xc, 0);

        /* fmov.s pairs on the object at r13+0x24 and the frame at sp+0xc */
        p4 = rdf32(r13 + 0x24);
        p5 = rdf32(sp + 0xc);
        p6 = rdf32(r13 + 0x28);
        p7 = rdf32(sp + 0x10);
        p4 = p4 + p5;
        p8 = rdf32(r13 + 0x2c);
        p9 = rdf32(sp + 0x14);
        p6 = p6 + p7;
        p8 = p8 + p9;
        wrf32(r13 + 0x2c, p8);
        wrf32(r13 + 0x28, p6);
        wrf32(r13 + 0x24, p4);
        wr32(r13 + 0x30, rd32(r13 + 0x30) | 1u);
    }

    /* LAB_8c01116a */
    wr32(g3, rd32(rd32(g) + 0xb8));
    ret = call_int(0x8c010e1eu, sp, 0.0f, obj, 0, 0, 0);
    call_int(0x8c05ba5au, sp, 0.0f, obj + 0xcc, ret, 3, 0);
    wr32(rd32(g) + 0xb8, rd32(g3));
    ret = call_int(0x8c044156u, sp, 0.0f, obj + 4, 0, 0, 0);
    if (ret == 0) {
        call_int(0x8c010f10u, sp, 0.0f, obj, 0, 0, 0);
    }

    return 0;
}
