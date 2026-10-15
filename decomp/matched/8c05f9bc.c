#include "tc_rt.h"

/* Calls a guest function with r4..r7 set and no float arguments. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &a);
}

/* 0x8c07eadc: r4, r5, fr4, fr5. */
static u32 call_eadc(u32 r4, u32 r5, f32 fr4, f32 fr5)
{
    TcArgs a = { { r4, r5, 0, 0 }, { fr4, fr5, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(0x8c07eadc, &a);
}

/* 0x8c05d768: r4, r5, r6, fr5, fr7. */
static u32 call_d768(u32 r4, u32 r5, u32 r6, f32 fr5, f32 fr7)
{
    TcArgs a = { { r4, r5, r6, 0 }, { 0.0f, fr5, 0.0f, fr7, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(0x8c05d768, &a);
}

/* 0x8c07d854: r4..r7 and stack words s[0..7] = @(0,r15)..@(28,r15), with r15 = f - 8 at the call. */
static u32 call_d854(u32 f, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = { { r4, r5, r6, r7 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    u32 i;

    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(f - 8u + 4u * i);
    }
    return tc_call(0x8c07d854, &a);
}

/* First block of the function (LAB_8c05fa32 .. LAB_8c05fc1e exits).
 * Returns 0 when the original returns 0 at once, 1 when it continues at LAB_8c05fb46. */
static int stage_b(u32 f, u32 p1, u32 p2)
{
    f32 fr4;
    f32 fr5;
    u32 b;
    u32 t;

    wr32(f + 0x24, rd32(p1 + 0x3c) + 4);
    wr32(f + 0x20, rd32(p2 + 0x3c) + 4);
    (void)call_r(0x8c05d566, f + 0x14, rd32(f + 0x24), p1 + 0x24, 0);
    (void)call_r(0x8c05d566, f + 0x08, rd32(f + 0x20), p2 + 0x24, 0);
    fr4 = rdf32(rd32(f + 0x24) + 0x0c);
    fr5 = rdf32(rd32(f + 0x20) + 0x0c);
    if (call_eadc(f + 0x14, f + 0x08, fr4, fr5) == 0) {
        return 0;
    }

    b = rd8(rd32(p1 + 0x3c));
    if (b == 1) {
        b = rd8(rd32(p2 + 0x3c));
        if (b != 0) {
            return 1;
        }
        t = call_r(0x8c05e794, f + 0x28, f + 0x60, f + 0x50, 0);
        return t != 0;
    }
    if (b != 0) {
        return 1;
    }

    b = rd8(rd32(p2 + 0x3c));
    if (b == 1) {
        t = call_d768(f + 0x28, f + 0x60, f + 0x50, fr5, 0.0f);
        return t != 0;
    }
    if (b != 0) {
        return 1;
    }

    wr32(f + 0x04, rd32(f + 0x24));
    wr32(f + 0x00, rd32(f + 0x20));
    (void)call_r(0x8c05d566, f + 0x14, rd32(f + 0x04) + 0x10, p1 + 0x24, 0);
    (void)call_r(0x8c05d566, f + 0x08, rd32(f + 0x00) + 0x10, p2 + 0x24, 0);
    wr32(f - 4u, f + 0x08);
    wr32(f - 8u, rd32(f + 0x00) + 0x40);
    t = call_d854(f, rd32(f + 0x04) + 0x1c, rd32(f + 0x04) + 0x40, f + 0x14, rd32(f + 0x00) + 0x1c);
    return t == 0;
}

u32 fn_8c05f9bc(s32 param_1, s32 param_2)
{
    u32 f = 0x8cffdf84u;
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 v;
    u32 target;
    u32 t;

    wr32(f + 0x74, p1);
    wr32(f + 0x70, p2);
    wr32(f + 0x48, rd32(rd32(p1 + 0x34) + 0x38));
    wr32(f + 0x44, rd32(rd32(p2 + 0x34) + 0x38));
    wr32(f + 0x60, rd32(p1 + 0x3c));
    wr32(f + 0x50, rd32(p2 + 0x3c));
    wr32(f + 0x64, rd32(p1 + 0x24));
    wr32(f + 0x68, rd32(p1 + 0x28));
    wr32(f + 0x6c, rd32(p1 + 0x2c));
    wr32(f + 0x54, rd32(p2 + 0x24));
    wr32(f + 0x58, rd32(p2 + 0x28));
    wr32(f + 0x5c, rd32(p2 + 0x2c));

    if ((rd32(f + 0x48) | rd32(f + 0x44)) != 0) {
        if (!stage_b(f, p1, p2)) {
            return 0;
        }
    }

    /* LAB_8c05fb46 */
    if (rd32(f + 0x48) == 0) {
        wr32(f + 0x48, rd32(f + 0x48) + 1);
    } else {
        wr32(f + 0x60, call_r(0x8c05b424, rd32(f + 0x60), 0, 0, 0));
    }

    /* LAB_8c05fb68 */
    if (rd32(f + 0x44) == 0) {
        wr32(f + 0x44, rd32(f + 0x44) + 1);
    } else {
        wr32(f + 0x50, call_r(0x8c05b424, rd32(f + 0x50), 0, 0, 0));
    }

    /* LAB_8c05fb8a */
    wr32(f + 0x4c, rd32(f + 0x50));

    /* LAB_8c05fc16: outer loop test */
    while ((s32)rd32(f + 0x48) > 0) {
        /* LAB_8c05fb94 */
        v = rd8(rd32(f + 0x60));
        wr32(f + 0x3c, v << 2);
        wr32(f + 0x50, rd32(f + 0x4c));
        wr32(f + 0x40, rd32(f + 0x44));

        /* LAB_8c05fbf6: inner loop test */
        while ((s32)rd32(f + 0x40) > 0) {
            /* LAB_8c05fbb2 */
            target = rd32(0x8c0a7c70u + ((rd8(rd32(f + 0x50)) | rd32(f + 0x3c)) << 2));
            wr32(f + 0x38, target);
            t = call_r(target, f + 0x60, f + 0x50, 0, 0);
            if (t != 0) {
                return 1;
            }
            /* LAB_8c05fbde */
            wr32(f + 0x50, call_r(0x8c05b424, rd32(f + 0x50), 0, 0, 0));
            wr32(f + 0x40, rd32(f + 0x40) - 1);
        }

        /* LAB_8c05fbfe */
        wr32(f + 0x60, call_r(0x8c05b424, rd32(f + 0x60), 0, 0, 0));
        wr32(f + 0x48, rd32(f + 0x48) - 1);
    }

    /* LAB_8c05fc1e */
    return 0;
}
