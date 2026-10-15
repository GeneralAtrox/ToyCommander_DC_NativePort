#include "tc_rt.h"

/* Sets up a call's argument block. The stack words @(0..28,r15) are read from the frame
 * as they are at the call. The caller then sets the registers the call actually uses. */
static void init_args(TcArgs *a, u32 frame)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        a->r[i] = 0;
        a->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(frame + 4 * i);
    }
}

void fn_8c04f804(u32 param_1, u32 param_2, u32 param_r4)
{
    TcArgs args;
    u32 frame;

    /* sts.l PR,@-r15 (PR is not modelled), then add r0,r15 with r0 = 0xfffffdf8 */
    frame = 0x8cffe000u - 4u;
    frame = frame + 0xfffffdf8u;

    wr32(frame + 4u, param_1);
    wr32(frame, param_2);

    /* jsr @r3 (0x8c067e88): r0 = frame+0x108, r1 = param_r4 */
    init_args(&args, frame);
    args.r[0] = param_r4;
    args.r[1] = param_1;
    args.r[2] = param_2;
    args.rlo[0] = frame + 0x108u;
    args.rlo[1] = param_r4;
    (void)tc_call(0x8c067e88u, &args);

    /* bsr 0x8c04f77c: r4 = frame+0x108 */
    init_args(&args, frame);
    args.r[0] = frame + 0x108u;
    (void)tc_call(0x8c04f77cu, &args);

    /* jsr @r3 (0x8c067e88): r0 = frame+8, r1 = @(4,r15) */
    init_args(&args, frame);
    args.rlo[0] = frame + 8u;
    args.rlo[1] = rd32(frame + 4u);
    (void)tc_call(0x8c067e88u, &args);

    /* bsr 0x8c04f77c: r4 = frame+8 */
    init_args(&args, frame);
    args.r[0] = frame + 8u;
    (void)tc_call(0x8c04f77cu, &args);

    /* jsr @r3 (0x8c068330): r4 = frame+0x108, r5 = frame+8, r6 = @frame */
    init_args(&args, frame);
    args.r[0] = frame + 0x108u;
    args.r[1] = frame + 8u;
    args.r[2] = rd32(frame);
    (void)tc_call(0x8c068330u, &args);
}
