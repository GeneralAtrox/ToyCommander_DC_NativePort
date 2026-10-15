#include "tc_rt.h"

void fn_8c046402(s32 param_r4)
{
    /* r15 is 0x8cffe000 at entry; 7 pushes and add #-0x40 leave sp 92 bytes below it. */
    u32 sp = 0x8cffe000u - 0x5cu;
    u32 r11 = (u32)param_r4;
    u32 r10;
    u32 r12;
    u32 o;
    u32 node;
    u32 nd1;
    u32 p;
    u32 g;
    u32 n;
    u32 q;
    u32 pp;
    u32 ty;
    u32 idx;
    u32 rv;
    f32 f4;
    f32 ret;

    if ((rd32(r11 + 0x64u) & 0x10u) != 0u) {
        goto done;
    }
    wr32(r11 + 0x64u, rd32(r11 + 0x64u) & 0xfffbffffu);
    p = r11 + 0xacu;
    wr32(sp, p);
    if (rd32(p) == 0xffffffffu) {
        goto done;
    }
    r10 = rd32(r11 + 0x108u);
    if (rd32(r10 + 0x34u) == 0u) {
        goto done;
    }

    g = rd32(0x8c0c78a0u);
    r12 = rd32(r11 + 0x10cu);
    wr32(sp + 0x4u, rd32(g + 0xccu));
    wr32(sp + 0x30u, rd32(sp + 0x4u) + 0xacu);
    wr32(sp + 0x10u, 0u);
    wr32(sp + 0x28u, rd32(r11 + 0x100u));
    ty = rd32(rd32(sp + 0x28u));
    wr32(sp + 0xcu, (ty == 7u || ty == 8u || ty == 9u || ty == 10u) ? 1u : 0u);

    o = rd32(g + 0xccu);
    wr32(o, rd32(o) + 1u);
    n = rd32(rd32(sp + 0x4u) + 0x3cu);
    wr32(sp + 0x14u, rd32(rd32(sp + 0x4u) + 0x40u) * n);
    wr32(sp + 0x1cu, rd32(p + 0x8u) * rd32(sp + 0x14u));
    wr32(sp + 0x2cu, rd32(p + 0x4u) * n);
    wr32(sp + 0x18u, rd32(p + 0x8u));
    goto LAB_7ac;

LAB_7ac:
    if ((s32)rd32(sp + 0x18u) >= (s32)rd32(p + 0x14u)) {
        goto LAB_7ba;
    }
    wr32(sp + 0x24u, rd32(sp + 0x2cu));
    wr32(sp + 0x20u, rd32(p + 0x4u));

LAB_790:
    if ((s32)rd32(sp + 0x20u) >= (s32)rd32(p + 0x10u)) {
        goto LAB_79e;
    }
    wr32(sp + 0x8u, rd32(p));

LAB_772:
    if ((s32)rd32(sp + 0x8u) >= (s32)rd32(p + 0xcu)) {
        goto LAB_780;
    }
    idx = rd32(sp + 0x8u) + rd32(sp + 0x1cu);
    idx = idx + rd32(sp + 0x24u);
    node = rd32(rd32(sp + 0x30u) + idx * 12u + 4u);

LAB_764:
    if (node == 0u) {
        goto LAB_76c;
    }
    if (rd32(node + 0x8u) != 7u) {
        goto LAB_762;
    }

    nd1 = rd32(node + 0x4u);
    if (rd32(nd1) == rd32(rd32(sp + 0x4u))) {
        goto LAB_762;
    }
    wr32(nd1, rd32(rd32(sp + 0x4u)));
    o = rd32(nd1 + 0x60u);
    if ((s32)rd32(o + 0x4u) <= 3) {
        goto LAB_762;
    }
    {
        TcArgs ca = { { r10 + 0x24u, o, 0u, 0u }, { 0 }, { 0 } };
        rv = tc_call(0x8c04993cu, &ca);
    }
    if (rv == 0u) {
        goto LAB_762;
    }

    ty = rd32(o + 0x4u);
    if (ty == 4u) {
        goto LAB_584;
    }
    if (ty == 5u) {
        goto LAB_5ea;
    }
    if (ty == 6u) {
        goto LAB_61c;
    }
    if (ty == 7u) {
        goto LAB_662;
    }
    if (ty == 8u) {
        goto LAB_6d8;
    }
    if (ty == 10u) {
        goto LAB_70a;
    }
    goto LAB_762;

LAB_584:
    if (rd32(sp + 0xcu) == 0u) {
        goto LAB_762;
    }
    pp = rd32(r11 + 0x10cu);
    if (rd32(pp + 0xe8u) == rd32(o)) {
        goto LAB_5e4;
    }
    if (rd32(sp + 0x10u) != 0u) {
        goto LAB_5e4;
    }
    if (rd32(pp + 0xe8u) == 0u) {
        wr32(pp + 0xecu, rd32(pp + 0xd8u));
        wr32(pp + 0xf0u, rd32(pp + 0xdcu));
        wr32(pp + 0xf4u, rd32(pp + 0xe0u));
        wrf32(pp + 0xf8u, rdf32(pp + 0xe4u));
    }
    wr32(pp + 0xe8u, rd32(o));
    wr32(pp + 0xd8u, rd32(o + 0x18u));
    wr32(pp + 0xdcu, rd32(o + 0x1cu));
    wr32(pp + 0xe0u, rd32(o + 0x20u));
    wrf32(pp + 0xe4u, rdf32(o + 0x24u));

LAB_5e4:
    wr32(sp + 0x10u, rd32(o));
    goto LAB_762;

LAB_5ea:
    if (rd32(sp + 0xcu) == 0u) {
        goto LAB_762;
    }
    if (rd32(sp + 0x10u) != 0u) {
        goto LAB_762;
    }
    pp = rd32(r11 + 0x10cu);
    wr32(pp + 0xd8u, rd32(o + 0x18u));
    wr32(pp + 0xdcu, rd32(o + 0x1cu));
    wr32(pp + 0xe0u, rd32(o + 0x20u));
    wrf32(pp + 0xe4u, rdf32(o + 0x24u));
    goto LAB_762;

LAB_61c:
    {
        TcArgs ca = { { r10 + 0x24u, o, 0u, 0u }, { 0 }, { 0 } };
        ret = tc_callf(0x8c0499b0u, &ca);
    }
    f4 = ret;
    if (f4 > 0.0f) {
        goto LAB_632;
    }
    goto LAB_762;

LAB_632:
    wrf32(r12 + 0x90u, rdf32(o + 0x18u));
    wrf32(r12 + 0x94u, rdf32(o + 0x1cu));
    wrf32(r12 + 0x98u, rdf32(o + 0x20u));
    wrf32(r12 + 0x9cu, rdf32(o + 0x24u));
    wrf32(r12 + 0xa0u, f4);
    wr32(r11 + 0x64u, rd32(r11 + 0x64u) | 0x40000u);
    goto LAB_762;

LAB_662:
    {
        TcArgs ca = { { r10, o + 0x18u, 0x30u, 0u }, { 0 }, { 0 } };
        (void)tc_call(0x8c04efa8u, &ca);
    }
    {
        TcArgs ca = { { r11, 0x40000005u, r10 + 0x24u, 0u }, { 0 }, { 0 } };
        (void)tc_call(0x8c041cfeu, &ca);
    }
    wr32(sp - 0x4u, 0u);
    wr32(sp - 0x8u, 0u);
    wr32(sp - 0xcu, 0u);
    {
        TcArgs ca = { { 0x40000001u, 0u, 0u, 0u }, { 0 }, { 0 } };
        rv = tc_call(0x8c040f5au, &ca);
    }
    {
        TcArgs ca = { { rv, 0u, r10, 0u }, { 0 }, { rd32(sp - 0xcu), rd32(sp - 0x8u), rd32(sp - 0x4u) } };
        (void)tc_call(0x8c065df6u, &ca);
    }
    if ((rd32(r11 + 0x64u) & 0x80u) != 0u) {
        TcArgs ca = { { r11, 0u, 0u, 0u }, { 0 }, { 0 } };
        (void)tc_call(0x8c03a45cu, &ca);
    }
    goto LAB_762;

LAB_6d8:
    f4 = 1.0f;
    goto LAB_632;

LAB_70a:
    wrf32(sp + 0x38u, rdf32(r10 + 0x28u));
    wrf32(sp + 0x34u, rdf32(o + 0x28u));
    wrf32(sp + 0x3cu, rdf32(o + 0x30u));
    {
        TcArgs ca = { { sp + 0x34u, o, 0u, 0u }, { 0 }, { 0 } };
        ret = tc_callf(0x8c0499b0u, &ca);
    }
    f4 = ret;
    if (f4 > 0.0f) {
        goto LAB_632;
    }
    goto LAB_762;

LAB_762:
    node = rd32(node);
    goto LAB_764;

LAB_76c:
    wr32(sp + 0x8u, rd32(sp + 0x8u) + 1u);
    goto LAB_772;

LAB_780:
    wr32(sp + 0x20u, rd32(sp + 0x20u) + 1u);
    wr32(sp + 0x24u, rd32(sp + 0x24u) + rd32(rd32(sp + 0x4u) + 0x3cu));
    goto LAB_790;

LAB_79e:
    wr32(sp + 0x18u, rd32(sp + 0x18u) + 1u);
    wr32(sp + 0x1cu, rd32(sp + 0x1cu) + rd32(sp + 0x14u));
    goto LAB_7ac;

LAB_7ba:
    if (rd32(sp + 0xcu) == 0u) {
        goto done;
    }
    q = rd32(r11 + 0x10cu);
    if (rd32(sp + 0x10u) != 0u) {
        goto done;
    }
    if ((s32)rd32(q + 0xe8u) <= 0) {
        goto done;
    }
    wr32(q + 0xe8u, 0u);
    wr32(q + 0xd8u, rd32(q + 0xecu));
    wr32(q + 0xdcu, rd32(q + 0xf0u));
    wr32(q + 0xe0u, rd32(q + 0xf4u));
    wrf32(q + 0xe4u, rdf32(q + 0xf8u));

done:
    return;
}
