#include "tc_rt.h"

/* Stack argument words s[0..7] = @(0..28,r15) at a call made with r15 = sp. */
static void fill_stack(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

/* jsr to a callee that takes its inputs in r4..r7. r0 is the live r0 at the call. Returns the callee's r0. */
static u32 call4(u32 target, u32 sp, u32 r0, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    fill_stack(&a, sp);
    a.rlo[0] = r0;
    return tc_call(target, &a);
}

void fn_8c04cc28(u32 param_1, u32 param_2, u32 param_3, u32 param_s0, u32 param_r4)
{
    u32 sp = 0x8cffe000u - 292u;   /* r15 after the prologue (sub 292) */
    u32 r0, r2, r3, r13;
    u32 r4 = param_r4;
    u32 r5 = param_1;
    u32 r6 = param_2;
    u32 r7 = param_3;
    u32 r8 = param_s0;
    u32 r10 = param_1;
    u32 r12 = param_2;
    s32 n;
    TcArgs a = {0};

    wr32(sp, r7);                  /* mov.l r7,@r15 */

    /* jsr 8c067e88 with r0 = r15+8, r1 = r4 */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    fill_stack(&a, sp);
    a.rlo[0] = sp + 8;
    a.rlo[1] = r4;
    a.rlo[3] = 0x8c067e88;
    r0 = tc_call(0x8c067e88, &a);

    /* r13 = fn_8c068304(r15+8, 0x3a) */
    r4 = sp + 8;
    r5 = 0x3a;
    r0 = call4(0x8c068304, sp, r0, r4, r5, r6, r7);
    r13 = r0;

    if (r13 == 0) {
        if (r10 != 0) {
            wr8(r10, 0);
        }
        r13 = r4;
    } else {
        if (r10 != 0 && r13 != sp + 8) {
            wr8(r10, rd8(r4));
            wr8(r10 + 1, 0x3a);
            wr8(r10 + 2, 0);
            r10 += 2;
        }
        r13 += 1;
    }

    /* r4 = fn_8c068304(r13, 0x5c); if that is 0, r4 = fn_8c068304(r13, 0x2f) */
    r5 = 0x5c;
    r0 = call4(0x8c068304, sp, r0, r13, r5, r6, r7);
    r4 = r0;
    if (r4 == 0) {
        r5 = 0x2f;
        r0 = call4(0x8c068304, sp, r0, r13, r5, r6, r7);
        r4 = r0;
    }

    r7 = r12;
    r6 = 0;
    if (r4 != 0) {
        r13 = r4;                  /* mov r4,r13 runs for any r4 != 0 (8c04ccac), before the *r4 test */
    }
    if (r4 != 0 && rd8(r4) != 0) {
        for (;;) {
            r4 += 1;
            if (r12 == 0) {
                r13 = r4;
            } else {
                while (r13 != r4 && r6 < 255) {
                    wr8(r7, rd8(r13));
                    r13 += 1;
                    r7 += 1;
                    r6 += 1;
                }
            }
            r5 = rd8(r4);
            while (r5 != 0 && r5 != 0x5c && r5 != 0x2f) {
                r4 += 1;
                r5 = rd8(r4);
            }
            if (r4 == 0 || rd8(r4) == 0) {
                break;
            }
        }
    }

    /* 8c04cd0e */
    if (r12 != 0) {
        wr8(r7, 0);
    }

    r2 = rd32(sp);
    if (r2 != 0) {
        r4 = r13;
        r0 = call4(0x8c068320, sp, r0, r4, r5, r6, r7);
        if (r0 >= 254) {
            r3 = 254;
        } else {
            r4 = r13;
            r0 = call4(0x8c068320, sp, r0, r4, r5, r6, r7);
            r3 = r0;
        }
        wr32(sp + 4, r3);
        r6 = r3 + 1;
        r5 = r13;
        r4 = rd32(sp);
        r0 = call4(0x8c068370, sp, r0, r4, r5, r6, r7);
        r13 = rd32(sp);
    }

    /* 8c04cd40 */
    r10 = 0;
    do {
        r4 = r13;
        r5 = 0x2e;
        r0 = call4(0x8c068304, sp, r0, r4, r5, r6, r7);
        r13 = r0;
        if (r13 != 0) {
            if (rd32(sp) != 0) {
                wr8(r13, 0);
            }
            if (rd8(r13 + 1) == 0x2e) {
                if (r12 != 0) {
                    r4 = r12;
                    r0 = call4(0x8c068320, sp, r0, r4, r5, r6, r7);
                    n = (s32)r0 - 1;
                    r4 = (u32)n;
                    if (n > 0) {
                        r3 = rd8(r12 + r4);
                        if (r3 != 0x5c && r3 != 0x2f) {
                            wr8(r12 + r4 + 1, 0x5c);
                            wr8(r12 + r4 + 2, 0);
                        }
                    }
                    r5 = 0x8c0a021c;
                    r0 = call4(0x8c0682e4, sp, r0, r12, r5, r6, r7);
                }
                r13 += 2;
            } else {
                if (r8 == 0) {
                    return;
                }
                r10 = r13;
                r13 += 1;
            }
        }
    } while (r13 != 0);

    if (r10 != 0) {
        wr8(r8, 0x2e);
        r8 += 1;
        r10 += 1;
        r4 = r10;
        r0 = call4(0x8c068320, sp, r0, r4, r5, r6, r7);
        if (r0 >= 253) {
            r2 = 253;
        } else {
            r4 = r10;
            r0 = call4(0x8c068320, sp, r0, r4, r5, r6, r7);
            r2 = r0;
        }
        r6 = r2;
        r5 = r10;
        wr32(sp, r2);
        r6 += 1;
        r4 = r8;
        call4(0x8c068370, sp, r0, r4, r5, r6, r7);
    } else if (r8 != 0) {
        wr8(r8, 0);
    }
}
