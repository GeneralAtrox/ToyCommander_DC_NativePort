#include "tc_rt.h"

f32 fn_8c05ddee(u32 param_r4, u32 param_r5, u32 param_r6, s32 param_r7)
{
    /* Frame base: r15 after the prologue (sts.l PR,@-r15 ; add #-0x68,r15). */
    const u32 sp = 0x8cffdf94u;
    const u32 p7 = (u32)param_r7;
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 f1;
    f32 f2;
    f32 r;
    f32 c;
    f32 g;
    u32 ret;

    wr32(sp + 0x64, param_r4);
    wr32(sp + 0x60, param_r5);
    wr32(sp + 0x5c, param_r6);
    wr32(sp + 0x58, p7);
    wr32(sp + 0x54, 0x8c0ad6ecu);
    wrf32(sp + 0x50, rdf32(0x8c0a0ee4u));
    wr32(sp + 0x48, 0u);
    wr32(sp + 0x44, p7 + 0x70u);

    a.r[0] = rd32(sp + 0x64);
    a.fr[0] = rdf32(0x8c0a0ee4u);
    (void)tc_call(0x8c05d524u, &a);

    wr32(sp + 0x4c, 0u);

loop_check:
    if ((s32)rd32(sp + 0x4c) >= 6) {
        goto after_loop;
    }

    {
        u32 x = p7 + 0x10u + (u32)((s32)(s8)rd8(rd32(sp + 0x54))) * 12u;
        wr32(sp + 0x14, rd32(x));
        wr32(sp + 0x18, rd32(x + 4u));
        wr32(sp + 0x1c, rd32(x + 8u));
    }
    a.r[0] = sp + 0x20u;
    a.r[1] = sp + 0x14u;
    a.r[2] = rd32(sp + 0x60);
    (void)tc_call(0x8c05d5a4u, &a);

    a.r[0] = rd32(sp + 0x44);
    a.r[1] = sp + 0x20u;
    f1 = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 0x04, f1);

    if (!(0.0f > f1)) {
        wr32(sp + 0x48, rd32(sp + 0x48) + 1u);
        goto next;
    }

    a.r[0] = rd32(sp + 0x44);
    a.r[1] = rd32(sp + 0x5c);
    f2 = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 0x00, f2);

    c = rdf32(0x8c05dfe8u);
    if (!(c > f2)) {
        goto next;
    }

    r = f1 / f2;
    wrf32(sp + 0x04, r);
    if (0.0f > r) {
        goto next;
    }

    g = rdf32(sp + 0x50);
    if (!(g > r)) {
        goto next;
    }

    a.r[0] = sp + 0x08u;
    a.r[1] = rd32(sp + 0x5c);
    a.fr[0] = r;
    (void)tc_call(0x8c05d54cu, &a);

    a.r[0] = sp + 0x08u;
    a.r[1] = rd32(sp + 0x60);
    (void)tc_call(0x8c05d586u, &a);

    {
        u32 y = p7 + 0x10u + (u32)((s32)(s8)rd8(rd32(sp + 0x54) + 1u)) * 12u;
        wr32(sp + 0x20, rd32(y));
        wr32(sp + 0x24, rd32(y + 4u));
        wr32(sp + 0x28, rd32(y + 8u));
    }
    {
        u32 z = p7 + 0x10u + (u32)((s32)(s8)rd8(rd32(sp + 0x54) + 2u)) * 12u;
        wr32(sp + 0x2c, rd32(z));
        wr32(sp + 0x30, rd32(z + 4u));
        wr32(sp + 0x34, rd32(z + 8u));
    }
    {
        u32 w = p7 + 0x10u + (u32)((s32)(s8)rd8(rd32(sp + 0x54) + 3u)) * 12u;
        wr32(sp + 0x38, rd32(w));
        wr32(sp + 0x3c, rd32(w + 4u));
        wr32(sp + 0x40, rd32(w + 8u));
    }

    a.r[0] = sp + 0x08u;
    a.r[1] = sp + 0x14u;
    a.r[2] = rd32(sp + 0x58) + 0x70u + rd32(sp + 0x4c) * 12u;
    ret = tc_call(0x8c07f2a8u, &a);
    if (ret == 0u) {
        goto next;
    }

    {
        u32 out = rd32(sp + 0x64);
        u32 e0 = rd32(sp + 0x08);
        u32 e1 = rd32(sp + 0x0c);
        wr32(out, e0);
        wr32(out + 4u, e1);
        wr32(out + 8u, rd32(sp + 0x10));
        wrf32(sp + 0x50, rdf32(sp + 0x04));
    }

next:
    wr32(sp + 0x4c, rd32(sp + 0x4c) + 1u);
    wr32(sp + 0x54, rd32(sp + 0x54) + 4u);
    wr32(sp + 0x44, rd32(sp + 0x44) + 12u);
    goto loop_check;

after_loop:
    if (rd32(sp + 0x48) == 6u) {
        a.r[0] = rd32(sp + 0x64);
        a.fr[0] = 0.0f;
        (void)tc_call(0x8c05d524u, &a);
    }

    return rdf32(sp + 0x50);
}
