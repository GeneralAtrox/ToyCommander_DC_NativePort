#include "tc_rt.h"

/* Calls a callee that takes two integer arguments in r4 and r5. */
static u32 call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0, 0 }, { 0 }, { 0 }, { 0 } };
    return tc_call(target, &args);
}

u32 fn_8c066f14(s32 param_1, s32 param_2, s32 param_3)
{
    u32 p1 = (u32)param_1;
    u32 p3 = (u32)param_3;
    u32 frame = 0x8cffdfe0u;              /* r15 after the prologue: saved param_2 local */
    u32 base = 0x8c0ff0e4u + p1 * 0x5cu;  /* r13: per-index record */
    u32 ga = 0x8c0a8920u;                 /* r8 */
    u32 gb = 0x8c0a7590u;                 /* r9 */

    wr32(frame, (u32)param_2);

    if (param_2 == 1) {
        if (p3 == 0) {
            u32 r = call_r4_r5(0x8c0b0b90u, p1, base + 0x18u);
            if (r == 0) {
                wr32(base + 4, rd32(base + 4) | 7);
            } else if (r == 0xffffffffu) {
                wr32(base + 4, rd32(base + 4) | 3);
            } else if (r != 0xffffff01u) {
                wr32(base + 4, rd32(base + 4) | 1);
            }
            wr32(base + 0x14, r);
        }
    } else if (param_2 == 2) {
        if (rd32(base + 0x58) != 0) {
            call_r4_r5(0x8c04f102u, rd32(base + 0x58), 0);
            wr32(base + 0x58, 0);
            if (rd32(gb) == 0 && rd32(ga) != 0) {
                wr32(gb, rd32(ga));
                wr32(ga, 0);
            }
        }
        wr32(base + 4, rd32(base + 4) & 0xfffffff8u);
        wr32(base + 0x10, 0);
        wr32(base + 0xc, 0);
        wr32(base + 8, 0);
        call_r4_r5(0x8c04eed8u, base + 0x18u, 0x38);
    } else if (param_2 == 0xc || param_2 == 0xb || param_2 == 7) {
        if (param_2 == 0xc && rd32(base + 0x58) != 0) {
            call_r4_r5(0x8c04f102u, rd32(base + 0x58), 0);
            wr32(base + 0x58, 0);
        }
        wr32(base + 0x14, p3);
        call_r4_r5(0x8c0b0b90u, p1, base + 0x18u);
        if (rd32(base + 0x54) != 0) {
            call_r4_r5(rd32(base + 0x54), p1, p3);
            if (rd32(frame) != 0xb && rd32(gb) == 0 && rd32(ga) != 0) {
                wr32(gb, rd32(ga));
                wr32(ga, 0);
            }
        }
    } else {
        wr32(base + 0x14, p3);
        call_r4_r5(0x8c0b0b90u, p1, base + 0x18u);
    }

    wr32(base + 8, 0);
    return 0;
}
