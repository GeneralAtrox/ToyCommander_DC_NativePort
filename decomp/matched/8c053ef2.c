#include "tc_rt.h"

void fn_8c053ef2(f32 param_1, s32 param_2)
{
    TcArgs args;
    f32 fr3;
    u32 base;

    base = (u32)param_2;

    fr3 = param_1;            /* fmov fr4,fr3 */
    fr3 = fr3 * param_1;      /* fmul fr4,fr3 */

    args.r[0] = base;         /* r4 at the tail call */
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = param_1;     /* fr4 still holds param_1 */
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    /* mov #0x4c,r0 ; delay slot: fmov fr3,@(r0,r4) */
    wrf32(base + 0x4c, fr3);

    /* bra 0x8c053ebc (tail call) */
    (void)tc_call(0x8c053ebcu, &args);
}
