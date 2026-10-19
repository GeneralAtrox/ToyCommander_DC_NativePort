#include "tc_rt.h"

/* Frame base: r15 after the prologue (entry 0x8cffe000 - 12 - 0x484 = 0x8cffdb70). */

static u32 le16(u32 a)
{
    return (u32)rd8(a) | ((u32)rd8(a + 1u) << 8);
}

static u32 le32(u32 a)
{
    return le16(a) | (le16(a + 2u) << 16);
}

static u32 F(u32 o)
{
    return rd32(0x8cffdb70u + o);
}

static void S(u32 o, u32 v)
{
    wr32(0x8cffdb70u + o, v);
}

static u32 F16(u32 o)
{
    return (u32)rd16(0x8cffdb70u + o);
}

static void S16(u32 o, u32 v)
{
    wr16(0x8cffdb70u + o, (u16)v);
}

static TcArgs mk(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs t;
    u32 i;
    for (i = 0u; i < 4u; i++) {
        t.r[i] = 0u;
        t.rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0u;
    }
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    return t;
}

static u32 c_04f0cc(u32 a0)
{
    TcArgs t = mk(a0, 0u, 0u, 0u);
    return tc_call(0x8c04f0ccu, &t);
}

static void c_04f102(u32 a0)
{
    TcArgs t = mk(a0, 0u, 0u, 0u);
    (void)tc_call(0x8c04f102u, &t);
}

static u32 c_04eed8(u32 a0, u32 a1)
{
    TcArgs t = mk(a0, a1, 0u, 0u);
    return tc_call(0x8c04eed8u, &t);
}

static u32 c_067f80(u32 a0)
{
    TcArgs t = mk(a0, 0u, 0u, 0u);
    return tc_call(0x8c067f80u, &t);
}

static u32 c_067d18(u32 r0v, u32 r1v)
{
    TcArgs t = mk(0u, 0u, 0u, 0u);
    t.rlo[0] = r0v;
    t.rlo[1] = r1v;
    return tc_call(0x8c067d18u, &t);
}

static void c_06829c(u32 a0, u32 s0)
{
    TcArgs t = mk(a0, 0u, 0u, 0u);
    t.s[0] = s0;
    (void)tc_call(0x8c06829cu, &t);
}

