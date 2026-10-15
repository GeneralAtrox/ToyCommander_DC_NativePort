#include "tc_rt.h"

void fn_8c04a806(s32 param_1, s32 param_2, u32 param_3)
{
    u32 table = 0x8c0d99a8u;
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 entry1 = table + p1 * 36u;
    u32 entry2 = table + p2 * 36u;

    wr8(entry1 + 0x21u, (u8)param_3);
    wr16(entry1 + 0x1cu, (u16)(0x100u | p2));
    wr8(entry1 + 0x23u, 1);

    wr8(entry2 + 0x21u, (u8)param_3);
    wr16(entry2 + 0x1cu, (u16)(0x100u | p1));
    wr8(entry2 + 0x23u, 1);
}
