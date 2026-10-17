#include "tc_rt.h"

void fn_8c09b040(s32 param_1, s32 param_2)
{
    u32 base;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r0;
    u32 r2;
    u32 r3;
    u32 mac;

    base = (u32)param_1;
    r6 = (u32)param_2;

    /* mov.l 0x8c09cf44,r7; select cf04 unless (word@(0x1104) & 3) == 2 */
    r7 = 0x8c09cf44u;
    if ((rd16(base + 0x1104u) & 3u) != 2u) {
        r7 = 0x8c09cf04u;
    }

    r5 = 0u;
    r2 = rd32(base + 0x2a0u);
    r3 = r5;
    if (r3 >= r2) {
        return;
    }

    do {
        r3 = (u32)rd8(base + 0x59u) + 1u;
        r0 = rd32(base + 0x1080u);
        mac = r3 * r5;
        r5 = r5 + 1u;
        r3 = mac + r6;
        r3 = r3 << 2;
        wr32(r0 + r3, r7);
        r3 = rd32(base + 0x2a0u);
    } while (r5 < r3);
}