u32 fn_8c090b1c(u32 param_1, u32 param_2)
{
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r0 = 0u;
    u32 w = 0u;
    u32 h = 0u;
    u32 t = 0u;
    u32 p = 0u;
    u32 ret = 0u;
    u32 ret2 = 0u;
    u32 idx = 0u;
    u32 lim = 0u;
    u32 e = 0u;
    u32 tbl = 0u;
    u32 mm = 0u;
    u32 rr = 0u;
    u32 bit = 0u;
    u32 x = 0u;
    u32 y = 0u;
    u32 st = 0u;
    u32 rowv = 0u;
    u32 off = 0u;
    u32 base = 0u;
    u32 out = 0u;
    u32 byte = 0u;
    u32 hi = 0u;
    u32 lo = 0u;

    /* prologue: pushes r9, r8, PR; frame base = 0x8cffdb70 */
    wr32(0x8cffdffcu, 0u);
    wr32(0x8cffdff8u, 0u);
    wr32(0x8cffdff4u, 0u);

    S(0x480, param_1);
    S(0x47c, param_2);
    S(0x458, 0u);
    S(0x50, 1u);
    S(0x4c, 0u);
    S(0x4, 1u);
    S(0x478, F(0x480) - 2u);

    if ((u32)rd16(F(0x478) + 2u) != 0x4d42u) {
        return 0u; /* jmp 0x8c0921c8 */
    }

    /* 0x8c090b5e: BITMAPFILEHEADER 'BM' ok */
    S(0x48, le32(F(0x478) + 0xcu));
    S(0x464, F(0x480) + F(0x48));
    r1 = F(0x478) + 0x10u;
    S(0x454, r1);
    r0 = le32(r1);
    if (r0 != 0x28u) {
        goto L_not28;
    }

    /* 0x8c090bd4: BITMAPINFOHEADER (biSize == 40) */
    S(0x474, r1);
    S(0x46c, le32(r1 + 4u));
    S(0x468, le32(F(0x474) + 8u));
    S16(0xa, (u32)rd16(F(0x474) + 14u));
    r2 = le32(F(0x474) + 0x10u);
    S(0xc, r2);

    if (F16(0xa) > 8u) {
        if (r2 != 3u) {
            goto L_e0c;
        }
    }
    /* 0x8c090c8e */
    r3 = 0u;
    goto L_cf2;

L_cac:
    /* palette copy: table at frame+0x54, 4 bytes per entry */
    idx = F(0x38);
    e = F(0x474) + 0x28u + (idx << 2);
    S(0u, e);
    tbl = 0x8cffdb70u + 0x54u + (idx << 2);
    wr8(tbl, rd8(e));
    wr8(tbl + 1u, rd8(e + 1u));
    wr8(tbl + 2u, rd8(e + 2u));
    wr8(tbl + 3u, rd8(e + 3u));
    r3 = idx + 1u;

L_cf2:
    S(0x38, r3);
    r2 = 0x100u;
    r1 = ((F(0x48) - 0x3au) >> 2) + 1u;
    if (r1 < r2) {
        r1 = (F(0x48) - 0x3au) >> 2;
        r2 = r1 + 1u;
    }
    if ((s32)F(0x38) < (s32)r2) {
        goto L_cac;
    }
    goto L_e0c;

L_not28:
    if (r0 != 0xcu) {
        return 0u; /* jmp 0x8c0921c8 */
    }

    /* 0x8c090d26: BITMAPCOREHEADER (biSize == 12) */
    S(0x470, F(0x454));
    S(0x46c, (u32)rd16(F(0x470) + 4u));
    S(0x468, (u32)rd16(F(0x470) + 6u));
    S16(0xa, (u32)rd16(F(0x470) + 0xau));
    S(0xc, 0u);
    if (F16(0xa) > 8u) {
        goto L_e0c;
    }
    S(0x38, 0u);

L_de2:
    ret = c_067d18(3u, F(0x48) - 0x1eu);
    if (ret + 1u >= 0x100u) {
        lim = 0x100u;
    } else {
        ret2 = c_067d18(3u, F(0x48) - 0x1eu);
        lim = ret2 + 1u;
    }
    if ((s32)F(0x38) < (s32)lim) {
        goto L_d74;
    }
    goto L_e0c;

L_d74:
    idx = F(0x38);
    tbl = 0x8cffdb70u + 0x54u + (idx << 2);
    e = F(0x470) + 0xcu + idx * 3u;
    wr8(tbl, rd8(e));
    wr8(tbl + 1u, rd8(e + 1u));
    wr8(tbl + 2u, rd8(e + 2u));
    wr8(tbl + 3u, 0u);
    S(0x38, idx + 1u);
    goto L_de2;

L_e0c:
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 0u);
        wr32(p + 0x10u, 0u);
        wr32(p + 0x14u, 0u);
        wr32(p + 0x8u, 0u);
    }
    h = F(0x468);
    w = F(0x46c);
    ret = c_04f0cc((w * h) << 2);
    S(0x458, ret);
    if (ret != 0u) {
        goto L_e64;
    }
    /* 0x8c090e4a: NOT_ENOUGH_MEM */
    wr32(0x8c0dfb50u, 1u);
    wr32(0x8cffdb6cu, 0x8c0a37ccu);
    wr32(0x8cffdb68u, 0x8c0a37b0u);
    c_06829c(0x8c0dfb54u, 0x8c0a37b0u);
    return 0u;

L_e64:
    S(0x45c, F(0x458));
    if ((s32)F(0x468) >= 0) {
        goto L_eb0;
    }
    S(0x24, 0u);
    S(0x20, F(0x468));
    r2 = 1u;
    goto L_ec2;

L_eb0:
    ret = c_067f80(F(0x468));
    r2 = 0xffffffffu;
    S(0x24, ret - 1u);
    S(0x20, 0xffffffffu);

