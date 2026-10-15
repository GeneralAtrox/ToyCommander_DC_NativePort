#include "tc_rt.h"

void fn_8c06e298(s32 param_1)
{
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r6;
    TcArgs a;

    r13 = (u32)param_1;
    if (r13 == 0u) {
        return;
    }

    r2 = rd32(r13 + 0x110u);
    if (r2 != 0u) {
        r3 = rd32(r13 + 0x104u);
        r6 = rd32(r13 + 0x108u);
        wr32(0x8cffdff4u, r3);
        r6 = r6 - r3;
        a.r[0] = r13;
        a.r[1] = r3;
        a.r[2] = r6;
        a.r[3] = 0u;
        a.fr[0] = 0.0f;
        a.fr[1] = 0.0f;
        a.fr[2] = 0.0f;
        a.fr[3] = 0.0f;
        a.fr[4] = 0.0f;
        a.fr[5] = 0.0f;
        a.fr[6] = 0.0f;
        a.fr[7] = 0.0f;
        a.s[0] = r3;
        a.s[1] = 0u;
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
        (void)tc_call(0x8c04ed54u, &a);
    }

    r2 = rd32(r13 + 0x10cu);
    if (r2 != 0u) {
        a.r[0] = rd32(r13 + 0x104u);
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0u;
        a.fr[0] = 0.0f;
        a.fr[1] = 0.0f;
        a.fr[2] = 0.0f;
        a.fr[3] = 0.0f;
        a.fr[4] = 0.0f;
        a.fr[5] = 0.0f;
        a.fr[6] = 0.0f;
        a.fr[7] = 0.0f;
        a.s[0] = 0u;
        a.s[1] = 0u;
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
        (void)tc_call(0x8c04f102u, &a);
    }

    /* tail call: jmp 0x8c04f102 with r4 = r13 */
    a.r[0] = r13;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0u;
    a.s[1] = 0u;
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
    (void)tc_call(0x8c04f102u, &a);
}
