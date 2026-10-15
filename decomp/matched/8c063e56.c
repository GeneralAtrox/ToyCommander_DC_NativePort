#include "tc_rt.h"

u32 fn_8c063e56(u32 param_r4, u32 param_r6, u32 param_r7, u32 param_5, f32 param_fr4, u32 param_r5)
{
    TcArgs args = {0};
    /* r15 after the prologue (entry r15 - 0x34); the stack address is not an input, so it is modelled here */
    u32 frame = 0x8cffdfccu;
    f32 fr3;
    f32 fr2;
    f32 fr4;

    /* mov.l r4,@r15; mov.l r6,@(0x4,r15); mov.l r7,@(0x8,r15) */
    wr32(frame, param_r4);
    wr32(frame + 0x4u, param_r6);
    wr32(frame + 0x8u, param_r7);

    /* bsr 0x8c063da2 with r4 = frame+0x1c, r5 = param_r5, r6 = param_5, fr4 = param_fr4 */
    args.r[0] = frame + 0x1cu;
    args.r[1] = param_r5;
    args.r[2] = param_5;
    args.r[3] = param_r7;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c063da2u, &args);

    /* bsr 0x8c063da2 with r4 = frame+0xc, r5 = param_r6, r6 = param_r7, fr4 = param_fr4 */
    args.r[0] = frame + 0x0cu;
    args.r[1] = param_r6;
    args.r[2] = param_r7;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c063da2u, &args);

    /* fldi1 fr3; fsub fr15,fr3; fldi1 fr2; fadd fr2,fr2; fmul fr15,fr3; fmov fr3,fr4; fmul fr2,fr4 */
    fr3 = 1.0f;
    fr3 = fr3 - param_fr4;
    fr2 = 1.0f;
    fr2 = fr2 + fr2;
    fr3 = fr3 * param_fr4;
    fr4 = fr3;
    fr4 = fr4 * fr2;

    /* bsr 0x8c063da2 with r4 = param_r4, r5 = frame+0x1c, r6 = frame+0xc, fr4 = fr4 */
    args.r[0] = param_r4;
    args.r[1] = frame + 0x1cu;
    args.r[2] = frame + 0x0cu;
    args.fr[0] = fr4;
    (void)tc_call(0x8c063da2u, &args);

    /* mov.l @r15,r0: the value stored at frame+0 */
    return param_r4;
}
