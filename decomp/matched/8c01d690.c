#include "tc_rt.h"

/* Builds the argument block for a call made with r15 = sp.
 * r4 and r5 are the only argument registers this function sets;
 * the stack words are the guest words at @(0..28,r15). */
static void make_args(TcArgs *args, u32 r4, u32 r5, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
        args->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
    args->r[0] = r4;
    args->r[1] = r5;
}

u32 fn_8c01d690(u32 param_1)
{
    TcArgs args;
    u32 sp;
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 and add #-0x8,r15: r15 = 0x8cffdff4.
     * The saved PR (0x8cffdffc) is not readable from C, so that slot is not written. */
    sp = 0x8cffdff4u;

    /* mov.l r4,@r15 */
    wr32(sp, param_1);

    /* bsr 0x8c01ca2c with r4 = param_1 */
    make_args(&args, param_1, 0, sp);
    first = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(sp + 4, first);

    /* bsr 0x8c01ca2c with r4 = @r15 */
    make_args(&args, rd32(sp), 0, sp);
    second = tc_call(0x8c01ca2c, &args);

    /* jsr @r3 (0x8c01ec40) with r4 = first, r5 = second */
    make_args(&args, rd32(sp + 4), second, sp);
    (void)tc_call(0x8c01ec40, &args);

    /* add #0x8,r15; lds.l @r15+,PR; rts; mov #0x0,r0 */
    return 0;
}
