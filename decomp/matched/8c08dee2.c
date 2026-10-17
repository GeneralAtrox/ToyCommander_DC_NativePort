#include "tc_rt.h"

u32 fn_8c08dee2(s32 param_1, u32 param_2)
{
    u32 r14_saved;
    u32 pr_saved;
    u32 sp;
    u32 target;
    u32 r0_first;
    u32 r0_second;
    u32 jsr_res;
    u32 t;
    u32 base;
    u32 addr;
    u32 i;
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};

    r14_saved = sh4_r(14);
    pr_saved = 0u;

    /* mov.l r14,@-r15 */
    sp = 0x8cffe000u - 4u;
    wr32(sp, r14_saved);
    /* sts.l PR,@-r15 */
    sp = sp - 4u;
    wr32(sp, pr_saved);
    /* add #-0xc,r15 */
    sp = sp - 12u;
    /* mov.l r5,@r15 ; mov.l r3,@(0x4,r15) */
    wr32(sp, param_2);
    wr32(sp + 4u, param_2);

    /* mov.l @(0x3c,r14),r3 ; jsr @r3 (r4 = param_1, r5 = param_2) */
    target = rd32((u32)param_1 + 0x3cu);
    a.r[0] = (u32)param_1;
    a.r[1] = param_2;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    r0_first = tc_call(target, &a);
    /* mov.l r0,@(0x8,r15) */
    wr32(sp + 8u, r0_first);

    /* bsr 0x8c08df1c ; delay slot: mov.l @r15,r4 */
    a.r[0] = rd32(sp);
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    r0_second = tc_call(0x8c08df1cu, &a);

    /* mov.l @(0x8,r15),r3 */
    jsr_res = rd32(sp + 8u);
    /* mov #0x6c,r2 ; mul.l r2,r0 ; sts MACL,r0 */
    t = r0_second * 0x6cu;
    /* mov r3,r1 ; shll r3 ; add r1,r3 ; shll2 r3 */
    base = jsr_res;
    jsr_res = jsr_res << 1;
    jsr_res = jsr_res + base;
    jsr_res = jsr_res << 2;
    /* mov.l 0x8c08df58,r1 (= 0x8c1138c8) ; add r1,r0 ; add r3,r0 */
    addr = t + 0x8c1138c8u;
    addr = addr + jsr_res;
    /* mov.l @(0x8,r0),r0 */
    return rd32(addr + 8u);
}
