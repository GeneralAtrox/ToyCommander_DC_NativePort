#include "tc_rt.h"

void fn_8c026c3e(void)
{
    TcArgs args;
    u32 i;

    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
    }

    (void)tc_call(0x8c042ee2, &args);
    (void)tc_call(0x8c065c88, &args);
    (void)tc_call(0x8c016d78, &args);
    (void)tc_call(0x8c010ece, &args);
    (void)tc_call(0x8c0187a0, &args);
    (void)tc_call(0x8c033aa4, &args);
    return;
}
