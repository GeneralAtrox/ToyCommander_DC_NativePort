#include "tc_rt.h"

void fn_8c0760a4(s32 param_1)
{
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    u32 base = (u32)param_1;
    u32 sp = 0x8cffe000u;
    u32 r1;
    u32 r3;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 t;

    /* prologue: mov.l r13,@-r15 ; r12 ; r11 ; r10 ; r9 ; r8 ; sts.l PR,@-r15 */
    sp -= 4u;
    wr32(sp, sh4_r(13));
    sp -= 4u;
    wr32(sp, sh4_r(12));
    sp -= 4u;
    wr32(sp, sh4_r(11));
    sp -= 4u;
    wr32(sp, sh4_r(10));
    sp -= 4u;
    wr32(sp, sh4_r(9));
    sp -= 4u;
    wr32(sp, sh4_r(8));
    sp -= 4u;
    wr32(sp, 0u);
    /* add r0,r15 with r0 = 0xffffff00 */
    sp += 0xffffff00u;

    /* jsr 8c04ca3c(r4 = param_1); r1 = r0 */
    a.r[0] = base;
    r1 = tc_call(0x8c04ca3cu, &a);

    /* jsr 8c067e88(r0 = sp, r1 = r1) */
    a.rlo[0] = sp;
    a.rlo[1] = r1;
    (void)tc_call(0x8c067e88u, &a);

    /* jsr 8c068320(r4 = sp); r10 = r0 */
    a.r[0] = sp;
    r10 = tc_call(0x8c068320u, &a);

    /* r4 = 576 + param_1; r6 = 0; r7 = 0; r5 = [base+580]*r6 + [base+576] */
    r7 = 0u;
    r6 = 0u;
    r5 = rd32(base + 580u);
    r5 = (u32)(r6 * r5);
    r3 = rd32(base + 576u);
    r5 = r5 + r3;
    r11 = r5;
    r12 = 0u;
    r3 = rd32(base + 524u);

    if ((s32)r3 > 0) {
        for (;;) {
            /* jsr 8c04f804(r4 = [r11], r5 = sp, r6 = r10) */
            a.r[0] = rd32(r11);
            a.r[1] = sp;
            a.r[2] = r10;
            a.r[3] = r7;
            t = tc_call(0x8c04f804u, &a);
            if (t == 0u) {
                /* jsr 8c076d44(r4 = [base+560], r5 = r12); then bra epilogue */
                a.r[0] = rd32(base + 560u);
                a.r[1] = r12;
                (void)tc_call(0x8c076d44u, &a);
                break;
            }
            r12 = r12 + 1u;
            r3 = rd32(base + 524u);
            r11 = r11 + 4u;
            if ((s32)r12 >= (s32)r3) {
                break;
            }
        }
    }

    /* epilogue: r15 += 256; pops restore r8..r13 and PR; rts */
    sp += 0x100u;
}
