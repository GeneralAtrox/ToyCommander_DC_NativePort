#include "tc_rt.h"

void fn_8c04e794(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r13; (void)r15; (void)t; (void)pr;
    /* 8c04e794  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04e796  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04e798  add #-4,r15 */
    r15 -= 4u;
    /* 8c04e79a  mov.l @(0x8c04e850),r13 */
    r13 = 0x8c0e0078u;
    /* 8c04e79c  mov #0,r3 */
    /* 8c04e79e  mov.l @(0x8c04e854),r2 */
    /* 8c04e7a0  mov.l r3,@r13 */
    wr32(0x8c0e0078u, 0x0u);
    /* 8c04e7a2  jsr @r2; 8c04e7a4  mov r15,r4 */
    r4 = r15;
    sh4_set_r(13, r13);
    a.r[0] = r15;
    r0 = tc_call(0x8c0babeau, &a);
    r13 = sh4_r(13);
    /* 8c04e7a6  tst r0,r0 */
    t = r0 == 0;
    /* 8c04e7a8  bf 0x8c04e7b6 */
    if (t) {
        /* 8c04e7aa  mov.l @r15,r2 */
        /* 8c04e7ac  tst r2,r2 */
        t = rd32(r15) == 0;
        /* 8c04e7ae  bf 0x8c04e7b6 */
        if (t) {
            /* 8c04e7b0  mov.l @r13,r0 */
            /* 8c04e7b2  or #0x01,r0 */
            /* 8c04e7b4  mov.l r0,@r13 */
            wr32(r13, (rd32(r13) | 0x01u));
        }
    }
    /* 8c04e7b6  mov.l @(0x8c04e858),r3 */
    /* 8c04e7b8  jsr @r3; 8c04e7ba  mov r15,r4 */
    r4 = r15;
    sh4_set_t(t);
    a.r[0] = r15;
    r0 = tc_call(0x8c0bac38u, &a);
    r13 = sh4_r(13);
    /* 8c04e7bc  tst r0,r0 */
    t = r0 == 0;
    /* 8c04e7be  bf 0x8c04e7e6 */
    if (t) {
        /* 8c04e7c0  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c04e7c2  cmp/eq #48,r0 */
        t = r0 == 0x30u;
        /* 8c04e7c4  bt 0x8c04e7d2 */
        if (t) {
            /* 8c04e7d2  mov.l @r13,r0 */
            r0 = rd32(r13);
            /* 8c04e7d4  bra 0x8c04e7dc; 8c04e7d6  or #0x02,r0 */
            r0 |= 0x02u;
            /* 8c04e7dc  bra 0x8c04e7e6; 8c04e7de  mov.l r0,@r13 */
            wr32(r13, r0);
        } else {
            /* 8c04e7c6  cmp/eq #49,r0 */
            t = r0 == 0x31u;
            /* 8c04e7c8  bt 0x8c04e7d8 */
            if (t) {
                /* 8c04e7d8  mov.l @r13,r0 */
                /* 8c04e7da  or #0x04,r0 */
                r0 = rd32(r13) | 0x04u;
                /* 8c04e7dc  bra 0x8c04e7e6; 8c04e7de  mov.l r0,@r13 */
                wr32(r13, r0);
            } else {
                /* 8c04e7ca  cmp/eq #50,r0 */
                t = r0 == 0x32u;
                /* 8c04e7cc  bt 0x8c04e7e0 */
                if (t) {
                    /* 8c04e7e0  mov.l @r13,r0 */
                    /* 8c04e7e2  or #0x08,r0 */
                    /* 8c04e7e4  mov.l r0,@r13 */
                    wr32(r13, (rd32(r13) | 0x08u));
                } else {
                    /* 8c04e7ce  bra 0x8c04e7e6; 8c04e7d0  nop */
                }
            }
        }
    }
    /* 8c04e7e6  mov.l @(0x8c04e85c),r3 */
    /* 8c04e7e8  jsr @r3; 8c04e7ea  mov r15,r4 */
    r4 = r15;
    sh4_set_t(t);
    a.r[0] = r15;
    r0 = tc_call(0x8c0bac68u, &a);
    r13 = sh4_r(13);
    /* 8c04e7ec  tst r0,r0 */
    t = r0 == 0;
    /* 8c04e7ee  bf 0x8c04e83a */
    if (t) {
        /* 8c04e7f0  mov.l @r15,r0 */
        r0 = rd32(r15);
        /* 8c04e7f2  cmp/eq #0,r0 */
        t = r0 == 0x0u;
        /* 8c04e7f4  bt 0x8c04e80e */
        if (t) {
            /* 8c04e80e  mov.l @r13,r0 */
            r0 = rd32(r13);
            /* 8c04e810  bra 0x8c04e838; 8c04e812  or #0x10,r0 */
            r0 |= 0x10u;
            /* 8c04e838  mov.l r0,@r13 */
            wr32(r13, r0);
        } else {
            /* 8c04e7f6  cmp/eq #1,r0 */
            t = r0 == 0x1u;
            /* 8c04e7f8  bt 0x8c04e814 */
            if (t) {
                /* 8c04e814  mov.l @r13,r0 */
                r0 = rd32(r13);
                /* 8c04e816  bra 0x8c04e838; 8c04e818  or #0x20,r0 */
                r0 |= 0x20u;
                /* 8c04e838  mov.l r0,@r13 */
                wr32(r13, r0);
            } else {
                /* 8c04e7fa  cmp/eq #2,r0 */
                t = r0 == 0x2u;
                /* 8c04e7fc  bt 0x8c04e81a */
                if (t) {
                    /* 8c04e81a  mov.l @r13,r0 */
                    r0 = rd32(r13);
                    /* 8c04e81c  bra 0x8c04e838; 8c04e81e  or #0x40,r0 */
                    r0 |= 0x40u;
                    /* 8c04e838  mov.l r0,@r13 */
                    wr32(r13, r0);
                } else {
                    /* 8c04e7fe  cmp/eq #4,r0 */
                    t = r0 == 0x4u;
                    /* 8c04e800  bt 0x8c04e820 */
                    if (t) {
                        /* 8c04e820  mov.l @r13,r2 */
                        /* 8c04e822  mov.w @(0x8c04e84a),r3 */
                        /* 8c04e824  or r3,r2 */
                        r2 = rd32(r13) | 0x100u;
                        /* 8c04e826  bra 0x8c04e83a; 8c04e828  mov.l r2,@r13 */
                        wr32(r13, r2);
                    } else {
                        /* 8c04e802  cmp/eq #5,r0 */
                        t = r0 == 0x5u;
                        /* 8c04e804  bt 0x8c04e82a */
                        if (t) {
                            /* 8c04e82a  mov.l @r13,r1 */
                            /* 8c04e82c  mov.w @(0x8c04e84c),r3 */
                            /* 8c04e82e  or r3,r1 */
                            r1 = rd32(r13) | 0x200u;
                            /* 8c04e830  bra 0x8c04e83a; 8c04e832  mov.l r1,@r13 */
                            wr32(r13, r1);
                        } else {
                            /* 8c04e806  cmp/eq #3,r0 */
                            t = r0 == 0x3u;
                            /* 8c04e808  bt 0x8c04e834 */
                            if (t) {
                                /* 8c04e834  mov.l @r13,r0 */
                                /* 8c04e836  or #0x80,r0 */
                                r0 = rd32(r13) | 0x80u;
                                /* 8c04e838  mov.l r0,@r13 */
                                wr32(r13, r0);
                            } else {
                                /* 8c04e80a  bra 0x8c04e83a; 8c04e80c  nop */
                            }
                        }
                    }
                }
            }
        }
    }
    /* 8c04e83a  mov.l @(0x8c04e860),r2 */
    /* 8c04e83c  jsr @r2; 8c04e83e  nop */
    sh4_set_t(t);
    a.r[0] = r4;
    r0 = tc_call(0x8c0b0758u, &a);
    r13 = sh4_r(13);
    /* 8c04e840  tst r0,r0 */
    t = r0 == 0;
    /* 8c04e842  bf 0x8c04e868 */
    do {
        if (!t) {
            /* 8c04e868  mov.l @(0x8c04e96c),r3 */
            /* 8c04e86a  jsr @r3; 8c04e86c  mov r15,r4 */
            r4 = r15;
            sh4_set_t(t);
            a.r[0] = r15;
            r0 = tc_call(0x8c0bacf0u, &a);
            r13 = sh4_r(13);
            /* 8c04e86e  tst r0,r0 */
            t = r0 == 0;
            /* 8c04e870  bf 0x8c04e8aa */
            if (!t) break;
            /* 8c04e872  mov.l @r15,r0 */
            r0 = rd32(r15);
            /* 8c04e874  cmp/eq #48,r0 */
            t = r0 == 0x30u;
            /* 8c04e876  bt 0x8c04e888 */
            if (t) {
                /* 8c04e888  mov.l @(0x8c04e970),r3 */
                r3 = 0x00010000u;
                /* 8c04e88a  bra 0x8c04e89a; 8c04e88c  nop */
            } else {
                /* 8c04e878  cmp/eq #50,r0 */
                t = r0 == 0x32u;
                /* 8c04e87a  bt 0x8c04e88e */
                if (t) {
                    /* 8c04e88e  mov.l @r13,r1 */
                    /* 8c04e890  mov.l @(0x8c04e974),r3 */
                    /* 8c04e892  or r3,r1 */
                    r1 = rd32(r13) | 0x00040000u;
                    /* 8c04e894  bra 0x8c04e8aa; 8c04e896  mov.l r1,@r13 */
                    wr32(r13, r1);
                    break;
                }
                /* 8c04e87c  cmp/eq #51,r0 */
                t = r0 == 0x33u;
                /* 8c04e87e  bt 0x8c04e898 */
                if (!t) {
                    /* 8c04e880  cmp/eq #49,r0 */
                    t = r0 == 0x31u;
                    /* 8c04e882  bt 0x8c04e8a2 */
                    if (t) {
                        /* 8c04e8a2  mov.l @r13,r1 */
                        /* 8c04e8a4  mov.l @(0x8c04e97c),r3 */
                        /* 8c04e8a6  or r3,r1 */
                        /* 8c04e8a8  mov.l r1,@r13 */
                        wr32(r13, (rd32(r13) | 0x00020000u));
                        break;
                    }
                    /* 8c04e884  bra 0x8c04e8aa; 8c04e886  nop */
                    break;
                }
                /* 8c04e898  mov.l @(0x8c04e978),r3 */
                r3 = 0x00080000u;
            }
        } else {
            /* 8c04e844  mov.l @(0x8c04e864),r3 */
            r3 = 0x00100000u;
            /* 8c04e846  bra 0x8c04e89a; 8c04e848  nop */
        }
        /* 8c04e89a  mov.l @r13,r2 */
        /* 8c04e89c  or r3,r2 */
        r2 = rd32(r13) | r3;
        /* 8c04e89e  bra 0x8c04e8aa; 8c04e8a0  mov.l r2,@r13 */
        wr32(r13, r2);
    } while (0);
    /* 8c04e8aa  add #4,r15 */
    r15 += 4u;
    /* 8c04e8ac  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04e8ae  rts; 8c04e8b0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_t(t);
    return;
}
