#include "tc_rt.h"

/* One call to an original function: integer args r4..r7 and the stack word s0. */
static u32 call_fn(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, u32 s0)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 }, { 0 }, { 0 } };

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.s[0] = s0;
    return tc_call(target, &args);
}

u32 fn_8c04c230(s32 param_1)
{
    u32 sp = 0x8cffe000u; /* r15 */
    u32 base;
    u32 a;
    u32 next;
    u32 idx;
    u32 slot;
    u32 p;
    u32 r4;
    u32 ret;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    /* prologue: mov.l r13..r8,@-r15 */
    sp -= 4;
    wr32(sp, sh4_r(13));
    sp -= 4;
    wr32(sp, sh4_r(12));
    sp -= 4;
    wr32(sp, sh4_r(11));
    sp -= 4;
    wr32(sp, sh4_r(10));
    sp -= 4;
    wr32(sp, sh4_r(9));
    sp -= 4;
    wr32(sp, sh4_r(8));
    /* sts.l PR,@-r15: PR is not visible to this code, so its slot is not written here */
    sp -= 4;
    sp -= 0x50;
    wr32(sp + 0x34, (u32)param_1);

    /* clear 0xf4000000 + a and + a + 0x20 for a = 0, 0x40, ... < 0x4000 */
    base = 0xf4000000u;
    a = 0;
    do {
        wr32(a | base, 0);
        a += 0x20;
        next = a | base;
        a += 0x20;
        wr32(next, 0);
    } while (a < 0x4000u);

    r4 = rd32(rd32(sp + 0x34) + 0x10);
    ret = call_fn(0x8c06dd5e, r4, 0, 0, 0, 0);
    wr32(sp, ret);

    /* LAB_8c04c26e */
    for (;;) {
        ret = call_fn(0x8c06cbe4u, rd32(0x8c0df1d4u + (rd32(0x8c0df1e4u) << 2)), 0, 0, 0, 0);
        if (ret == 0x67u || ret == 0x68u || ret == 0x69u) {
            break;
        }
        if (call_fn(0x8c04c1f0u, 0, 0, 0, 0, 0) != 0) {
            return 0;
        }
    }

    /* LAB_8c04c2c0 */
    r4 = rd32(0x8c0df1c4u + (rd32(0x8c0df1e4u) << 2));
    if (r4 != 0) {
        if (rd32(0x8c0a7788u) == 2) {
            call_fn(0x8c058abc, r4, rd32(sp), 0, 0, 0);
        }
    }

    /* LAB_8c04c2da */
    ret = call_fn(rd32(0x8c0fc460u), r4, 0, 0, 0, 0);
    if (ret == 0) {
        do {
            if (call_fn(0x8c04c1f0u, 0, 0, 0, 0, 0) != 0) {
                return 0;
            }
            ret = call_fn(rd32(0x8c0fc460u), r4, 0, 0, 0, 0);
        } while (ret == 0);
    }

    /* LAB_8c04c2fc */
    slot = rd32(0x8c0df1c4u + (rd32(0x8c0df1e4u) << 2));
    if (slot != 0) {
        wr32(0x8c0fc4fcu + 0xc, slot);
        call_fn(0x8c0553fcu, 0x8c0fc4fcu, 0, 0, 0, 0);
    }

    /* LAB_8c04c310: first 0x8c0583a6 call, args at S+0x40 / S+0x38 */
    fr3 = rdf32(0x8c04c53cu);
    p = sp + 0x40;
    fr4 = 0.0f;
    wrf32(sp + 0x18, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x1c, fr3);
    wrf32(sp + 0x2c, fr3);
    wrf32(p, fr3);
    fr2 = rdf32(sp + 0x2c);
    wrf32(p + 4, fr2);
    fr3 = rdf32(sp + 0x1c);
    fr5 = 0.0f;
    wrf32(p + 8, fr3);
    fr3 = rdf32(sp + 0x18);
    wrf32(p + 0xc, fr3);
    wrf32(sp + 0x38, fr4);
    wrf32(sp + 0x3c, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    ret = call_fn(0x8c0583a6u, sp + 0x44, sp + 0x3c, 0xffffffffu, 0xff000000u, 0xe0000000u);

    /* second 0x8c0583a6 call */
    p = sp + 0x44;
    fr3 = rdf32(0x8c04c53cu);
    fr4 = 0.0f;
    fr5 = rdf32(0x8c0df1ecu);
    wrf32(sp + 0xc, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x8, fr3);
    fr3 = rdf32(0x8c04c54cu);
    wrf32(sp + 0x34, fr3);
    fr3 = 0.0f;
    wrf32(p, fr3);
    fr2 = rdf32(sp + 0x34);
    wrf32(p + 4, fr2);
    fr3 = rdf32(sp + 0x8);
    wrf32(p + 8, fr3);
    fr3 = rdf32(sp + 0xc);
    wrf32(p + 0xc, fr3);
    wrf32(sp + 0x3c, fr5);
    wrf32(sp + 0x40, fr4);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    ret = call_fn(0x8c0583a6u, sp + 0x48, sp + 0x40, 0xffffffffu, 0xff000000u, 0xe0000000u);

    /* third 0x8c0583a6 call */
    p = sp + 0x48;
    fr3 = rdf32(0x8c04c53cu);
    fr4 = 0.0f;
    fr5 = rdf32(0x8c0df1f0u);
    wrf32(sp + 0x14, fr3);
    fr3 = rdf32(0x8c04c554u);
    wrf32(sp + 0x18, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x1c, fr3);
    wrf32(p, fr3);
    fr2 = rdf32(sp + 0x1c);
    wrf32(p + 4, fr2);
    fr3 = rdf32(sp + 0x18);
    wrf32(p + 8, fr3);
    fr3 = rdf32(sp + 0x14);
    wrf32(p + 0xc, fr3);
    wrf32(sp + 0x40, fr4);
    wrf32(sp + 0x44, fr5);
    sp -= 4;
    wr32(sp, 0xe0000000u);
    ret = call_fn(0x8c0583a6u, sp + 0x4c, sp + 0x44, 0xffffffffu, 0xff000000u, 0xe0000000u);

    /* fourth 0x8c0583a6 call */
    p = sp + 0x4c;
    fr3 = rdf32(0x8c04c53cu);
    fr4 = rdf32(0x8c0df1ecu);
    fr5 = rdf32(0x8c0df1f0u);
    wrf32(sp + 0x34, fr3);
    fr3 = rdf32(0x8c04c554u);
    wrf32(sp + 0x30, fr3);
    fr3 = rdf32(0x8c04c54cu);
    wrf32(sp + 0x2c, fr3);
    fr3 = 0.0f;
    wrf32(p, fr3);
    fr2 = rdf32(sp + 0x2c);
    wrf32(p + 4, fr2);
    fr3 = rdf32(sp + 0x30);
    wrf32(p + 8, fr3);
    fr3 = rdf32(sp + 0x34);
    wrf32(p + 0xc, fr3);
    wrf32(sp + 0x44, fr4);
    wrf32(sp + 0x48, fr5);
    sp -= 4;
    wr32(sp, 0xf0000000u);
    ret = call_fn(0x8c0583a6u, sp + 0x50, sp + 0x48, 0xffffffffu, 0xff000000u, 0xf0000000u);
    sp += 0x10;

    /* LAB_8c04c464: loop until 0x8c04bfe0 returns 0; r4 = T = 1 on exit */
    do {
        call_fn(0x8c04c1f0u, 0, 0, 0, 0, 0);
        ret = call_fn(0x8c04bfe0u, 0, 0, 0, 0, 0);
    } while (ret != 0);
    r4 = 1;

    /* LAB_8c04c474 */
    call_fn(rd32(0x8c0fc464u), r4, 0, 0, 0, 0);
    idx = rd32(0x8c0df1e4u);
    wr32(0x8c0df1d4u + (idx << 2), rd32(0x8c0fcec4u));
    next = rd32(0x8c0df1e4u) + 1;
    wr32(0x8c0df1e4u, next);
    if ((s32)next >= (s32)rd32(0x8c0df1e8u)) {
        wr32(0x8c0df1e4u, 0);
    }

    return 0;
}
