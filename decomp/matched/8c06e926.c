#include "tc_rt.h"

void fn_8c06e926(u32 param_1)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    u32 r2;
    u32 r3;

    if (param_1 == 0u) {
        return;
    }

    r2 = rd32(param_1);
    if (r2 != 0u) {
        /* delay slot: mov.l @r13,r4 */
        a.r[0] = rd32(param_1);
        (void)tc_call(0x8c04f102u, &a);
    }

    r3 = rd32(param_1 + 4u);
    if (r3 != 0u) {
        /* delay slot: mov.l @(0x4,r13),r4 */
        a.r[0] = rd32(param_1 + 4u);
        (void)tc_call(0x8c04f102u, &a);
    }

    /* delay slot: mov r13,r4 */
    a.r[0] = param_1;
    (void)tc_call(0x8c04f102u, &a);
}
