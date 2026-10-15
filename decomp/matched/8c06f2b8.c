#include "tc_rt.h"

/* Callee 0x8c0500ea: u32 (r4, r5, r6). */
static u32 call_a(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(0x8c0500eaU, &a);
}

/* Callee 0x8c0510ce: void (r4, r5, r6, r7, fr4). */
static void call_c(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs a = { { r4, r5, r6, r7 },
                 { fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c0510ceU, &a);
}

/* u32 bits (as FPUL signed int) -> f32, the way the original does it:
 * float FPUL,FRn; and for a negative value adds 2^32 (FPUL = 0x4f800000). */
static f32 fl_from_bits(u32 bits)
{
    s32 si = (s32)bits;
    f32 f = (f32)si;
    if (si < 0) {
        f = f + 4294967296.0f;
    }
    return f;
}

void fn_8c06f2b8(u32 param_2, u32 param_3, u32 param_4)
{
    u32 sp = 0x8cffd9f0u;
    u32 b = param_2;
    u32 p3 = param_3;
    u32 x;
    u32 r1v;
    u32 r2v;
    u32 r3v;
    u32 r5v;
    u32 r6v;
    u32 r11;
    u32 q;
    u32 v;
    u32 xp;
    u32 w;
    u32 mn;
    u32 r5a;
    f32 f4;
    f32 f5;
    f32 f3;
    f32 f2;
    f32 f1;
    f32 f0;
    f32 c;

    wr32(sp + 0x8u, param_4);
    x = rd32(b + 0x930u);
    if (x == 0u) {
        r6v = rd32(b + 0x40u);
        r1v = call_a(rd32(b + 0x5cu), p3, r6v);
        wr32(b + 0x54u, r1v);
        r3v = rd32(b + 0x54u);
        wr32(b + 0x50u, r3v);
        r6v = rd32(b + 0x48u);
        r5v = rd32(b + 0x54u);
        r2v = call_a(rd32(b + 0x5cu), r5v, r6v);
        wr32(b + 0x54u, r2v);
        r3v = rd32(b + 0x48u);
        r2v = rd32(r3v);
        wr32(b + 0x58u, r2v);
        r3v = rd32(sp + 0x8u);
        wr32(b + 0x4cu, r3v);
    } else {
        r11 = call_a(rd32(b + 0x5cu), p3, sp + 0x30cu);
        (void)call_a(rd32(b + 0x930u), p3, sp + 0x1cu);
        wr32(b + 0x50u, r11);

        f4 = rdf32(b + 0x934u);
        r5a = rd32(b + 0x40u);
        r5a = r5a + 8u;
        q = rd32(b + 0x5cu);
        wr32(sp + 0x18u, q);
        v = rd32(q);
        wr32(sp + 0x4u, v);
        xp = rd32(b + 0x930u);
        wr32(sp + 0x14u, xp);
        w = rd32(xp);
        wr32(sp + 0x0u, w);
        mn = (v >= w) ? w : v;
        call_c(mn, r5a, sp + 0x314u, sp + 0x24u, f4);

        r2v = call_a(rd32(b + 0x5cu), r11, sp + 0x30cu);
        wr32(b + 0x54u, r2v);
        (void)call_a(rd32(b + 0x930u), r11, sp + 0x1cu);

        f5 = rdf32(b + 0x934u);
        r3v = rd32(sp + 0x30cu);
        f3 = fl_from_bits(r3v);
        f2 = f5;
        r3v = rd32(sp + 0x1cu);
        f0 = 1.0f;
        f2 = -f2;
        f2 = f2 + f0;
        f1 = fl_from_bits(r3v);
        f2 = f2 * f1;
        f0 = f3;
        c = rdf32(0x8c06f3ecu);
        f3 = c;
        f2 = f2 + f0 * f5;
        if (f2 > f3) {
            f4 = f2;
            f3 = f4;
            c = rdf32(0x8c06f3f0u);
            f3 = f3 + c;
        } else {
            f4 = f2;
            f3 = f4;
        }
        r2v = (u32)sh4_ftrc(f3);
        wr32(b + 0x58u, r2v);

        f4 = rdf32(b + 0x934u);
        r5a = rd32(b + 0x48u);
        r5a = r5a + 8u;
        q = rd32(b + 0x5cu);
        wr32(sp + 0x10u, q);
        v = rd32(q);
        wr32(sp + 0x0u, v);
        xp = rd32(b + 0x930u);
        wr32(sp + 0xcu, xp);
        w = rd32(xp);
        wr32(sp + 0x4u, w);
        mn = (v >= w) ? w : v;
        call_c(mn, r5a, sp + 0x314u, sp + 0x24u, f4);

        r3v = rd32(sp + 0x310u);
        wr32(b + 0x0u, r3v);
        r2v = rd32(sp + 0x8u);
        wr32(b + 0x4cu, r2v);
    }
    wrf32(b + 0x34u, 0.0f);
}
