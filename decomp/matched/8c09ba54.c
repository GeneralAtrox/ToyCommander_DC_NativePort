#include "tc_rt.h"

/* Stream helpers: the 0x1044 pointer counter, the 0x10fc index counter and the 4-byte key at 0x10f8. */

static u32 pk_ptr(u32 g)
{
    u32 p = rd32(g + 0x1044u);
    wr32(g + 0x1044u, p + 1u);
    return p;
}

static u32 pk_key(u32 g)
{
    u32 i = rd32(g + 0x10fcu);
    wr32(g + 0x10fcu, i + 1u);
    return g + 0x10f8u + (i & 3u);
}

static u32 pk_byte(u32 g)
{
    u32 p = pk_ptr(g);
    u32 k = pk_key(g);
    u32 a = (u32)rd8(p);
    u32 c = (u32)rd8(k);
    return (a ^ c) & 0xffu;
}

/* First three stream bytes: b1 selects a pair slot Q = g+0x260+2*b1, b2 -> Q, b3 -> Q+1. Returns b1. */
static u32 ld3(u32 g, u32 f)
{
    u32 b1 = pk_byte(g);
    u32 q = g + 0x260u + 2u * b1;
    u32 b2;
    u32 b3;
    wr32(f - 4u, q);
    b2 = pk_byte(g);
    wr8(q, (u8)b2);
    b3 = pk_byte(g);
    wr8(q + 1u, (u8)b3);
    return b1;
}

static u32 s16_ext(u16 h)
{
    u32 v = (u32)h;
    if ((v & 0x8000u) != 0u) {
        v |= 0xffff0000u;
    }
    return v;
}

static u32 call_3b0(u32 g, u32 r5v)
{
    TcArgs a = {0};
    a.r[0] = g;
    a.r[1] = r5v;
    return tc_call(0x8c09b3b0u, &a);
}

static u32 call_040(u32 g, u32 r5v, u32 r6v)
{
    TcArgs a = {0};
    a.r[0] = g;
    a.r[1] = r5v;
    a.r[2] = r6v;
    return tc_call(0x8c09b040u, &a);
}

static u32 call_080(u32 g, u32 r5v, u32 r6v, u32 r7v, u32 s0, u32 s1)
{
    TcArgs a = {0};
    a.r[0] = g;
    a.r[1] = r5v;
    a.r[2] = r6v;
    a.r[3] = r7v;
    a.s[0] = s0;
    a.s[1] = s1;
    return tc_call(0x8c09b080u, &a);
}

static u32 call_164(u32 g, u32 r5v, u32 r6v, u32 r7v, u32 s0, u32 s1)
{
    TcArgs a = {0};
    a.r[0] = g;
    a.r[1] = r5v;
    a.r[2] = r6v;
    a.r[3] = r7v;
    a.s[0] = s0;
    a.s[1] = s1;
    return tc_call(0x8c09b164u, &a);
}

static u32 call_ed9a(u32 g4, u32 r5v, u32 r6v)
{
    TcArgs a = {0};
    a.r[0] = g4;
    a.r[1] = r5v;
    a.r[2] = r6v;
    return tc_call(0x8c08ed9au, &a);
}

/* Block 1 (LAB_8c09ba84). Returns b1 (r12). */
static u32 body1(u32 g, u32 b, u32 f)
{
    u32 b1 = ld3(g, f);
    u32 e;
    u32 e0;
    u32 e4;
    u32 e8;
    u32 e12;
    if (b1 == 0u) {
        call_040(g, b, 0u);
        return b1;
    }
    e = 0x8c0a3b3cu + 16u * b1;
    e12 = rd32(e + 12u);
    wr32(f - 4u, e12);
    e8 = rd32(e + 8u);
    wr32(f - 8u, e8);
    e4 = rd32(e + 4u);
    e0 = rd32(e);
    call_080(g, b1, e0, e4, e8, e12);
    return b1;
}

/* Block 2 (LAB_8c09bb5c). Returns b1 (r12). */
static u32 body2(u32 g, u32 b, u32 f)
{
    u32 b1 = ld3(g, f);
    u32 b4;
    u32 e;
    u32 e0;
    u32 e4;
    u32 e8;
    u32 e12;
    b4 = pk_byte(g);
    if (b1 == 0u) {
        call_040(g, b, b4);
        return b1;
    }
    e = 0x8c0a3b3cu + 16u * b1;
    wr32(f + 4u, e);
    wr32(f, e);
    e12 = rd32(e + 12u);
    wr32(f - 4u, e12);
    e8 = rd32(e + 8u);
    wr32(f - 8u, e8);
    e0 = rd32(e);
    e4 = rd32(e + 4u);
    if (b1 > 21u) {
        call_164(g, b4, e0, e4, e8, e12);
    } else {
        call_080(g, b4, e0, e4, e8, e12);
    }
    return b1;
}

