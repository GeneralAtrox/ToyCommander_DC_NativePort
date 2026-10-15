#include "tc_rt.h"

/* The stack arguments of a call made with r15 = sp: s[0..7] are the words at
 * @(0,r15)..@(28,r15) at the call. They are read back from guest memory, so
 * s[0] is the word the original just stored at @(0,r15). */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

/* The original keeps its frame on the stack. r15 is not visible through tc_rt.h,
 * so the entry stack pointer is assumed to be the value below. */
u32 fn_8c04ca3c(u32 param_r4)
{
    u32 sp = 0x8cffe000u;
    u32 frame = sp - 516u;   /* r15 after sts.l PR,@-r15 and add r0,r15 (r0 = 0xfffffe00) */
    TcArgs a1 = { { 0, 0, 0, 0 }, { 0 } };
    TcArgs a2 = { { 0, 0, 0, 0 }, { 0 } };

    /* mov.l r3,@-r15 with r3 = frame */
    wr32(frame - 4u, frame);

    /* bsr 0x8c04cc28: r4 = param, r5 = 0, r6 = 0, r7 = frame - 4 + 260 */
    a1.r[0] = param_r4;
    a1.r[1] = 0u;
    a1.r[2] = 0u;
    a1.r[3] = (frame - 4u) + 260u;
    set_stack_args(&a1, frame - 4u);
    (void)tc_call(0x8c04cc28u, &a1);

    /* mov.l r3,@-r15 with r3 = (frame - 4) + 4 = frame */
    wr32(frame - 8u, frame);

    /* bsr 0x8c04ce18: r4 = 0x8c0df504, r5 = 0, r6 = 0, r7 = frame - 8 + 264 */
    a2.r[0] = 0x8c0df504u;
    a2.r[1] = 0u;
    a2.r[2] = 0u;
    a2.r[3] = (frame - 8u) + 264u;
    set_stack_args(&a2, frame - 8u);
    (void)tc_call(0x8c04ce18u, &a2);

    /* mov.l 0x8c04ca9c,r0 : r0 = literal value 0x8c0df504 (not dereferenced) */
    return 0x8c0df504u;
}
