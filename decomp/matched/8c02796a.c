#include "tc_rt.h"

/* Calls a callee that compares r4 and r5 (r5 is 0 where the original sets it to 0). */
static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    return tc_call(target, &a);
}

void fn_8c02796a(void)
{
    TcArgs a = {0};
    u32 r0;
    u32 r2;
    u32 r4;
    u32 r12;
    s32 fpul;
    f32 fr2;
    f32 fr3;

    /* 8c02796a..8c02796c: push r13, r12 and PR. The saves and restores are
       not modeled: r12, r13 and PR are saved and restored, so the original's
       exit values are the entry values. */

    /* 8c02797a: jsr 8c067e88, delay slot writes r4 to 0x8c0a77f0 first */
    wr32(0x8c0a77f0, 0x8c0a5e0c);
    a.r[0] = 0x8c0a5e0c;
    a.rlo[0] = 0x8c0dfd77;
    a.rlo[1] = 0x8c09f8ac;
    a.rlo[2] = 0x8c067e88;
    a.rlo[3] = 0x8c0a77f0;
    (void)tc_call(0x8c067e88, &a);

    /* 8c02797e: jsr 8c04e8ce (r4 = "Interpreteur" string, r5 = 0) */
    (void)call_r4_r5(0x8c04e8ce, 0x8c09f8e0, 0);

    /* 8c02798e: delay slot writes 0x8c027104 to 0x8c0fc0c8, then jsr 8c04c85c */
    wr32(0x8c0fc0c8, 0x8c027104);
    (void)call_r4_r5(0x8c04c85c, 0, 0);

    /* 8c027998: r4 = rd32(0x8c0dfc74) in the delay slot, then jsr 8c053b8c */
    r0 = call_r4_r5(0x8c053b8c, rd32(0x8c0dfc74), 0);
    if (r0 == 0) {
        /* 8c02799e: jsr 8c04ea24 with r4 = 0 */
        (void)call_r4_r5(0x8c04ea24, 0, 0);
    }

    /* 8c0279a6: delay slot writes 0 to 0x8c0a77f8, then bsr 8c027610 */
    wr32(0x8c0a77f8, 0);
    sh4_set_r(14, sh4_r(14));
    (void)call_r4_r5(0x8c027610, 0, 0);

    /* 8c0279ae: r0 = rd32(0x8c0a76f0), then jsr @r0 with r4 = 0xff000000 */
    (void)call_r4_r5(rd32(0x8c0a76f0), 0xff000000, 0);

    /* 8c0279b6: jsr 8c027ef4 */
    (void)call_r4_r5(0x8c027ef4, 0, 0);

    /* 8c0279bc: jsr 8c03ddf8 */
    (void)call_r4_r5(0x8c03ddf8, 0, 0);

    /* 8c0279c2: jsr 8c033970 */
    (void)call_r4_r5(0x8c033970, 0, 0);

    /* 8c0279c8: jsr 8c0101f6 */
    r0 = call_r4_r5(0x8c0101f6, 0, 0);

    /* 8c0279d2: delay slot writes r0 to 0x8c0a4128 whether or not the branch is taken */
    wr32(0x8c0a4128, r0);
    if (r0 == 0) {
        /* 8c0279d4: jsr 8c04ea24 with r4 = 0 */
        (void)call_r4_r5(0x8c04ea24, 0, 0);
    }

    /* 8c0279da: jsr 8c04a0f2 */
    (void)call_r4_r5(0x8c04a0f2, 0, 0);

    /* 8c0279e0: jsr 8c049d0a */
    (void)call_r4_r5(0x8c049d0a, 0, 0);

    /* 8c0279e8..8c0279ee: r2 = rd32(0x8c0a6028), r12 = rd32(0x8c0a6030) in the delay slot */
    r2 = rd32(0x8c0a6028);
    r12 = rd32(0x8c0a6030);
    if (r2 == 0) {
        /* 8c027a6c..8c027a76: r4 = ftrc((float)(s32)r12 * 1.0f) */
        fpul = (s32)r12;      /* lds r12,FPUL */
        fr2 = 1.0f;           /* fldi1 fr2 */
        fr3 = (f32)fpul;      /* float FPUL,fr3 */
        fr3 = fr3 * fr2;      /* fmul fr2,fr3 */
        fpul = sh4_ftrc(fr3); /* ftrc fr3,FPUL */
        r4 = (u32)fpul;       /* sts FPUL,r4 */
    } else {
        /* 8c0279f0: bra 8c027a78 with r4 = r12 in the delay slot */
        r4 = r12;
    }

    /* 8c027a78: jsr 8c04a8b4 */
    (void)call_r4_r5(0x8c04a8b4, r4, 0);

    /* 8c027a7e: jsr 8c037f50 */
    (void)call_r4_r5(0x8c037f50, 0, 0);

    /* 8c027a84: jsr 8c015f0a */
    (void)call_r4_r5(0x8c015f0a, 0, 0);

    /* 8c027a8a: jsr 8c018bf0 */
    (void)call_r4_r5(0x8c018bf0, 0, 0);

    /* 8c027a92: jsr 8c04c00c with r4 = 0x8c0275da, r5 = 0 */
    (void)call_r4_r5(0x8c04c00c, 0x8c0275da, 0);

    /* 8c027a9a: jsr 8c04eed8 with r4 = 0x8c0a88bc, r5 = 0x60 */
    (void)call_r4_r5(0x8c04eed8, 0x8c0a88bc, 0x60);

    /* 8c027aa0: jsr 8c066c10 */
    (void)call_r4_r5(0x8c066c10, 0, 0);

    /* 8c027aaa..8c027aae: r4 = 0x64, delay slot writes it to 0x8c0a891c, then jsr 8c027c38 */
    wr32(0x8c0a891c, 0x64);
    sh4_set_r(14, sh4_r(14));
    r0 = call_r4_r5(0x8c027c38, 0x64, 0);
    if (r0 == 0) {
        /* 8c027ab4: jsr 8c04ea24 with r4 = 0 */
        (void)call_r4_r5(0x8c04ea24, 0, 0);
    }

    /* 8c027ab8: jsr 8c04f42e */
    (void)call_r4_r5(0x8c04f42e, 0, 0);

    /* 8c027ac2..8c027ac4: r2 = rd32(0x8c0a76a0), jsr @r2 with r4 = 0x8c0271f0 */
    (void)call_r4_r5(rd32(0x8c0a76a0), 0x8c0271f0, 0);

    /* 8c027ac8: jsr 8c04ea24 with r4 = 0 */
    (void)call_r4_r5(0x8c04ea24, 0, 0);
}
