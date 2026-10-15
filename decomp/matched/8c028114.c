#include "tc_rt.h"

/* Fills the argument registers of a call and the stack words at @(0,r15)..@(28,r15).
 * Argument registers the original does not set for this callee are passed as zero. */
static void set_args(TcArgs *a, u32 sp, u32 r4, u32 r5, u32 r6, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = 0u;
    a->fr[0] = fr4;
    a->fr[1] = fr5;
    a->fr[2] = fr6;
    a->fr[3] = fr7;
    for (i = 4u; i < 8u; i++) {
        a->fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

/* One unrolled element of the loop at 0x8c0281b4. e is the element index (r11) and mul_addr is the
 * address of the constant that fr0 (the callee's fr0) is multiplied by. */
static void loop_elem(u32 sp, u32 e, u32 mul_addr)
{
    TcArgs a;
    f32 f0;
    u32 off;

    if (rd32(0x8c0a5a78u) == e) {
        set_args(&a, sp, rd32(0x8c0a76c4u) * 60u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        f0 = tc_callf(0x8c0611c8u, &a);
        f0 = f0 * rdf32(mul_addr);
        off = (e == 0u) ? 0u : rd32(sp);
        wr32(sp + 0x24u + off, ((u32)(u8)((u32)sh4_ftrc(f0) + 128u) << 16) | 0xff0020ffu);
        wrf32(sp + 0x14u + off, 3.0f);
    } else {
        off = e * 4u;
        wr32(sp + 0x24u + off, 0xff4040ffu);
        wrf32(sp + 0x14u + off, 1.0f);
    }
}

void fn_8c028114(void)
{
    const u32 sp = 0x8cffdfb0u;
    TcArgs a;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;

    set_args(&a, sp, 0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, rdf32(0x8c028200u), 0.0f, 0.0f, 0.0f);
    tc_call(0x8c028f9au, &a);

    f7 = rdf32(0x8c02820cu);
    f6 = rdf32(0x8c028214u);
    f5 = rdf32(0x8c028218u);
    set_args(&a, sp, 0x8c0d220cu, 0x32u, 0u, rdf32(0x8c02821cu), f5, f6, f7);
    tc_call(0x8c02c670u, &a);

    f7 = rdf32(0x8c02820cu);
    f6 = rdf32(0x8c028224u);
    f5 = rdf32(0x8c028218u);
    set_args(&a, sp, 0x8c0d2210u, 0x32u, 1u, rdf32(0x8c02821cu), f5, f6, f7);
    tc_call(0x8c02c670u, &a);

    f7 = rdf32(0x8c02820cu);
    f6 = rdf32(0x8c02822cu);
    f5 = rdf32(0x8c028218u);
    set_args(&a, sp, 0x8c0d2214u, 0x32u, 2u, rdf32(0x8c02821cu), f5, f6, f7);
    tc_call(0x8c02c670u, &a);

    f7 = rdf32(0x8c02820cu);
    f6 = rdf32(0x8c028234u);
    f5 = rdf32(0x8c028218u);
    set_args(&a, sp, 0x8c0d2218u, 0x32u, 3u, rdf32(0x8c02821cu), f5, f6, f7);
    tc_call(0x8c02c670u, &a);

    set_args(&a, sp, 0x8c0fc51cu, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c0553fcu, &a);

    f3 = rdf32(0x8c028240u);
    wrf32(0x8c0a77a0u, f3);

    loop_elem(sp, 0u, 0x8c02825cu);
    wr32(sp, 4u);
    loop_elem(sp, 1u, 0x8c0284e8u);
    wr32(sp, 8u);
    loop_elem(sp, 2u, 0x8c0284e8u);
    wr32(sp, 12u);
    loop_elem(sp, 3u, 0x8c0284e8u);

    f4 = -1.0f;
    wrf32(sp + 8u, (f32)(s32)rd32(0x8c0d220cu));
    wrf32(sp + 0xcu, (f32)(s32)rd32(0x8c0d2210u));
    f2 = rdf32(0x8c0fc430u);
    f3 = (f32)(s32)rd32(0x8c0d2214u);
    f2 = f2 - f3;
    f2 = f2 + f4;
    wrf32(sp + 0x10u, f2);
    f2 = rdf32(0x8c0fc434u);
    f3 = (f32)(s32)rd32(0x8c0d2218u);
    f2 = f2 - f3;
    f2 = f2 + f4;
    f3 = 1.0f;
    wrf32(sp + 4u, f2);

    f4 = rdf32(sp + 0x14u);
    if (f3 > f4) {
        f4 = f3;
    }
    f3 = rdf32(0x8c028508u);
    f4 = f4 * f3;
    wrf32(0x8c0a77f4u, f4);
    f7 = rdf32(sp + 4u);
    f6 = rdf32(sp + 8u);
    f5 = rdf32(sp + 0xcu);
    set_args(&a, sp, rd32(sp + 0x24u), 0u, 0u, f6, f5, f6, f7);
    tc_call(0x8c054adcu, &a);

    f3 = 1.0f;
    f4 = rdf32(sp + 0x18u);
    if (f3 > f4) {
        f4 = f3;
    }
    f3 = rdf32(0x8c028508u);
    f4 = f4 * f3;
    wrf32(0x8c0a77f4u, f4);
    f7 = rdf32(sp + 0xcu);
    f6 = rdf32(sp + 0x10u);
    f5 = f7;
    set_args(&a, sp, rd32(sp + 0x28u), 0u, 0u, rdf32(sp + 8u), f5, f6, f7);
    tc_call(0x8c054adcu, &a);

    f3 = 1.0f;
    f4 = rdf32(sp + 0x1cu);
    if (f3 > f4) {
        f4 = f3;
    }
    f3 = rdf32(0x8c028508u);
    f4 = f4 * f3;
    wrf32(0x8c0a77f4u, f4);
    f7 = rdf32(sp + 4u);
    f6 = rdf32(sp + 0x10u);
    f5 = rdf32(sp + 0xcu);
    set_args(&a, sp, rd32(sp + 0x2cu), 0u, 0u, f6, f5, f6, f7);
    tc_call(0x8c054adcu, &a);

    f3 = 1.0f;
    f4 = rdf32(sp + 0x20u);
    if (f3 > f4) {
        f4 = f3;
    }
    f3 = rdf32(0x8c028508u);
    f4 = f4 * f3;
    wrf32(0x8c0a77f4u, f4);
    f7 = rdf32(sp + 4u);
    f6 = rdf32(sp + 0x10u);
    f5 = f7;
    set_args(&a, sp, rd32(sp + 0x30u), 0u, 0u, rdf32(sp + 8u), f5, f6, f7);
    tc_call(0x8c054adcu, &a);

    f4 = 1.0f;
    f3 = rdf32(0x8c028508u);
    f4 = f4 * f3;
    wrf32(0x8c0a77f4u, f4);
    f2 = rdf32(0x8c028510u);
    wrf32(0x8c0a77a0u, f2);
    set_args(&a, sp, 0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    tc_call(0x8c027f44u, &a);
}
