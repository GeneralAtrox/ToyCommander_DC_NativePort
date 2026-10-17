#include "tc_rt.h"

void fn_8c08df64(void)
{
    TcArgs a;
    u32 i;

    wr32(0x8c0af810u, 0u);

    for (i = 0; i < 4; i++) {
        a.r[i] = 0u;
    }
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0u;
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0u;
    }

    a.r[0] = 0x8c1138c8u;
    a.r[1] = 0xffffffffu;
    a.r[2] = 0x00000d80u;
    (void)tc_call(0x8c08ed9au, &a);

    a.r[0] = 0x8c114648u;
    a.r[1] = 0xffffffffu;
    a.r[2] = 0x00000096u;
    (void)tc_call(0x8c08ed9au, &a);
    return;
}
