#include "tc_rt.h"

/* Address of the table entry for the current value of the global at 0x8c0a5b78.
 * The original re-reads the global before every call, so this helper does too. */
static u32 table_addr(u32 off)
{
    u32 n = rd32(0x8c0a5b78);
    return n * 0x50 + 0x8c0c902c + off;
}

void fn_8c023378(u32 param_1, u32 param_2, u32 param_3, u32 param_r4)
{
    TcArgs args = { 0 };
    u32 r;

    args.r[0] = param_r4;
    args.r[1] = table_addr(0x10);
    args.r[2] = param_2;
    args.r[3] = param_3;
    r = tc_call(0x8c0225ee, &args);
    if (r != 0) {
        args.r[0] = param_1;
        args.r[1] = table_addr(0x14);
        r = tc_call(0x8c0225ee, &args);
        if (r != 0) {
            args.r[0] = param_2;
            args.r[1] = table_addr(0x18);
            r = tc_call(0x8c0225ee, &args);
            if (r != 0) {
                args.r[0] = param_3;
                args.r[1] = table_addr(0x1c);
                (void)tc_call(0x8c0225ee, &args);
            }
        }
    }
}
