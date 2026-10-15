#include "tc_rt.h"

void fn_8c07517e(u32 param_1)
{
    u32 r6;
    u32 r5;
    u32 r4;
    f32 fr4;

    /* 8c07517e: mov r4,r6 ; add #0xc,r6 */
    r6 = param_1 + 0xc;
    /* 8c075182: mov r6,r5 ; add #0x8,r5 */
    r5 = r6 + 0x8;
    /* 8c075186: fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c075188: fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c07518a: fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c07518c: fmov.s fr4,@-r5 */
    r5 = r5 - 4;
    wrf32(r5, fr4);
    /* 8c07518e: mov r4,r5 ; add #0x8,r4 */
    r5 = param_1;
    r4 = param_1 + 0x8;
    /* 8c075192: fldi0 fr4 */
    fr4 = 0.0f;
    /* 8c075194: fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c075196: fmov.s fr4,@r4 */
    wrf32(r4, fr4);
    /* 8c075198: rts ; 8c07519a: _fmov.s fr4,@-r4 (delay slot) */
    r4 = r4 - 4;
    wrf32(r4, fr4);
}
