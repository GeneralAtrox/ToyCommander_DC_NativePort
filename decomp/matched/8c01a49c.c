#include "tc_rt.h"

void fn_8c01a49c(s32 param_1)
{
    u32 guest = (u32)param_1;
    u32 r3;
    s32 count;
    u32 ptr;
    u32 val;
    TcArgs args = {{0}, {0}};

    r3 = rd32(guest + 0x88);
    if (r3 != 0) {
        count = (s32)rd32(guest + 0x88);
        ptr = rd32(guest + 0x8c);
        if (count > 0) {
            do {
                val = rd32(ptr);
                ptr = ptr + 4;
                args.r[0] = guest;
                args.r[1] = val;
                (void)tc_call(0x8c01a3ecu, &args);
                count = count - 1;
            } while (count > 0);
        }
    }
}
