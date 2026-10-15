#include "tc_rt.h"

void fn_8c035898(s32 param_1)
{
    TcArgs a = {0};
    u32 sp;
    u32 buf;
    u32 puVar2;
    u32 r0;
    u32 i;

    sp = 0x8cffdfc0u;
    wr32(sp, (u32)param_1);
    puVar2 = rd32((u32)param_1 + 0x108u);
    if (rd32(puVar2 + 0x114u) != 0u) {
        return;
    }
    a.r[0] = puVar2;
    r0 = tc_call(0x8c03482cu, &a);
    if (r0 != 0u) {
        return;
    }

    buf = sp + 4u;
    for (i = 0u; i < 12u; i++) {
        wr32(buf + i * 4u, rd32(puVar2 + i * 4u));
    }

    a.r[0] = puVar2 + 0x54u;
    a.r[1] = puVar2;
    (void)tc_call(0x8c0633ccu, &a);

    a.r[0] = buf;
    a.r[1] = puVar2;
    r0 = tc_call(0x8c06322cu, &a);
    if (r0 != 0u) {
        return;
    }

    wr32(rd32(sp) + 0x68u, rd32(rd32(sp) + 0x68u) | 1u);
}
