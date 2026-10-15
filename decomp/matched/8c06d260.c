#include "tc_rt.h"

u32 fn_8c06d260(s32 param_1, u32 param_2, u32 param_3)
{
    u32 p = (u32)param_1;
    u32 sp = 0x8cffdff0u;
    TcArgs a;

    /* prologue: argument spill onto the stack frame, then the call */
    wr32(sp + 4u, param_2);
    wr32(sp, param_3);

    a.r[0] = p;
    a.r[1] = 0u;
    a.r[2] = 0x250u;
    a.r[3] = 0u;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = param_3;
    a.s[1] = param_2;
    a.s[2] = 0u;
    a.s[3] = 0u;
    a.s[4] = 0u;
    a.s[5] = 0u;
    a.s[6] = 0u;
    a.s[7] = 0u;
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    (void)tc_call(0x8c068208u, &a);

    /* clear one word, then set bits in two bytes (read-modify-write) */
    wr32(p + 0xb4u, 0u);
    wr8(p + 0xbbu, (u8)(rd8(p + 0xbbu) | 0x4u));
    wr8(p + 0xbbu, (u8)(rd8(p + 0xbbu) | 0x2u));
    wr8(p + 0xbau, (u8)(rd8(p + 0xbau) | 0x80u));
    wr8(p + 0xbau, (u8)(rd8(p + 0xbau) | 0x8u));
    wr8(p + 0xbau, (u8)(rd8(p + 0xbau) | 0x4u));
    wr8(p + 0xbau, (u8)(rd8(p + 0xbau) | 0x2u));

    /* table of words */
    wr32(p + 0x1bcu, 0u);
    wr32(p + 0x1b4u, 0u);
    wr32(p + 0x1b8u, 0xffffffffu);
    wr32(p + 0x1c8u, 0x280u);
    wr32(p + 0x1ccu, 0x1e0u);
    wr32(p + 0x1d0u, 2u);
    wr32(p + 0x1d4u, 1u);
    wr32(p + 0x1d8u, 0u);
    wr32(p + 0x1dcu, 0x200000u);
    wr32(p + 0x1e0u, 0xffffffffu);

    wr32(p + 0x88u, 0u);
    wr32(p + 0x8cu, 0u);

    wr32(p + 0x20cu, 3u);

    wr32(p + 0x28u, 0x8c06d254u);
    wr32(p + 0x2cu, 0x8c06d254u);
    wr32(p + 0x30u, 0x8c06d254u);
    wr32(p + 0x24u, 0x8c06d254u);
    wr32(p + 0x20u, param_2);
    wr32(p + 0x34u, param_3);
    wr32(p + 0x38u, 0x8c06d254u);
    wr32(p + 0x3cu, 0x8c06d254u);
    wr32(p + 0x40u, 0x8c06d254u);
    wr32(p + 0x44u, 0x8c06d25cu);
    wr32(p + 0x48u, 0x8c06d254u);
    wr32(p + 0x4cu, 0x8c06d254u);
    wr32(p + 0x50u, 0x8c06d258u);

    return 0u;
}
