#include "tc_rt.h"

/* The original spills param_1, param_2 and r2 to the stack frame (r15).
 * The frame address is not available through tc_rt.h, and the slots are
 * only reloaded for the call arguments, so they are kept in locals instead. */
u32 fn_8c06322c(s32 param_1, s32 param_2)
{
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    f32 f7;
    f32 f9;
    f32 f6;
    f32 f8;
    f32 f5;
    f32 f4;
    u32 r2;
    TcArgs args = {{0}};

    f7 = rdf32(p2 + 0x24);
    f9 = rdf32(p1 + 0x24);
    f6 = rdf32(p2 + 0x28);
    f8 = rdf32(p1 + 0x28);
    f5 = rdf32(p1 + 0x2c);
    f4 = rdf32(p2 + 0x2c);

    if (f9 == f7 && f8 == f6 && f5 == f4) {
        r2 = 1;
    } else {
        r2 = 0;
    }

    if (r2 != 0) {
        args.r[0] = p1;
        args.r[1] = p2;
        if (tc_call(0x8c062bea, &args) != 0) {
            return 1;
        }
    }
    return 0;
}
