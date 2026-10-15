#include "tc_rt.h"

/* jsr 0x8c0b3784 with r4 = arg. */
static u32 call_f1(u32 arg)
{
    TcArgs a = { { arg, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(0x8c0b3784u, &a);
}

/* jsr 0x8c0669f6 with r4 = arg. */
static u32 call_f2(u32 arg)
{
    TcArgs a = { { arg, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(0x8c0669f6u, &a);
}

/* One slot of the original (LAB_8c080f48 .. LAB_8c080fb2 and its copies).
 * fp = r15 frame base, x = r4 from the first call, r13 = slot pointer, r8 = loop counter. */
static void slot(u32 fp, u32 x, u32 r13, s32 r8)
{
    const f32 fr15 = 0.0f;
    u32 old;
    u32 v;
    u32 r4;
    u32 t;

    old = rd32(r13 + 0x28u);
    wr32(fp + 0x8u, old);
    v = rd32(rd32(x + 0x30u));
    wr32(r13 + 0x28u, v);
    wr32(r13 + 0x24u, rd32(x + 0x4u));
    if (rd32(r13 + 0x28u) != 0u) {
        t = call_f2((u32)(r8 - 1));
        if (t != 0u) {
            wr32(0x8c0fd88cu, rd32(0x8c0fd88cu) + 1u);
            wr32(0x8c0fd890u, rd32(0x8c0fd890u) | rd32(fp));
            if (rd32(0x8c1129f0u) == 0u) {
                wr32(0x8c0fd888u, r13);
                wr32(fp + 0xcu, 1u);
            }
            return;
        }
    }
    r4 = rd32(r13 + 0x28u) | 0x80000000u;
    if ((old & 0x80000000u) == 0u) {
        wr32(r13 + 0x4u, 0u);
        wr32(r13 + 0x8u, 0u);
        wr32(r13 + 0x0u, 0u);
        wr32(r13 + 0x24u, 0u);
        wrf32(r13 + 0x14u, fr15);
        wrf32(r13 + 0x10u, fr15);
        wrf32(r13 + 0xcu, fr15);
        wrf32(r13 + 0x20u, fr15);
        wrf32(r13 + 0x1cu, fr15);
        wrf32(r13 + 0x18u, fr15);
    }
    wr32(r13 + 0x28u, r4);
}

void fn_8c080f10(void)
{
    u32 fp = 0x8cffdfd0u; /* r15 after the prologue (entry 0x8cffe000 - 0x30) */
    u32 r13 = 0x8c0fd858u;
    s32 r8 = 4;
    u32 x;
    u32 p;
    u32 m;
    f32 fr15_entry;

    /* prologue: save r13..r8, fr15, PR */
    fr15_entry = sh4_fr(15);
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    wrf32(0x8cffdfe4u, fr15_entry);
    wr32(0x8cffdfe0u, 0u); /* PR: return address slot */

    wr32(fp + 0x4u, 0x8c0ad740u);
    wr32(fp + 0xcu, 0u);
    wr32(0x8c0fd88cu, 0u);
    wr32(0x8c0fd890u, 0u);

    x = call_f1(rd32(rd32(fp + 0x4u)));
    for (;;) {
        if (x != 0u) {
            slot(fp, x, r13, r8);
        }
        m = rd32(fp);
        wr32(fp, m >> 1);
        r8 -= 1;
        r13 -= 0x30u;
        p = rd32(fp + 0x4u) - 4u;
        wr32(fp + 0x4u, p);
        if (r8 <= 0) {
            break;
        }
        x = call_f1(rd32(p));
    }

    if (rd32(fp + 0xcu) != 0u) {
        wr32(0x8c1129f0u, 1u);
    }

    /* epilogue: restore fr15 and r8..r13 from the frame */
    sh4_set_fr(15, rdf32(0x8cffdfe4u));
    sh4_set_r(8, rd32(0x8cffdfe8u));
    sh4_set_r(9, rd32(0x8cffdfecu));
    sh4_set_r(10, rd32(0x8cffdff0u));
    sh4_set_r(11, rd32(0x8cffdff4u));
    sh4_set_r(12, rd32(0x8cffdff8u));
    sh4_set_r(13, rd32(0x8cffdffcu));
}
