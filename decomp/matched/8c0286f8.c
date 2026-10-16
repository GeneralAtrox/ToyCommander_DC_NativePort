#include "tc_rt.h"

u32 fn_8c0286f8(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    TcArgs args = {{param_r4, param_r5, param_r6, param_r7}, {0}};
    return tc_call(0x8c0506fc, &args);
    
}
