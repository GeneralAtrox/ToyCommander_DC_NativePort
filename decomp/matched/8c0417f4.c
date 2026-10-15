#include "tc_rt.h"

/* The caller's r15 is not visible to C, so the frame base is fixed here. */
static u32 stack_top(void)
{
    return 0x8cffe000u;
}

/* sp is the original's r15 at the call: s[0..7] are the words at @(0,r15)..@(28,r15). */
static u32 call4(u32 sp, u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs args;
    u32 i;

    args.r[0] = a4;
    args.r[1] = a5;
    args.r[2] = a6;
    args.r[3] = a7;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    return tc_call(target, &args);
}

u32 fn_8c0417f4(u32 param_1, u32 param_2)
{
    u32 sp;
    u32 r0;
    u32 r8_entry;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 p;
    u32 q;
    u32 m;
    u32 t;
    u32 x;
    u32 k;
    u32 idx;

    /* 8c0417f4..8c041806: the original pushes r8-r13 and PR, then lowers r15
     * by 260. The pushed values are caller registers, so they are not written. */
    sp = stack_top() - 28u - 260u;
    /* r8 is saved by the prologue and restored by the epilogue: keep its entry value. */
    r8_entry = sh4_r(8);
    r13 = param_1;
    wr32(sp, param_2);
    wr32(0x8c0d64ccu, 0x8c0d6494u);
    r0 = call4(sp, 0x8c0411c4u, r13, 0x8c0d64c8u, 0, 0);
    if (r0 == 0u) {
        /* 8c041bb2: Error: Can't open HQR file */
        sp -= 4u;
        wr32(sp, r13);
        sp -= 4u;
        wr32(sp, 0x8c09ff18u);
        call4(sp, 0x8c0163e6u, 0x8c09fbd0u, 948u, 0, 0);
        return 0u;
    }

    /* 8c04181e */
    p = rd32(0x8c0c78a0u);
    sp -= 4u;
    wr32(sp, p + 212u);
    r0 = call4(sp, 0x8c0414e2u, 0, 0, 0, 0);
    sp += 4u;
    wr32(p + 212u, r0);
    call4(sp, 0x8c0265a0u, r13, 0, 0, 0);

    /* 8c041838 */
    p = rd32(0x8c0c78a0u);
    t = rd32(p + 412u) * 60u;
    r13 = t;
    sp -= 4u;
    wr32(sp, p + 460u);
    r0 = call4(sp, 0x8c0411a2u, t, 0, 0, 0);
    sp += 4u;
    wr32(p + 460u, r0);

    /* 8c04185a */
    p = rd32(0x8c0c78a0u);
    if (rd32(p + 460u) == 0u) {
        /* 8c041864: Error: can't allocate Resource B */
        k = rd32(0x8c0d6474u);
        x = rd32(0x8c0d644cu) - k + t;
        sp -= 4u;
        wr32(sp, x);
        x = rd32(0x8c0d6450u) - k;
        sp -= 4u;
        wr32(sp, x);
        sp -= 4u;
        wr32(sp, 0x8c09fd50u);
        call4(sp, 0x8c0163e6u, 0x8c09fbd0u, 781u, 0, 0);
        sp += 12u;
    }

    /* 8c041888 */
    p = rd32(0x8c0c78a0u);
    call4(sp, 0x8c04eed8u, rd32(p + 460u), t, 0, 0);

    /* 8c041896 */
    q = rd32(0x8c0d644cu);
    call4(sp, 0x8c04145cu, 0x8c0d64c8u, 1u, q, 0);

    /* 8c0418a2: texture loop, count = [P+412], entries from [P+460] */
    p = rd32(0x8c0c78a0u);
    r13 = q + 4u;
    r10 = sp + 4u;
    r11 = rd32(p + 460u);
    m = rd32(p + 412u);
    /* 8c0418b8: the original loads 0x8c0580b8 into r8 here; it stays there until the epilogue */
    sh4_set_r(8, 0x8c0580b8u);
    if (m != 0u) {
        do {
            /* 8c0418c0 */
            k = rd32(0x8c0d644cu);
            r0 = call4(sp, 0x8c056368u, r11, rd32(r13) + k, 0, 0);
            if (r0 == 0u) {
                /* 8c0418d4: Error while loading texture (%s) */
                sp -= 4u;
                wr32(sp, 0x8c0dfb54u);
                sp -= 4u;
                wr32(sp, 0x8c09fdc4u);
                call4(sp, 0x8c06829cu, r10, 0, 0, 0);
                sp += 8u;
                call4(sp, 0x8c0580b8u, rd32(0x8c0dfc74u), r10, 0, 0);
            }
            m -= 1u;
            r13 += 4u;
            r11 += 60u;
        } while (m != 0u);
    }

    /* 8c0418fa */
    if (rd32(sp) != 0u) {
        /* 8c041900 */
        p = rd32(0x8c0c78a0u);
        x = rd32(p + 416u);
        wr32(0x8c0d646cu, x);
        r13 = x * 60u;
        r0 = call4(sp, 0x8c0411a2u, r13, 0, 0, 0);
        wr32(0x8c0d6468u, r0);
        if (r0 == 0u) {
            /* 8c04197c: Error: can't allocate Resource B */
            k = rd32(0x8c0d6474u);
            x = rd32(0x8c0d644cu) - k + r13;
            sp -= 4u;
            wr32(sp, x);
            x = rd32(0x8c0d6450u) - k;
            sp -= 4u;
            wr32(sp, x);
            sp -= 4u;
            wr32(sp, 0x8c09fde8u);
            call4(sp, 0x8c0163e6u, 0x8c09fbd0u, 815u, 0, 0);
            sp += 12u;
        }
    }

    /* 8c0419a0 */
    p = rd32(0x8c0c78a0u);
    x = rd32(p + 424u);
    r13 = x * 24u + 4u;
    r12 = call4(sp, 0x8c0411a2u, r13, 0, 0, 0);
    if (r12 == 0u) {
        /* 8c0419be: Error: can't allocate Resource B */
        k = rd32(0x8c0d6474u);
        x = rd32(0x8c0d644cu) - k + r13;
        sp -= 4u;
        wr32(sp, x);
        x = rd32(0x8c0d6450u) - k;
        sp -= 4u;
        wr32(sp, x);
        sp -= 4u;
        wr32(sp, 0x8c09fe60u);
        call4(sp, 0x8c0163e6u, 0x8c09fbd0u, 826u, 0, 0);
        sp += 12u;
    }

    /* 8c0419e4 */
    x = call4(sp, 0x8c04145cu, 0x8c0d64c8u, 2u, r12, 0);
    k = call4(sp, 0x8c049f1cu, r12, x, 0, 0);
    r13 = x;
    if (k == 0u) {
        /* 8c0419fa */
        sp -= 4u;
        wr32(sp, r13);
        if (rd32(sp + 4u) == 0u) {
            sp -= 4u;
            wr32(sp, 0x8c09ff10u);
        } else {
            sp -= 4u;
            wr32(sp, 0x8c09ff08u);
        }
        sp -= 4u;
        wr32(sp, 0x8c09fed0u);
        call4(sp, 0x8c0163e6u, 0x8c09fbd0u, 832u, 0, 0);
        sp += 12u;
    }

    /* 8c041a52 */
    r12 += 4u;
    wr32(rd32(0x8c0c78a0u) + 464u, r12);

    p = rd32(0x8c0c78a0u) + 484u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 7u, 0x8c041146u, 0, 0);
    sp += 4u;
    wr32(p, x);

    p = rd32(0x8c0c78a0u) + 468u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 3u, 0, 0, 0);
    sp += 4u;
    wr32(p, x);

    p = rd32(0x8c0c78a0u) + 472u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 4u, 0x8c041048u, 0, 0);
    sp += 4u;
    wr32(p, x);

    p = rd32(0x8c0c78a0u) + 476u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 5u, 0x8c041064u, 0, 0);
    sp += 4u;
    wr32(p, x);

    p = rd32(0x8c0c78a0u) + 480u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 6u, 0x8c04112cu, 0, 0);
    sp += 4u;
    wr32(p, x);

    p = rd32(0x8c0c78a0u) + 488u;
    sp -= 4u;
    wr32(sp, p);
    x = call4(sp, 0x8c0414e2u, 8u, 0x8c041094u, 0, 0);
    sp += 4u;
    wr32(p, x);
    wr32(0x8c0d63bcu, 0u);

    if (rd32(sp) != 0u) {
        /* 8c041ade */
        call4(sp, 0x8c0415c8u, 0, 0, 0, 0);
        if (rd32(0x8c0df500u) != 0u) {
            call4(sp, 0x8c041602u, 0, 0, 0, 0);
        }
    } else if (rd32(0x8c0a5e58u) == 10u) {
        /* 8c041afa */
        wr32(0x8c0a72fcu, 0u);
        if (rd32(0x8c0a7790u) != 0u) {
            idx = 9u;
        } else {
            idx = 10u;
        }
        if (rd32(rd32(0x8c0d64ccu) + idx * 4u) != 0u) {
            r0 = call4(sp, 0x8c0414e2u, idx, 0, 0, 0);
            wr32(0x8c0d63bcu, r0);
            wr32(0x8c0a72fcu, 2u);
        }
    }

    /* 8c041b78 */
    x = rd32(0x8c0a7588u);
    k = rd32(0x8c0d64c8u);
    if (x != 0u) {
        call4(sp, 0x8c04e50eu, k, 0, 0, 0);
        wr32(0x8c0a7588u, 0u);
    } else if (k != 0u) {
        if (rd32(0x8c0a758cu) != 0u) {
            call4(sp, 0x8c04d9deu, k, 0, 0, 0);
        } else {
            call4(sp, 0x8c04f854u, k, 0, 0, 0);
        }
    }
    /* 8c041bc4: the epilogue restores r8 from the stack */
    sh4_set_r(8, r8_entry);
    return 1u;
}
