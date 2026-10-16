#include "tc_rt.h"

s32 fn_8c023602(void)
{
    TcArgs args = { { 0x41u, 9u, 0x8c0a5a60u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    /* bra 0x8c0234da: tail call, r4 = 0x41, r5 = 9, r6 = global 0x8c0a5a60 */
    return (s32)tc_call(0x8c0234dau, &args);
    
}
