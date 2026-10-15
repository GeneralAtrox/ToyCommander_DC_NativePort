#include "tc_rt.h"

/* Call a callee that takes its arguments in r4..r7 only. */
static u32 call_int(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args = { { a0, a1, a2, a3 }, { 0.0f } };
    return tc_call(target, &args);
}

void fn_8c016cd8(s32 param_2)
{
    u32 p = (u32)param_2;
    u32 r;
    u32 t;
    u32 f;

    r = call_int(0x8c0394d0, rd32(p + 536), rd32(p + 540), 0, 0);
    if (r != 0) {
        t = call_int(0x8c040f5a, r, 0, 0, 0);
        (void)call_int(0x8c065df6, t, 0, p, 0);
    }

    if (rd32(p + 576) != 0) {
        (void)call_int(0x8c04b202, rd32(p + 576), 0, 0, 0);
        wr32(p + 576, 0);
    }

    r = call_int(0x8c0395dc, rd32(p + 536), rd32(p + 540), 0, 0);
    if (r != 0 && rd32(0x8c0a7304) == 0) {
        f = call_int(0x8c040ff2, r, 0, 0, 0);
        {
            /* Stack words at the call: s0 = 1, s1 = p + 36, s2 = 0.0f bits. */
            TcArgs args = { { f, p + 36, 0, 0 }, { 0.0f }, { 1, p + 36, 0 } };
            (void)tc_call(0x8c04ba3a, &args);
        }
    }
}
