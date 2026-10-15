#include "tc_rt.h"

void fn_8c049b44(void)
{
    /* r13 -> global 8c0d9054 (slot A), r12 -> global 8c0d905c (slot B).
     * Each slot is two 32-bit words: [value, flag]. */
    const u32 slot_a = 0x8c0d9054u;
    const u32 slot_b = 0x8c0d905cu;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r4;
    u32 flag_a;
    u32 flag_b;

    if (rd32(slot_a) == rd32(slot_b)) {
        flag_a = rd32(slot_a + 4u);
        flag_b = rd32(slot_b + 4u);
        if (flag_a == flag_b) {
            args.r[0] = flag_b;
            (void)tc_call(0x8c0b31b8u, &args);
            if (rd32(slot_a + 4u) != 0u) {
                return;
            }
            if (rd32(slot_b) == 0xffffffffu) {
                return;
            }
            if (tc_call(0x8c0b31a0u, &args) != 1u) {
                return;
            }
            wr32(slot_b, 0xffffffffu);
            wr32(slot_a, 0xffffffffu);
            wr32(slot_b + 4u, 0u);
            wr32(slot_a + 4u, 0u);
        } else if (flag_b == 0u) {
            args.r[0] = 0u;
            if (tc_call(0x8c0b323au, &args) != 0u) {
                return;
            }
            wr32(slot_a + 4u, 0u);
        } else {
            args.r[0] = flag_b;
            if (tc_call(0x8c0b3218u, &args) != 0u) {
                return;
            }
            wr32(slot_a + 4u, 1u);
        }
    } else {
        r4 = rd32(slot_a);
        if (r4 != 0xffffffffu) {
            args.r[0] = r4;
            if (tc_call(0x8c0b3200u, &args) != 0u) {
                return;
            }
            wr32(slot_a, 0xffffffffu);
            wr32(slot_a + 4u, 0u);
        }
        r4 = rd32(slot_b);
        if (r4 == 0xffffffffu) {
            return;
        }
        if (rd32(slot_b + 4u) != 0u) {
            return;
        }
        args.r[0] = (u8)r4;
        args.r[1] = (u8)r4;
        args.r[2] = 0u;
        if (tc_call(0x8c0b31d0u, &args) != 0u) {
            return;
        }
        wr32(slot_a, rd32(slot_b));
        wr32(slot_a + 4u, 0u);
    }
}
