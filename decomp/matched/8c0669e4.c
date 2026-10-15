#include "tc_rt.h"

u32 fn_8c0669e4(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    wr32(0x8c0fd888, 0x8c0fd7c8);
    (void)tc_call(0x8c080eea, &args);
    return 1;
}
