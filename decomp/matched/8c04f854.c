#include "tc_rt.h"

u32 fn_8c04f854(s32 param_1)
{
    TcArgs args = { { (u32)param_1, 0, 0, 0 }, { 0 } };

    if (param_1 >= 0 && param_1 <= 3) {
        wr8(0x8c110cb8u + (u32)param_1, 0);
        return 0;
    }
    return tc_call(0x8c06ee0e, &args);
}
