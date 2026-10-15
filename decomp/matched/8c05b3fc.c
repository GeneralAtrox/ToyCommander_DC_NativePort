#include "tc_rt.h"

void fn_8c05b3fc(u32 param_1)
{
    /* 8c05b3fc: mov.l 0x8c05b4bc,r3  ; r3 = 0x8c0fcfe0 */
    /* 8c05b3fe: mov.l 0x8c05b4c0,r2  ; r2 = 0x8c0fcfdc */
    /* 8c05b400: mov.l r4,@r3         ; *(0x8c0fcfe0) = r4 */
    wr32(0x8c0fcfe0, param_1);
    /* 8c05b402: rts ; 8c05b404: _mov.l r4,@r2 ; *(0x8c0fcfdc) = r4 (delay slot) */
    wr32(0x8c0fcfdc, param_1);
}
