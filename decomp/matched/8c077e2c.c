#include "tc_rt.h"

void fn_8c077e2c(s32 param_1, s32 param_2, s32 param_3)
{
    TcArgs a = {{0}};
    TcArgs b = {{0}};
    u32 r13 = (u32)param_2;
    u32 flags;

    /* prologue: r15 = 0x8cffdff0 here; mov.l r4,@r15 stores param_1 in the local slot */
    wr32(0x8cffdff0u, (u32)param_1);

    flags = rd32(r13 + 0x14u);
    if ((flags & 2u) != 0u) {
        return;
    }

    if (param_3 != 0) {
        flags = rd32(r13 + 0x14u);
        if ((flags & 1u) != 0u) {
            return;
        }
        a.r[0] = r13;
        (void)tc_call(0x8c077db6u, &a);
        flags = rd32(r13 + 0x14u);
        wr32(r13 + 0x14u, flags | 1u);
        return;
    }

    flags = rd32(r13 + 0x14u);
    if ((flags & 1u) != 0u) {
        a.r[0] = r13;
        (void)tc_call(0x8c077db6u, &a);
        flags = rd32(r13 + 0x14u);
        wr32(r13 + 0x14u, flags & 0xfffffffeu);
    }

    if ((u32)param_1 != rd32(0x8c1128c4u)) {
        wr32((u32)param_1 + 8u, 0xffffffffu);
    }

    /* epilogue: tail call to 8c077dcc (no argument registers) */
    (void)tc_call(0x8c077dcc, &b);
}
