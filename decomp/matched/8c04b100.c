#include "tc_rt.h"

void fn_8c04b100(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r13;
    u32 r12;

    if (param_1 == 0) {
        return;
    }
    /* r13 = count - 1; r12 = &elem[count - 1] = base + 140 * (count - 1) */
    r13 = rd32(param_1) - 1u;
    r12 = r13 * 140u + rd32(param_1 + 8u);
    if ((s32)r13 >= 0) {
        do {
            args.r[0] = rd32(r12 + 4u);
            (void)tc_call(0x8c04ab46u, &args);
            r13 = r13 - 1u;
            r12 = r12 - 140u;
        } while ((s32)r13 >= 0);
    }
    args.r[0] = rd32(param_1 + 8u);
    (void)tc_call(0x8c04f102u, &args);
    args.r[0] = param_1;
    (void)tc_call(0x8c04f102u, &args);
}