/* Block 3 (LAB_8c09bc92). */
static void body3(u32 g, u32 b, u32 f)
{
    u32 b1 = ld3(g, f);
    u32 bc = pk_byte(g);
    u32 bd = pk_byte(g);
    u32 be = pk_byte(g);
    u32 bf = pk_byte(g);
    if (b1 == 0u) {
        call_040(g, b, 0u);
        return;
    }
    wr32(f - 4u, bf);
    wr32(f - 8u, be);
    call_080(g, b1, bc, bd, be, bf);
}

/* One unit of the table fill: p = r4 offset, q = r5 offset, off = read offset (0 or 0x80). */
static void tail_unit(u32 g, u32 r10, u32 p, u32 q, u32 off)
{
    u32 x0;
    u32 x1;
    u32 v;
    x0 = (u32)rd8(g + 0x260u + r10);
    v = s16_ext(rd16(g + 0x60u + (x0 << 8) + q + off));
    wr32(g + 0x644u + p, ((v << 16) + v) << 8);
    x1 = (u32)rd8(g + 0x261u + r10);
    v = s16_ext(rd16(g + 0x60u + (x1 << 8) + q + off));
    wr32(g + 0x444u + p, v);
}

/* Epilogue part (LAB_8c09bde6 onward), up to the return. */
static void tail_all(u32 g, u32 b, u32 r12)
{
    u32 r10 = r12 << 1;
    u32 k;
    u32 r4v;
    u32 r6v;
    u32 n;
    u32 i;
    u32 x;

    for (k = 0u; k < 32u; k++) {
        tail_unit(g, r10, 0x100u + 8u * k, 4u * k, 0u);
        tail_unit(g, r10, 0x104u + 8u * k, 4u * k + 2u, 0u);
    }
    for (k = 0u; k < 32u; k++) {
        tail_unit(g, r10, 8u * k, 4u * k, 0x80u);
        tail_unit(g, r10, 8u * k + 4u, 4u * k + 2u, 0x80u);
    }

    if (((u32)rd8(g + 0x1110u) > 3u) && (((u32)rd8(g + 0x1107u) & 2u) == 0u)) {
        call_ed9a(g + 0x444u, 0u, 0x200u);
    }

    r4v = rd32(g + 0x1080u);
    if (b != 0u) {
        r6v = rd32(b + 0x50u);
    } else {
        r6v = 0x8c09ce38u;
    }
    if (r6v == 0u || r6v == 0xffffffffu) {
        r6v = 0x8c09ce38u;
    }

    n = rd32(g + 0x2a0u);
    i = 0u;
    if (n != 0u) {
        do {
            wr32(g + 0x1060u + 4u * i, r4v);
            i = i + 1u;
            x = (u32)rd8(g + 0x59u);
            wr32(r4v + 4u * x, r6v);
            x = (u32)rd8(g + 0x59u);
            r4v = r4v + 4u * (x + 1u);
            n = rd32(g + 0x2a0u);
        } while (i < n);
    }
}

u32 fn_8c09ba54(s32 param_1, s32 param_2)
{
    u32 g = (u32)param_1;
    u32 b = (u32)param_2;
    u32 f = 0x8cffdfd8u;
    u32 r12 = 0u;
    u32 r9 = 0xa0000103u;
    s32 r;

    r = (s32)call_3b0(g, r9);
    while (r > 0) {
        r12 = body1(g, b, f);
        r = (s32)call_3b0(g, r9);
    }
    if (r >= 0) {
        tail_all(g, b, r12);
        return 0u;
    }

    r9 = 0xa000010bu;
    r = (s32)call_3b0(g, r9);
    while (r > 0) {
        r12 = body2(g, b, f);
        r = (s32)call_3b0(g, r9);
    }
    if (r >= 0) {
        tail_all(g, b, r12);
        return 0u;
    }

    r9 = 0xa000010eu;
    r = (s32)call_3b0(g, r9);
    while (r > 0) {
        body3(g, b, f);
        r = (s32)call_3b0(g, r9);
    }
    tail_all(g, b, r12);
    return 0u;
}