L_ec2:
    S(0x1c, r2);
    r0 = F16(0xa);
    if (r0 == 1u) {
        goto L_efe;
    }
    if (r0 == 4u) {
        goto L_bpp4;
    }
    if (r0 == 8u) {
        goto L_bpp8;
    }
    if (r0 == 0x10u) {
        goto L_bpp16;
    }
    if (r0 == 0x18u) {
        goto L_bpp24;
    }
    if (r0 == 0x20u) {
        goto L_bpp32;
    }
    /* 0x8c0921c0: call 8c04f102 */
    c_04f102(F(0x458));
    return 0u;

L_efe:
    if (F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    /* 0x8c090f12: 1bpp, uncompressed */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 8u);
        wr32(p + 0x10u, 8u);
        wr32(p + 0x14u, 8u);
    }
    t = F(0x46c) + 0x1fu;
    t = t & 0xffffffe0u;
    if ((s32)t < 0) {
        t = t + 7u;
    }
    t = (u32)(((s32)t) >> 3);
    S(0x18, t);
    S(0x2c, 0u);
    S(0x28, F(0x24));
    goto L_1116;

L_1116:
    if (F(0x28) == F(0x20)) {
        goto L_exit;
    }
    goto L_f74;

L_f74:
    S(0x30, 0u);

L_f78:
    y = F(0x28);
    st = F(0x18);
    x = F(0x30);
    t = ((s32)x < 0) ? x + 7u : x;
    off = y * st + (u32)(((s32)t) >> 3);
    base = F(0x464);
    rr = ((u32)rd8(base + off) << 24) | ((u32)rd8(base + off + 1u) << 16)
       | ((u32)rd8(base + off + 2u) << 8) | (u32)rd8(base + off + 3u);
    S(0x4c, rr);
    S(0x50, 0x80000000u);
    S(0x38, 0u);

L_f2:
    if ((s32)F(0x38) < 32) {
        rr = F(0x4c);
        mm = F(0x50);
        bit = ((rr & mm) != 0u) ? 1u : 0u;
        S(0x14, bit);
        w = F(0x46c);
        rowv = F(0x2c);
        off = rowv * w * 4u + F(0x30) * 4u;
        out = F(0x458);
        tbl = 0x8cffdb70u + 0x54u + bit * 4u;
        wr8(out + off, rd8(tbl));
        wr8(out + off + 1u, rd8(tbl + 1u));
        wr8(out + off + 2u, rd8(tbl + 2u));
        wr8(out + off + 3u, 0u);
        S(0x50, F(0x50) >> 1);
        x = F(0x30) + 1u;
        S(0x30, x);
        if ((s32)x >= (s32)w) {
            goto L_10fa;
        }
        S(0x38, F(0x38) + 1u);
        goto L_f2;
    }

L_10fa:
    if ((s32)F(0x30) >= (s32)F(0x46c)) {
        goto L_1108;
    }
    goto L_f78;

L_1108:
    S(0x2c, F(0x2c) + 1u);
    S(0x28, F(0x28) + F(0x1c));
    goto L_1116;

