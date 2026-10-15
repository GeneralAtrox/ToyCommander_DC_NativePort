#include "tc_rt.h"

/* Frame: r15 is 0x8cffe000 at entry; the prologue pushes 7 words and then subtracts 0x78,
 * so the locals start at sp = entry r15 - 0x94. */

static f32 f32_abs(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

static void bump(u32 addr)
{
    wr32(addr, rd32(addr) + 1u);
}

/* Callee stack words at @(0,r15)..@(28,r15) as they are at the call. Registers are cleared. */
static void set_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
}

/* One object of the first loop (index k, object o). */
static void scan_object(u32 sp, u32 p, u32 k, u32 o)
{
    TcArgs args;
    u32 slot;
    u32 q;
    u32 val;
    u32 r0;
    u32 r2;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 a;
    f32 b;
    int hit;

    slot = sp + 0x68 + 4 * k;
    wr32(slot, 0xffffffffu);
    if ((rd32(o) & 9u) == 0) {
        return;
    }
    if (o == p) {
        return;
    }
    q = rd32(o + 0x84);
    if (q == 0) {
        return;
    }
    if ((rd32(q + 0x64) & 2u) != 0) {
        return;
    }

    val = rd32(q + 0x108);
    wr32(sp, val);
    set_args(&args, sp);
    args.r[0] = sp + 0x3c;
    args.r[1] = 0x8c0fd58cu;
    args.r[2] = val + 0x24;
    (void)tc_call(0x8c063198u, &args);

    set_args(&args, sp);
    args.r[0] = sp + 0x2c;
    args.r[1] = sp + 0x3c;
    r0 = tc_call(0x8c061f60u, &args);

    if (r0 != 0) {
        /* test A: P.74 + 0.0 > sp30 */
        fr3 = 0.0f;
        fr2 = rdf32(p + 0x74);
        fr2 = fr2 + fr3;
        fr1 = rdf32(sp + 0x30);
        hit = fr2 > fr1;

        /* test B: P.78 + 0.0 > sp34 */
        if (!hit) {
            fr2 = rdf32(p + 0x78);
            fr2 = fr2 + fr3;
            fr3 = rdf32(sp + 0x34);
            hit = fr2 > fr3;
        }

        /* test C: sp30 > P.74 + (f32)P.6c */
        if (!hit) {
            r2 = rd32(p + 0x6c);
            fr2 = rdf32(p + 0x74);
            fr3 = (f32)(s32)r2;
            fr2 = fr2 + fr3;
            fr3 = rdf32(sp + 0x30);
            hit = fr3 > fr2;
        }

        /* test D: sp34 > P.78 + (f32)P.70; otherwise the object is skipped */
        if (!hit) {
            r2 = rd32(p + 0x70);
            fr2 = rdf32(p + 0x78);
            fr3 = (f32)(s32)r2;
            fr2 = fr2 + fr3;
            fr3 = rdf32(sp + 0x34);
            hit = fr3 > fr2;
        }

        if (!hit) {
            return;
        }
    }

    a = f32_abs(rdf32(sp + 0x3c));
    b = f32_abs(rdf32(sp + 0x40));
    if (a > b) {
        if (0.0f > rdf32(sp + 0x3c)) {
            wr32(slot, 0x40000004u);
            bump(sp + 0x10);
        } else {
            wr32(slot, 0x40000003u);
            bump(sp + 0x4);
        }
    } else {
        if (0.0f > rdf32(sp + 0x40)) {
            wr32(slot, 0x40000002u);
            bump(sp + 0xc);
        } else {
            wr32(slot, 0x40000001u);
            bump(sp + 0x8);
        }
    }
}

/* One X block of the second loop: call 8c015e54, then add the literal at mx to the word at dst. */
static void stage2_call(u32 sp, u32 slot, u32 g, u32 off4, u32 off5, u32 offd, u32 mx)
{
    TcArgs args;
    u32 dst;
    f32 f2;
    f32 f3;

    set_args(&args, sp);
    args.r[0] = rd32(slot);
    args.r[1] = rd32(g + 0x84);
    args.fr[0] = rdf32(rd32(sp + off4));
    args.fr[1] = rdf32(rd32(sp + off5));
    (void)tc_call(0x8c015e54u, &args);

    dst = rd32(sp + offd);
    f3 = rdf32(mx);
    f2 = rdf32(dst);
    f2 = f2 + f3;
    wrf32(dst, f2);
}

