#include "tc_rt.h"

/* Argument block for a call that passes integer arguments in r4/r5 only. */
static TcArgs args_r(u32 r4, u32 r5)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    a.r[0] = r4;
    a.r[1] = r5;
    return a;
}

static void call_r1(u32 target, u32 r4)
{
    TcArgs a = args_r(r4, 0u);
    (void)tc_call(target, &a);
}

static void call_r2(u32 target, u32 r4, u32 r5)
{
    TcArgs a = args_r(r4, r5);
    (void)tc_call(target, &a);
}

static f32 callf_r2(u32 target, u32 r4, u32 r5)
{
    TcArgs a = args_r(r4, r5);
    return tc_callf(target, &a);
}

static f32 callf_fr4(u32 target, f32 fr4)
{
    TcArgs a = args_r(0u, 0u);
    a.fr[0] = fr4;
    return tc_callf(target, &a);
}

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Six 8-byte blocks. Each block reads its low and high word, then writes both. */
static void copy48(u32 dst, u32 src)
{
    u32 off;
    for (off = 0u; off < 48u; off += 8u) {
        u32 lo = rd32(src + off);
        u32 hi = rd32(src + off + 4u);
        wr32(dst + off, lo);
        wr32(dst + off + 4u, hi);
    }
}

/* Cross product of y and x, stored to the frame: c1 at +0x14, c2 at +0x10, c0 at +0xc. */
static void cross_to_frame(u32 sp, f32 y0, f32 y1, f32 y2, f32 x0, f32 x1, f32 x2)
{
    f32 t1 = y1 * x2;
    f32 t2 = y2 * x1;
    f32 c0 = t1 - t2;
    f32 t3 = y0 * x1;
    f32 t4 = y1 * x0;
    f32 c1 = t3 - t4;
    f32 t5 = y2 * x0;
    f32 t6 = y0 * x2;
    f32 c2 = t5 - t6;
    wrf32(sp + 0x14u, c1);
    wrf32(sp + 0x10u, c2);
    wrf32(sp + 0x0cu, c0);
}

/* LAB_8c03c210: copy the block at Q+0x198 to Q+0x1c8. */
static void copy_l210(u32 q)
{
    copy48(q + 0x1c8u, q + 0x198u);
}

/* LAB_8c03c248: tail shared by the two exit paths that reach it. */
static void tail_l248(u32 q, u32 p, u32 sp)
{
    call_r1(0x8c014788u, q + 0x174u);
    call_r1(0x8c034768u, rd32(sp));
    wr32(p + 0x110u, 0u);
}

void fn_8c03bf3c(s32 param_4)
{
    /* r15 in the body: 0x8cffe000 - 0x1c (saved registers) - 0x3c (locals).
       The saved-register slots are not written: their caller values are not available here. */
    u32 r12 = (u32)param_4;
    u32 sp = 0x8cffdfa8u;
    u32 r8, r9, r10, r11, r13, flags, w, q4;
    f32 f0, f1, f2, f3, f4;

    r8 = rd32(r12 + 0x10cu);
    flags = rd32(r8 + 0x214u);
    r11 = 0u;
    if ((flags & 0x1u) != 0u) {
        r11 = r11 + 1u;
    }
    if ((flags & 0x2u) != 0u) {
        r11 = r11 + 1u;
    }
    if ((flags & 0x4u) != 0u) {
        r11 = r11 + 1u;
    }
    if ((flags & 0x8u) != 0u) {
        r11 = r11 + 1u;
    }
    r9 = rd32(r12 + 0x108u);
    r10 = r9;
    r13 = r8 + 0xd8u;
    wr32(sp, r9 + 0x54u);
    wrf32(sp + 4u, rdf32(r8 + 0xe4u));
    call_r2(0x8c062e1e, sp + 0x18u, r10);

    w = rd32(r8 + 0x218u);
    if ((w & 0x1fu) == 0u) {
        if (r11 == 4u) {
            f0 = callf_r2(0x8c0612cc, sp + 0x24u, r13);
            if (fabs_f32(f0) > rdf32(0x8c03c0acu)) {
                q4 = rd32(r12 + 0x10cu);
                copy48(q4 + 0x198u, r10);
                copy48(q4 + 0x1c8u, r10);
                wr32(q4 + 0x1f8u, rd32(r13));
                wr32(q4 + 0x1fcu, rd32(r13 + 4u));
                wr32(q4 + 0x200u, rd32(r13 + 8u));
                wrf32(q4 + 0x204u, rdf32(sp + 4u));
            }
        }
        wr32(r12 + 0x64u, rd32(r12 + 0x64u) & 0xfffffeffu);
    }

    if ((rd32(r12 + 0x64u) & 0x100u) != 0u && rd32(0x8c0a76c4u) > rd32(r8 + 0x21cu)) {
        r11 = rd32(r12 + 0x10cu);
        wr32(r12 + 0x64u, rd32(r12 + 0x64u) & 0xfffffeffu);
        wrf32(sp + 8u, rdf32(0x8c03c0b4u));
        f1 = callf_r2(0x8c061378, r10 + 0x24u, r11 + 0x1bcu);
        if (f1 > rdf32(sp + 8u)) {
            f2 = callf_r2(0x8c061378, r10 + 0x24u, r11 + 0x1ecu);
            wrf32(sp - 4u, f2);
            f3 = callf_fr4(0x8c03bf36u, rdf32(0x8c03c1fcu));
            if (rdf32(sp - 4u) > f3) {
                wr32(sp + 0x24u, rd32(r13));
                wr32(sp + 0x28u, rd32(r13 + 4u));
                wr32(sp + 0x2cu, rd32(r13 + 8u));
                f4 = callf_r2(0x8c0612cc, sp + 0x24u, sp + 0x30u);
                if (fabs_f32(f4) > rdf32(0x8c03c204u)) {
                    wr32(sp + 0x30u, rd32(sp + 0x18u));
                    wr32(sp + 0x34u, rd32(sp + 0x1cu));
                    wr32(sp + 0x38u, rd32(sp + 0x20u));
                }
                cross_to_frame(sp,
                               rdf32(sp + 0x24u), rdf32(sp + 0x28u), rdf32(sp + 0x2cu),
                               rdf32(sp + 0x30u), rdf32(sp + 0x34u), rdf32(sp + 0x38u));
                call_r2(0x8c0612f4u, sp + 0x18u, sp + 0x0cu);
                cross_to_frame(sp,
                               rdf32(sp + 0x18u), rdf32(sp + 0x1cu), rdf32(sp + 0x20u),
                               rdf32(sp + 0x24u), rdf32(sp + 0x28u), rdf32(sp + 0x2cu));
                call_r2(0x8c0612f4u, sp + 0x30u, sp + 0x0cu);
                call_r2(0x8c062e1e, r10, sp + 0x18u);
                copy48(r11 + 0x1c8u, r10);
            } else {
                copy_l210(r11);
            }
        } else {
            copy_l210(r11);
        }
        tail_l248(r8, r10, sp);
    } else {
        /* LAB_8c03c25e */
        call_r1(0x8c03c280u, r12);
        call_r2(0x8c03c3a0u, r12, r11);
        call_r2(0x8c03c530u, r12, r11);
    }
}