L_bpp8:
    /* 0x8c0917ae */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 8u);
        wr32(p + 0x10u, 8u);
        wr32(p + 0x14u, 8u);
    }
    if (F(0xc) == 1u) {
        /* BI_RLE8 */
        if ((s32)F(0x1c) > 0) {
            c_04f102(F(0x458));
            return 0u;
        }
        w = F(0x46c);
        h = F(0x468);
        (void)c_04eed8(F(0x458), (w * h) << 2);
        goto L_unimpl; /* RLE8 row decoder (8c0917e6..) not translated */
    }
    if (F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    goto L_unimpl; /* uncompressed 8bpp (8c091a66..) not translated */

L_bpp16:
    /* 0x8c091b34 */
    if (F(0xc) != 3u && F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    goto L_unimpl; /* 16bpp BI_RGB / BI_BITFIELDS not translated */

L_bpp24:
    /* 0x8c091eec */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 8u);
        wr32(p + 0x10u, 8u);
        wr32(p + 0x14u, 8u);
    }
    if (F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    goto L_unimpl; /* 24bpp uncompressed (8c091f1a..) not translated */

L_bpp32:
    /* 0x8c092040 */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 8u);
        wr32(p + 0x10u, 8u);
        wr32(p + 0x14u, 8u);
    }
    if (F(0xc) == 3u) {
        goto L_unimpl; /* BI_BITFIELDS (8c09209c..) not translated */
    }
    if (F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    goto L_unimpl; /* 32bpp BI_RGB (8c092074..) not translated */

L_bpp4:
    /* 0x8c091128 */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p + 0xcu, 8u);
        wr32(p + 0x10u, 8u);
        wr32(p + 0x14u, 8u);
    }
    if (F(0xc) != 2u) {
        goto L_bpp4c;
    }
    /* BI_RLE4 */
    if ((s32)F(0x1c) > 0) {
        c_04f102(F(0x458));
        return 0u;
    }
    w = F(0x46c);
    h = F(0x468);
    (void)c_04eed8(F(0x458), (w * h) << 2);
    S(0x38, 0u);
    S(0x30, 0u);
    S(0x28, F(0x24));
    S(0x4, 1u);
    goto L_unimpl; /* RLE4 row decoder (8c0911a0..) not translated */

L_bpp4c:
    /* 0x8c0914f6 */
    if (F(0xc) != 0u) {
        c_04f102(F(0x458));
        return 0u;
    }
    /* 0x8c091508: uncompressed 4bpp; row stride rounded up to a multiple of 4 */
    w = F(0x46c);
    {
        s32 v = (s32)w;
        if (v % 2 != 0) {
            v = (v + 1) / 2;
        } else {
            v = v / 2;
        }
        if (v % 4 != 0) {
            v = v - v % 4 + 4;
        }
        S(0x18, (u32)v);
    }
    S(0x2c, 0u);
    S(0x28, F(0x24));
    goto L_1798;

L_1798:
    if (F(0x28) == F(0x20)) {
        goto L_exit;
    }
    goto L_15fe;

L_15fe:
    S(0x30, 0u);
    goto L_177c;

L_177c:
    if ((s32)F(0x30) >= (s32)F(0x46c)) {
        goto L_178a;
    }
    goto L_1606;

L_1606:
    y = F(0x28);
    st = F(0x18);
    x = F(0x30);
    off = y * st + (u32)((s32)x / 2);
    base = F(0x464);
    byte = (u32)rd8(base + off);
    S16(0x8, byte);
    hi = (byte & 0xf0u) >> 4;
    S(0x14, hi);
    rowv = F(0x2c);
    w = F(0x46c);
    x = F(0x30);
    out = F(0x458);
    off = rowv * w * 4u + x * 4u;
    tbl = 0x8cffdb70u + 0x54u + hi * 4u;
    wr8(out + off, rd8(tbl));
    wr8(out + off + 1u, rd8(tbl + 1u));
    wr8(out + off + 2u, rd8(tbl + 2u));
    wr8(out + off + 3u, 0u);
    x = F(0x30) + 1u;
    S(0x30, x);
    if ((s32)x >= (s32)w) {
        goto L_178a;
    }
    lo = byte & 0xfu;
    S(0x14, lo);
    off = rowv * w * 4u + x * 4u;
    tbl = 0x8cffdb70u + 0x54u + lo * 4u;
    wr8(out + off, rd8(tbl));
    wr8(out + off + 1u, rd8(tbl + 1u));
    wr8(out + off + 2u, rd8(tbl + 2u));
    wr8(out + off + 3u, 0u);
    S(0x30, F(0x30) + 1u);
    goto L_177c;

L_178a:
    S(0x2c, F(0x2c) + 1u);
    S(0x28, F(0x28) + F(0x1c));
    goto L_1798;

L_exit:
    /* 0x8c0921e0 */
    if (F(0x47c) != 0u) {
        p = F(0x47c);
        wr32(p, F(0x46c));
        p = F(0x47c) + 4u;
        ret = c_067f80(F(0x468));
        wr32(p, ret);
    }
    return F(0x458);

L_unimpl:
    /* Not translated: remaining decode paths (8bpp, 16/24/32bpp, RLE). */
    return 0u;
}
