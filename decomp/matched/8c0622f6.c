#include "tc_rt.h"

u32 fn_8c0622f6(u32 param_1, u32 param_2)
{
    /* fldi0 fr5 */
    f32 fr5 = 0.0f;
    /* add #0x20,r4 */
    u32 r4 = param_2 + 0x20;

    /* fmov.s fr4,@r4 : fr4 holds param_1 as raw bits */
    wr32(r4, param_1);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr4,@-r4 */
    r4 -= 4;
    wr32(r4, param_1);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr5,@-r4 */
    r4 -= 4;
    wrf32(r4, fr5);
    /* fmov.s fr4,@-r4 */
    r4 -= 4;
    wr32(r4, param_1);

    /* rts with delay slot mov r4,r0 */
    return r4;
}
