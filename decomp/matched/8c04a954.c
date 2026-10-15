#include "tc_rt.h"

void fn_8c04a954(void)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 i;

    (void)tc_call(0x8c04a8ca, &a);

    for (i = 0; i < 0x40; i += 2) {
        a.r[0] = 0x8c0d99a8u + i * 0x24u;
        a.r[1] = 0x24u;
        (void)tc_call(0x8c04eed8, &a);

        a.r[0] = 0x8c0d99a8u + (i + 1) * 0x24u;
        a.r[1] = 0x24u;
        (void)tc_call(0x8c04eed8, &a);
    }

    a.r[0] = 0x8c0d90a8u;
    a.r[1] = 0x8c0d99a8u;
    a.r[2] = 0x900u;
    (void)tc_call(0x8c04efa8, &a);
}
