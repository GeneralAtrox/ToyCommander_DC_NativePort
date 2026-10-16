#include "tc_rt.h"

/* FAIL fixture: Ghidra's decompiler fails on this function (asm-only packet, signature from dataflow); here the
 * larger of the two stack floats passed to 8c05a85c in fr4 became the smaller. */

/* 8c05af04: Ghidra's decompiler fails on it (asm-only packet, signature from dataflow). Each vector block below
 * reads its inputs before it writes, as the original does, and keeps every float operation with its operands; every
 * call gets r4..r7 and fr4 exactly as the original sets them. a = r9, b = r8, s = r15 after the prologue. */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} V3;

static u32 f32_bits(f32 v)
{
    union {
        f32 f;
        u32 u;
    } x;
    x.f = v;
    return x.u;
}

static V3 ld3(u32 p)
{
    V3 v;
    v.x = rdf32(p);
    v.y = rdf32(p + 4);
    v.z = rdf32(p + 8);
    return v;
}

static void st3(u32 p, V3 v)
{
    wrf32(p + 8, v.z);
    wrf32(p + 4, v.y);
    wrf32(p, v.x);
}

static V3 cross3(V3 a, V3 b)
{
    V3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static V3 add3(V3 a, V3 b)
{
    V3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static V3 sub3(V3 a, V3 b)
{
    V3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static V3 scale3(V3 a, f32 k)
{
    V3 r;
    r.x = a.x * k;
    r.y = a.y * k;
    r.z = a.z * k;
    return r;
}

static u32 call(u32 target, u32 r4v, u32 r5v, u32 r6v, u32 r7v, f32 fr4v)
{
    TcArgs args = {0};
    args.r[0] = r4v;
    args.r[1] = r5v;
    args.r[2] = r6v;
    args.r[3] = r7v;
    args.fr[0] = fr4v;
    return tc_call(target, &args);
}

static f32 callf(u32 target, u32 r4v, u32 r5v, u32 r6v, u32 r7v, f32 fr4v)
{
    TcArgs args = {0};
    args.r[0] = r4v;
    args.r[1] = r5v;
    args.r[2] = r6v;
    args.r[3] = r7v;
    args.fr[0] = fr4v;
    return tc_callf(target, &args);
}

u32 fn_8c05af04(f32 param_fr4, f32 param_fr5, u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0, u32 param_s1)
{
    u32 a = param_r5 + 0x54;
    u32 b = param_r7 + 0x54;
    u32 out = param_r4;
    u32 sp = 0x8cffe000u;
    u32 s;
    int i;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* prologue: mov.l r13..r8,@-r15; sts.l PR,@-r15 (the caller's PR is not visible to C: nothing stored);
     * add #-0x70,r15 */
    for (i = 13; i >= 8; i--) {
        sp -= 4;
        wr32(sp, sh4_r(i));
    }
    s = sp - 4 - 0x70;

    wrf32(s + 0x8, param_fr4);
    wrf32(s + 0xc, param_fr5);
    /* 1000000.0f: literal at 0x8c05b0b0 (mova + fmov.s @r0,fr4), value inferred from dev diffs */
    wrf32(s + 0x4, 1000000.0f / rdf32(a + 0x84));
    fr4 = 1000000.0f / rdf32(b + 0x84);
    wrf32(s, fr4);
    call(0x8c062310u, s + 0x4c, param_s1, param_r6, param_r7, fr4);
    fr4 = rdf32(s + 0x4) + rdf32(s);
    call(0x8c0622f6u, s + 0x28, param_s1, param_r6, param_r7, fr4);
    call(0x8c05aa0cu, s + 0x28, param_r6, b, param_r7, fr4);
    call(0x8c05aa0cu, s + 0x28, param_s0, a, param_r7, fr4);

    st3(s + 0x1c, cross3(ld3(a + 0x6c), ld3(param_r6)));
    st3(s + 0x1c, add3(ld3(s + 0x1c), ld3(a + 0x54)));
    st3(s + 0x10, cross3(ld3(b + 0x6c), ld3(param_s0)));
    st3(s + 0x10, add3(ld3(s + 0x10), ld3(b + 0x54)));
    st3(s + 0x1c, sub3(ld3(s + 0x1c), ld3(s + 0x10)));
    fr4 = rdf32(s + 0x18);
    fr0 = callf(0x8c0612ccu, s + 0x1c, param_s1, s + 0x18, s + 0x1c, fr4);
    if (!(fr0 > 0.0f)) {
        /* LAB_8c05b06a: bra 0x8c05b230 -- r0 is the callee's r0 here, which tc_callf does not return */
        return f32_bits(fr0);
    }

    call(0x8c062d38u, s + 0x10, s + 0x4c, s + 0x1c, s + 0x1c, fr4);
    call(0x8c062696u, s + 0x4c, s + 0x4c, s + 0x10, s + 0x1c, fr4);
    st3(s + 0x4c, add3(ld3(s + 0x4c), ld3(s + 0x58)));
    st3(s + 0x64, scale3(ld3(s + 0x64), -1.0f - rdf32(s + 0x8)));
    st3(s + 0x4c, scale3(ld3(s + 0x4c), rdf32(s + 0xc) + -1.0f));
    st3(s + 0x1c, add3(ld3(s + 0x64), ld3(s + 0x4c)));
    fr4 = rdf32(s + 0x54);
    call(0x8c063082u, s + 0x4c, s + 0x28, s + 0x54, s + 0x1c, fr4);
    call(0x8c062d38u, out, s + 0x4c, s + 0x1c, s + 0x1c, fr4);

    st3(s + 0x1c, scale3(ld3(out), rdf32(s + 0x4)));
    st3(a + 0x54, add3(ld3(a + 0x54), ld3(s + 0x1c)));
    st3(s + 0x10, scale3(ld3(out), rdf32(s)));
    fr4 = rdf32(s + 0x18);
    call(0x8c05a894u, b + 0x54, b + 0x54, s + 0x10, s + 0x1c, fr4);
    call(0x8c05a8b4u, s + 0x1c, param_r6, out, s + 0x1c, fr4);
    call(0x8c05a876u, a + 0x78, s + 0x1c, out, s + 0x1c, fr4);
    call(0x8c05a8b4u, s + 0x10, param_s0, out, s + 0x1c, fr4);
    call(0x8c05a894u, b + 0x78, b + 0x78, s + 0x10, s + 0x1c, fr4);
    call(0x8c062d38u, a + 0x6c, a + 0x24, a + 0x78, s + 0x1c, fr4);
    call(0x8c062d38u, b + 0x6c, b + 0x24, b + 0x78, s + 0x1c, fr4);

    fr3 = rdf32(s);
    fr2 = rdf32(s + 0x4);
    fr4 = fr2 < fr3 ? fr2 : fr3;
    /* LAB_8c05b230: the epilogue restores r8..r13 and PR; r0 holds the callee's result */
    return call(0x8c05a85cu, out, out, b + 0x78, s + 0x1c, fr4);
}
