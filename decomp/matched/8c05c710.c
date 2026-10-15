#include "tc_rt.h"

/* Calls a guest function with integer arguments r4..r7. Returns the callee's r0. */
static u32 call_r(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    args.r[3] = a3;
    return tc_call(target, &args);
}

void fn_8c05c710(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    /* Stack frame: sp+0 holds param_4, sp+4 holds param_1, sp+8 is the iterator buffer.
     * sp is the entry stack pointer (0x8cffe000) minus the 48 bytes of pushes and locals. */
    u32 sp = 0x8cffdfd0u;
    u32 node;
    u32 result;
    u32 t;
    u32 last_r5;

    wr32(sp + 0, param_4);
    wr32(sp + 4, param_1);
    node = call_r(0x8c080dd8u, sp + 8, rd32(sp + 4), param_3, param_4);

    while (node != 0) {
        result = call_r(rd32(sp + 0), rd32(node), param_5, param_3, param_4);
        wr32(node, result);

        t = rd32(node + 4);
        if (t == 0xfffffffeu || t == 0xffffffffu) {
            last_r5 = param_3;
            result = call_r(param_2, t, param_3, param_3, param_4);
            wr32(node + 4, result);
        } else {
            wr32(0x8c0dfb50u, 0);
            last_r5 = param_3;
            result = call_r(param_2, t, param_3, param_3, param_4);
            wr32(node + 4, result);
            if (result == 0 && param_6 != 0) {
                last_r5 = node;
                call_r(param_6, rd32(0x8c0dfb50u), node, param_3, param_4);
            }
        }

        node = call_r(0x8c080e02u, sp + 8, last_r5, param_3, param_4);
    }
}
