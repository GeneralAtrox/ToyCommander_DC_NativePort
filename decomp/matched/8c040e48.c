#include "tc_rt.h"

u32 fn_8c040e48(void)
{
    u32 r0 = 0, r1 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, pr = 0;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = sh4_r(4);
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)pr;
    /* 8c040e48  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c040e4a  add #-4,r15 */
    r15 -= 4u;
    /* 8c040e4c  mov.l @(0x8c040e84),r3 */
    /* 8c040e4e  mov.l @r3,r0 */
    /* 8c040e50  cmp/eq #2,r0 */
    /* 8c040e52  bf 0x8c040e78 */
    if (rd32(0x8c0a72fcu) == 0x2u) {
        /* 8c040e54  mov.l @(0x8c040e88),r2 */
        /* 8c040e56  mov.l @(0x8c040e8c),r0 */
        /* 8c040e58  mov.l @r2,r3 */
        r3 = rd32(0x8c0d63bcu);
        /* 8c040e5a  mov.l r3,@r15 */
        wr32(r15, r3);
        /* 8c040e5c  mov.l @r15,r1 */
        r1 = rd32(r15);
        /* 8c040e5e  mov.l @r3,r3 */
        r3 = rd32(r3);
        /* 8c040e60  add r3,r1 */
        r1 += r3;
        /* 8c040e62  mov.l @r0,r3 */
        /* 8c040e64  cmp/hs r1,r3 */
        /* 8c040e66  bf 0x8c040e78 */
        if (rd32(0x8c0d63c0u) >= r1) {
            /* 8c040e68  mov.l @(0x8c040e94),r1 */
            /* 8c040e6a  mov.l @(0x8c040e90),r3 */
            r3 = 0x8c0a6018u;
            /* 8c040e6c  jsr @r1; 8c040e6e  mov.l @r3,r4 */
            r4 = rd32(r3);
            sh4_set_r(4, r4);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            r0 = tc_call(0x8c03d84cu, &a);
            /* 8c040e70  add #4,r15 */
            r15 += 4u;
            /* 8c040e72  lds.l @r15+,pr */
            pr = rd32(r15); r15 += 4u;
            /* 8c040e74  rts; 8c040e76  mov #1,r0 */
            r0 = 0x1u;
            return r0;
        }
    }
    /* 8c040e78  mov #0,r0 */
    r0 = 0x0u;
    /* 8c040e7a  add #4,r15 */
    r15 += 4u;
    /* 8c040e7c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c040e7e  rts; 8c040e80  nop */
    return r0;
}