static void stage2_item(u32 sp, u32 j, u32 mx3, u32 mx4, u32 mx1, u32 mx2)
{
    u32 slot;
    u32 g;
    u32 v;

    slot = sp + 0x68 + 4 * j;
    g = 0x8c0d5904u + 620u * j;
    v = rd32(slot);
    if (v == 0x40000003u) {
        stage2_call(sp, slot, g, 0x1c, 0x04, 0x04, mx3);
    } else if (v == 0x40000004u) {
        stage2_call(sp, slot, g, 0x18, 0x08, 0x08, mx4);
    } else if (v == 0x40000001u) {
        stage2_call(sp, slot, g, 0x0c, 0x20, 0x0c, mx1);
    } else if (v == 0x40000002u) {
        stage2_call(sp, slot, g, 0x10, 0x14, 0x10, mx2);
    }
}

void fn_8c03f0e8(u32 param_2)
{
    u32 sp = 0x8cffe000u - 0x94u;
    u32 p = param_2;
    u32 q;
    u32 k;
    s32 cnt;
    f32 m0;
    f32 m1;
    f32 m2;
    f32 f2;
    f32 f3;

    q = rd32(p + 0x84);
    if ((rd32(q + 0x64) & 2u) != 0) {
        return;
    }

    m0 = rdf32(0x8c03f228u);
    f3 = rdf32(p + 0x7c);
    f2 = rdf32(p + 0x74);
    f2 = f2 + f3;
    f2 = f2 * m0;
    wrf32(sp + 0x28, f2);
    f3 = rdf32(p + 0x80);
    f2 = rdf32(p + 0x78);
    f2 = f2 + f3;
    f2 = f2 * m0;
    wrf32(sp + 0x24, f2);
    wr32(sp + 0x4, 0);
    wr32(sp + 0x10, 0);
    wr32(sp + 0x8, 0);
    wr32(sp + 0xc, 0);

    for (k = 0; k < 4; k++) {
        scan_object(sp, p, k, 0x8c0d5904u + 620u * k);
    }

    m1 = rdf32(0x8c03f718u);
    m2 = rdf32(0x8c03f71cu);

    cnt = (s32)rd32(sp + 0x4);
    if (cnt > 0) {
        f3 = rdf32(p + 0x74);
        wrf32(sp + 0x58, f3);
        f2 = rdf32(sp + 0x24);
        f3 = (f32)(s32)rd32(sp + 0x4);
        f3 = f3 * m1;
        f2 = f2 - f3;
        wrf32(sp + 0x48, f2);
    }

    cnt = (s32)rd32(sp + 0x10);
    if (cnt > 0) {
        f3 = rdf32(p + 0x7c);
        f3 = f3 + m2;
        wrf32(sp + 0x5c, f3);
        f2 = rdf32(sp + 0x24);
        f3 = (f32)(s32)rd32(sp + 0x10);
        f3 = f3 * m1;
        f2 = f2 - f3;
        wrf32(sp + 0x4c, f2);
    }

    cnt = (s32)rd32(sp + 0x8);
    if (cnt > 0) {
        f2 = rdf32(sp + 0x28);
        f3 = (f32)(s32)rd32(sp + 0x8);
        f3 = f3 * m1;
        f2 = f2 - f3;
        wrf32(sp + 0x60, f2);
        f3 = rdf32(p + 0x78);
        wrf32(sp + 0x50, f3);
    }

    cnt = (s32)rd32(sp + 0xc);
    if (cnt > 0) {
        f2 = rdf32(sp + 0x28);
        f3 = (f32)(s32)rd32(sp + 0xc);
        f3 = f3 * m1;
        f2 = f2 - f3;
        wrf32(sp + 0x64, f2);
        f3 = rdf32(p + 0x80);
        f3 = f3 + m2;
        wrf32(sp + 0x54, f3);
    }

    wr32(sp + 0x4, sp + 0x48);
    wr32(sp + 0x1c, sp + 0x58);
    wr32(sp + 0x8, sp + 0x4c);
    wr32(sp + 0x18, sp + 0x5c);
    wr32(sp + 0x20, sp + 0x50);
    wr32(sp + 0xc, sp + 0x60);
    wr32(sp + 0x14, sp + 0x54);
    wr32(sp + 0x10, sp + 0x64);

    stage2_item(sp, 0, 0x8c03f728u, 0x8c03f728u, 0x8c03f820u, 0x8c03f820u);
    wr32(sp, sp + 0x68 + 4);
    stage2_item(sp, 1, 0x8c03f820u, 0x8c03f820u, 0x8c03f820u, 0x8c03f93cu);
    wr32(sp, sp + 0x68 + 8);
    stage2_item(sp, 2, 0x8c03f93cu, 0x8c03f93cu, 0x8c03f93cu, 0x8c03f93cu);
    wr32(sp, sp + 0x68 + 12);
    stage2_item(sp, 3, 0x8c03f93cu, 0x8c03fa34u, 0x8c03fa34u, 0x8c03fa34u);
}
