#include "tc_rt.h"

/* Frame base: r15 after the prologue (entry 0x8cffe000 - 12 - 0x484). */

static u32 le16(u32 a)
{
    return (u32)rd8(a) | ((u32)rd8(a + 1u) << 8);
}

static u32 le32(u32 a)
{
    return le16(a) | (le16(a + 2u) << 16);
}

static u32 lf(u32 o)
{
    return rd32(0x8cffdb70u + o);
}

static void sf(u32 o, u32 v)
{
    wr32(0x8cffdb70u + o, v);
}

static u32 lfw(u32 o)
{
    return (u32)rd16(0x8cffdb70u + o);
}

static void sfw(u32 o, u32 v)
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

u32 fn_8c090b1c(u32 param_1, u32 param_2)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 e = 0u;
    u32 tbl = 0u;
    TcArgs ta;

    /* prologue: pushes r9, r8, PR; frame base = 0x8cffdb70 */
    wr32(0x8cffdffcu, r9);
    wr32(0x8cffdff8u, r8);
    wr32(0x8cffdff4u, 0u);

    sf(0x480, param_1);
    sf(0x47c, param_2);
    sf(0x458, 0u);
    sf(0x50, 1u);
    sf(0x4c, 0u);
    sf(0x4, 1u);
    sf(0x478, lf(0x480) - 2u);

    r0 = (u32)rd16(lf(0x478) + 2u);
    if ((r0 & 0xffffu) != 0x4d42u) {
        return 0u; /* jmp 0x8c0921c8 */
    }

    /* 0x8c090b5e: BITMAPFILEHEADER 'BM' ok */
    r3 = lf(0x478);
    r8 = le32(r3 + 0xcu);
    sf(0x48, r8);
    r3 = r8;
    sf(0x464, lf(0x480) + r3);
    r1 = lf(0x478) + 0x10u;
    sf(0x454, r1);
    r0 = le32(r1);
    if (r0 != 0x28u) {
        goto lab_8c090d1a;
    }

    /* 0x8c090bd4: BITMAPINFOHEADER (biSize == 40) */
    sf(0x474, r1);
    r8 = le32(r1 + 4u);
    sf(0x46c, r8);

    r3 = lf(0x474);
    r8 = le32(r3 + 8u);
    sf(0x468, r8);

    r3 = lf(0x474);
    sfw(0xa, (u32)rd16(lf(0x474) + 14u));

    r3 = lf(0x474);
    r2 = le32(r3 + 0x10u);
    sf(0xc, r2);

    if ((lfw(0xa) & 0xffffu) > 8u) {
        r0 = r2;
        if (r0 == 3u) {
            goto lab_8c090c8e;
        }
        goto lab_8c090e0c;
    }

lab_8c090c8e:
    r3 = 0u;
    goto lab_8c090cf2;

lab_8c090cac:
    /* palette copy: table at frame+0x54, 4 bytes per entry */
    r3 = lf(0x38) << 2;
    r1 = lf(0x474);
    e = r3 + r1 + 0x28u;
    sf(0, e);
    tbl = 0x8cffdb70u + 0x54u + (lf(0x38) << 2);
    wr8(tbl, rd8(e));
    wr8(tbl + 1u, rd8(e + 1u));
    wr8(tbl + 2u, rd8(e + 2u));
    wr8(tbl + 3u, rd8(e + 3u));
    r3 = lf(0x38) + 1u;

lab_8c090cf2:
    sf(0x38, r3);
    r2 = 0x100u;
    r1 = ((lf(0x48) - 0x3au) >> 2) + 1u;
    if (r1 >= r2) {
        goto lab_8c090d10;
    }
    r1 = (lf(0x48) - 0x3au) >> 2;
    r2 = r1 + 1u;

lab_8c090d10:
    r3 = lf(0x38);
    if ((s32)r3 < (s32)r2) {
        goto lab_8c090cac;
    }
    goto lab_8c090e0c;

lab_8c090d1a:
    if (r0 != 0xcu) {
        return 0u; /* jmp 0x8c0921c8 */
    }
    goto lab_unimpl;

lab_8c090e0c:
    if (lf(0x47c) != 0u) {
        wr32(lf(0x47c) + 0xcu, 0u);
        wr32(lf(0x47c) + 0x10u, 0u);
        wr32(lf(0x47c) + 0x14u, 0u);
        wr32(lf(0x47c) + 0x8u, 0u);
    }
    r3 = lf(0x468);
    r2 = lf(0x46c) * r3;
    ta = mk((r2 << 2), 0u, 0u, 0u);
    r0 = tc_call(0x8c04f0ccu, &ta);
    sf(0x458, r0);
    if (r0 != 0u) {
        goto lab_8c090e64;
    }
    wr32(0x8c0dfb50u, 1u);
    wr32(0x8cffdb6cu, 0x8c0a37ccu);
    wr32(0x8cffdb68u, 0x8c0a37b0u);
    ta = mk(0x8c0dfb54u, 0u, 0u, 0u);
    ta.s[0] = 0x8c0a37b0u;
    (void)tc_call(0x8c06829cu, &ta);
    return 0u;

lab_8c090e64:
    sf(0x45c, lf(0x458));
    if ((s32)lf(0x468) >= 0) {
        goto lab_8c090eb0;
    }
    sf(0x24, 0u);
    sf(0x20, lf(0x468));
    r2 = 1u;
    goto lab_8c090ec2;

lab_8c090eb0:
    ta = mk(lf(0x468), 0u, 0u, 0u);
    r0 = tc_call(0x8c067f80u, &ta);
    r2 = 0xffffffffu;
    sf(0x24, r0 - 1u);
    sf(0x20, 0xffffffffu);

lab_8c090ec2:
    sf(0x1c, r2);
    r0 = lfw(0xa) & 0xffffu;
    if (r0 == 1u) {
        goto lab_8c090efe;
    }
    if (r0 == 4u) {
        goto lab_unimpl;
    }
    if (r0 == 8u) {
        goto lab_unimpl;
    }
    if (r0 == 0x10u) {
        goto lab_unimpl;
    }
    if (r0 == 0x18u) {
        goto lab_unimpl;
    }
    if (r0 == 0x20u) {
        goto lab_unimpl;
    }
    /* 0x8c0921c0: fall into the call to 8c04f102 */
    ta = mk(lf(0x458), 0u, 0u, 0u);
    (void)tc_call(0x8c04f102u, &ta);
    return 0u;

lab_8c090efe:
    if (lf(0xc) != 0u) {
        ta = mk(lf(0x458), 0u, 0u, 0u);
        (void)tc_call(0x8c04f102u, &ta);
        return 0u;
    }
    goto lab_unimpl;

lab_unimpl:
    /* Not translated: remaining decode paths. */
    return 0u;
}
