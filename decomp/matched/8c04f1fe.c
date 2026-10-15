#include "tc_rt.h"

u32 fn_8c04f1fe(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r;

    tc_call(0x8c04f42e, &args);
    r = tc_call(0x8c04f198, &args);
    if (r == 0u) {
        args.r[0] = 0u;
        tc_call(0x8c04ea24, &args);
    }
    return 0u;
}
