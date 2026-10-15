#include "tc_rt.h"

/* Block copy used twice by the original (8c07569e..8c07571e):
 * copies 16 bytes from a to base, merging the low 6 bits of the 4th word
 * from the word pointed to by mem[a+12] when bit 3 of the first word is set. */
static void copy_block(u32 base, u32 a)
{
    u32 r5;
    u32 r2;
    u32 r7;
    u32 x;

    r5 = rd32(a);
    wr32(base, r5);
    r2 = rd32(a + 4u);
    wr32(base + 4u, r2);
    r7 = rd32(a + 8u);
    if ((r5 & 8u) != 0u) {
        x = rd32(a + 12u);
        r7 = (r7 & 0xffffffc0u) | rd32(x);
        wr32(base + 8u, r7);
        r7 = rd32(x + 4u);
        wr32(base + 12u, r7);
    } else {
        wr32(base + 8u, r7);
    }
}

static TcArgs args3(u32 a0, u32 a1, u32 a2)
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
    return t;
}

void fn_8c07564c(void)
{
    TcArgs ca;
    u32 e;
    u32 r14;
    u32 a;
    u32 f;
    u32 g;
    u32 p;
    u32 hv;
    u32 kv;
    u32 mv;
    u32 q;
    u32 n;
    u32 b2;
    u32 sp;
    u8 bt;

    e = sh4_r(14);
    a = 0x8c0ad690u;
    sp = 0x8cffe000u - 24u;

    /* call 8c04f090(E, E-0x20, 1) */
    ca = args3(e, e - 0x20u, 1u);
    (void)tc_call(0x8c04f090u, &ca);

    /* call 8c04f090(E-0x20, E-0x40, 1) */
    ca = args3(e - 0x20u, e - 0x40u, 1u);
    (void)tc_call(0x8c04f090u, &ca);

    f = e - 0x40u;
    r14 = f;
    sh4_set_r(14, r14);

    bt = rd8(a);
    wr8(a, (u8)(bt | 0x40u));
    bt = rd8(a + 7u);
    wr8(a + 7u, (u8)((bt & 0x1fu) | 0x20u));

    copy_block(f, a);

    g = rd32(0x8c0fce14u);
    p = f + 0x60u;
    r14 = p;
    sh4_set_r(14, r14);

    if (g != 0u) {
        hv = rd32(0x8c1128acu);
        n = p - hv;
        if ((s32)n < 0) {
            n = n + 0x1fu;
        }
        n = (u32)((s32)n >> 5);
        kv = rd32(0x8c1128a8u);
        mv = 0x8c0fce10u;
        n = n - 3u;
        wr32(kv, r14);
        r14 = rd32(mv);
        sh4_set_r(14, r14);
        wr32(0x8c1128a8u, mv);
        hv = rd32(0x8c1128acu);
        q = r14;
        ca = args3(q, hv, n);
        (void)tc_call(0x8c04f090u, &ca);

        n = n << 5;
        r14 = r14 + n;
        sh4_set_r(14, r14);
        wr32(sp, n);

        b2 = r14;
        bt = rd8(a + 3u);
        wr8(a + 3u, (u8)(bt & 0xfdu));
        copy_block(b2, a);

        hv = rd32(0x8c1128acu);
        kv = rd32(sp);
        r14 = b2 + 0x20u;
        sh4_set_r(14, r14);
        ca = args3(r14, kv + hv + 0x20u, 2u);
        (void)tc_call(0x8c04f090u, &ca);

        r14 = r14 + 0x40u;
        sh4_set_r(14, r14);
    }
}
