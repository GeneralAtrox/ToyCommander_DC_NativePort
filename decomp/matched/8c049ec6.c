#include "tc_rt.h"

void fn_8c049ec6(u32 param_1, u32 param_2)
{
    /* local_14 lives at [r15+0] of this frame (r15 = frame base - 20). */
    u32 local_14 = 0x8cffdfecu;
    u32 n;
    u32 uVar2;
    u32 iVar1;
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    n = rd32(param_2);
    if (n != 0) {
        uVar2 = (n + 3u) & 0xfffffffcu;
        a.r[0] = local_14;
        a.r[1] = uVar2;
        a.r[2] = 4u;
        a.r[3] = 2u;
        iVar1 = tc_call(0x8c069bf8u, &a);
        if (iVar1 != 0) {
            a.r[0] = rd32(local_14);
            a.r[1] = rd32(param_1);
            a.r[2] = uVar2;
            a.r[3] = 2u;
            (void)tc_call(0x8c049e1cu, &a);
            wr32(param_1, rd32(local_14));
            return;
        }
    }
    wr32(param_2, 0u);
}
