#include "tc_rt.h"

u32 fn_8c04d28c(void)
{
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r;

    a.r[0] = 0x8c0df708;
    a.r[1] = 0x8cffdefc;
    r = tc_call(0x8c06ed0c, &a);
    if (r != 0) {
        b.r[0] = 0x8cffdefc;
        return tc_call(0x8c04d170, &b);
    }
    return 0;
}
