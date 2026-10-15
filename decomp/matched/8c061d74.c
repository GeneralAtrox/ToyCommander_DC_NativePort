#include "tc_rt.h"

void fn_8c061d74(u32 param_r4)
{
    TcArgs c88_args = {0};
    TcArgs cdc_args = {0};
    TcArgs af8_args = {0};
    f32 fr0;
    f32 fr4;

    /* bsr 0x8c061c88: result in fr0 */
    fr0 = tc_callf(0x8c061c88u, &c88_args);
    /* flds fr0,FPUL / bsr 0x8c061cdc / fsts FPUL,fr0: bit-exact round trip, fr0 unchanged */
    tc_call(0x8c061cdc, &cdc_args);
    /* fldi1 fr4 / fdiv fr0,fr4: fr4 = 1.0 / fr0 */
    fr4 = 1.0f;
    fr4 = fr4 / fr0;
    /* bra 0x8c061af8 (tail call), r4 passed through, fr4 = quotient */
    af8_args.r[0] = param_r4;
    af8_args.fr[0] = fr4;
    tc_call(0x8c061af8u, &af8_args);
}
