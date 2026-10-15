#include "tc_rt.h"

void fn_8c02259a(void)
{
    const u32 target = 0x8c029f9a;
    TcArgs args = {0};
    s32 outer = 7;
    s32 inner;

    do {
        inner = 7;
        do {
            args.r[0] = (u32)outer;
            args.r[1] = (u32)inner;
            args.r[2] = 1;
            (void)tc_call(target, &args);
            inner = inner - 1;
        } while (inner >= 1);
        outer = outer - 1;
    } while (outer >= 1);

    args.r[0] = 8;
    args.r[1] = 1;
    args.r[2] = 1;
    (void)tc_call(target, &args);
}
