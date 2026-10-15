#include "tc_rt.h"

/* jsr 0x8c01ad90 with r4 = arg; returns r0. */
static u32 call_ad90(u32 arg)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    a.r[0] = arg;
    return tc_call(0x8c01ad90, &a);
}

/* jsr 0x8c066598 with r4 = arg; returns r0. */
static u32 call_66598(u32 arg)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    a.r[0] = arg;
    return tc_call(0x8c066598, &a);
}

/* One call pair on the table entry at b: ad90(b+0x210) stored to b+0x218, then 66598(b+0x220). */
static void pair(u32 b)
{
    u32 v = call_ad90(rd32(b + 0x210));
    wr32(b + 0x218, v);
    (void)call_66598(rd32(b + 0x220));
}

/* Check after a pair in the mode-1 path (asm 8c03d924..8c03d936). */
static void check_a(u32 b)
{
    if (rd32(b + 0x218) != 2) return;
    if (rd32(0x8c0a72e8) != 0) return;
    if ((rd32(rd32(b + 0x220) + 8) & 0x803e) != 0) wr32(0x8c0a72e8, 1);
}

/* Mode 1 (asm 8c03d8fc..8c03d9de): one loop pass of four checked pairs, then return. */
static void mode_a(void)
{
    u32 b = 0x8c0d5904;
    wr32(0x8c0a72e8, 0);
    wr32(0x8c0a72e0, 0);
    wr32(0x8c0a72e4, 0);
    pair(b);
    check_a(b);
    b += 0x26c;
    pair(b);
    check_a(b);
    b += 0x26c;
    pair(b);
    check_a(b);
    b += 0x26c;
    pair(b);
    check_a(b);
}

/* Mode 2 loop (asm 8c03da1a..8c03da56): two iterations of two plain pairs. */
static void mode_b(void)
{
    u32 b = 0x8c0d5904;
    wr32(0x8c0a72e4, 0);
    wr32(0x8c0a72e0, 0);
    pair(b);
    b += 0x26c;
    pair(b);
    b += 0x26c;
    pair(b);
    b += 0x26c;
    pair(b);
}

/* Post-pair block when *0x8c0a5ac4 != 0 (asm 8c03db12..8c03db48). */
static void post_nonzero(u32 b)
{
    if ((rd32(b) & 1) == 0) return;
    if (rd32(b + 0x218) == 2) return;
    wr32(0x8c0a72e0, 1);
    if (rd32(b + 0x218) == 1) wr32(0x8c0a72e4, 1);
    if ((rd32(0x8c0a4110) & 8) == 0) return;
    if ((rd32(0x8c0a4110) & 0x10) != 0) return;
    if (rd32(0x8c0a72fc) != 0) return;
    wr32(0x8c0a4110, rd32(0x8c0a4110) | 0x10);
}

/* Post-pair block when *0x8c0a5ac4 == 0 (asm 8c03db4c..8c03db6c). */
static void post_zero(u32 b)
{
    u32 p;
    if (rd32(0x8c0a72fc) != 2) return;
    if (rd32(b + 0x218) != 2) return;
    if (rd32(0x8c0a72e8) != 0) return;
    p = rd32(b + 0x220);
    if ((rd32(p + 8) & 2) != 0) wr32(0x8c0a72e8, 1);
}

static void post_c(u32 b)
{
    if (rd32(0x8c0a5ac4) == 0) {
        post_zero(b);
    } else {
        post_nonzero(b);
    }
}

/* Scan four entries at 0x8c0d5904 (stride 0x26c) for a word at +0x218 equal to 2 (asm 8c03daa8, 8c03dda6). */
static void search_table(void)
{
    u32 b = 0x8c0d5904;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (rd32(b + 0x218) == 2) {
            wr32(0x8c0a72d4, b);
            return;
        }
        b += 0x26c;
    }
}

/* Tail after mode 2 (asm 8c03da58..8c03da9c). */
static void tail_b(void)
{
    u32 q = rd32(0x8c0a72d4);
    if (q == 0) {
        search_table();
        return;
    }
    if (rd32(q + 0x218) == 2) return;
    wr32(0x8c0a72e0, 1);
    if (rd32(q + 0x218) == 1) wr32(0x8c0a72e4, 1);
    if ((rd32(0x8c0a4110) & 8) == 0) return;
    if ((rd32(0x8c0a4110) & 0x10) != 0) return;
    if (rd32(0x8c0a72fc) != 0) return;
    wr32(0x8c0a4110, rd32(0x8c0a4110) | 0x10);
}

/* Mode 0 / other (asm 8c03dae8..8c03dd3a): four checked pairs, then tail (asm 8c03dd4c..8c03ddc2). */
static void mode_c(void)
{
    u32 b = 0x8c0d5904;
    wr32(0x8c0a72e8, 0);
    wr32(0x8c0a72e4, 0);
    wr32(0x8c0a72e0, 0);
    pair(b);
    post_c(b);
    b += 0x26c;
    pair(b);
    post_c(b);
    b += 0x26c;
    pair(b);
    post_c(b);
    b += 0x26c;
    pair(b);
    post_c(b);
}

static void tail_c(void)
{
    u32 q;
    if (rd32(0x8c0a5ac4) != 0) return;
    if (rd32(0x8c0a72fc) == 2) return;
    q = rd32(0x8c0a72d4);
    if (q == 0) {
        search_table();
        return;
    }
    if (rd32(q + 0x218) == 2) return;
    if (rd32(0x8c0a5b6c) != 0) return;
    wr32(0x8c0a72e0, 1);
    if (rd32(q + 0x218) == 1) wr32(0x8c0a72e4, 1);
    if ((rd32(0x8c0a4110) & 8) == 0) return;
    if ((rd32(0x8c0a4110) & 0x10) != 0) return;
    if (rd32(0x8c0a72fc) != 0) return;
    wr32(0x8c0a4110, rd32(0x8c0a4110) | 0x10);
}

void fn_8c03d8c8(void)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 fp = rd32(0x8c0fd7c0);
    u32 m;
    if (fp != 0) {
        (void)tc_call(fp, &a);
    }
    m = rd32(0x8c0df500);
    if (m == 1) {
        mode_a();
    } else if (m == 2) {
        mode_b();
        tail_b();
    } else {
        mode_c();
        tail_c();
    }
}
