#include "tc_rt.h"

u32 fn_8c07d68c(s32 param_1)
{
    TcArgs a;
    u32 r13;
    u32 r12;
    u32 r11;
    u32 v;
    u32 t;
    f32 f4;
    f32 f5;

    r13 = (u32)param_1;
    if (r13 == 0) {
        return 0;
    }

    a.r[0] = r13;
    a.r[1] = 0x70000007u;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f; a.fr[1] = 0.0f; a.fr[2] = 0.0f; a.fr[3] = 0.0f;
    a.fr[4] = 0.0f; a.fr[5] = 0.0f; a.fr[6] = 0.0f; a.fr[7] = 0.0f;
    a.s[0] = 0; a.s[1] = 0; a.s[2] = 0; a.s[3] = 0;
    a.s[4] = 0; a.s[5] = 0; a.s[6] = 0; a.s[7] = 0;
    a.rlo[0] = 0; a.rlo[1] = 0; a.rlo[2] = 0; a.rlo[3] = 0;
    r12 = tc_call(0x8c077098u, &a);
    if (r12 == 0) {
        return 0;
    }

    if ((rd32(r13 + 0x5c) & 0x4000u) == 0) {
        return 0;
    }

    r11 = rd32(r12 + 0x28);
    if (r11 == 0) {
        return 0;
    }

    a.r[0] = r13;
    a.r[1] = 0x7000000Au;
    a.r[2] = 0x70000001u;
    a.r[3] = 0;
    tc_call(0x8c0779b4u, &a);

    a.r[0] = r13;
    a.r[1] = 0x70000001u;
    a.r[2] = 2;
    a.r[3] = 0;
    tc_call(0x8c0771d0u, &a);

    wr32(r12 + 0x1c, 0x70000006u);
    v = rd32(r12 + 0x14);
    wr32(r12 + 0x14, (v & 0xFFFFFFDEu) | 0x10u);

    wr32(r13 + 0x5c, rd32(r13 + 0x5c) & 0xFFFFBFFFu);
    wr32(r13 + 0x5c, rd32(r13 + 0x5c) | 0x200u);

    t = rd32(r13 + 0x5c);
    v = (rd32(r12 + 0x14) & 0x00020000u) | t;
    wr32(0x8cffdfecu, v);

    wr32(r12 + 0x14, rd32(r12 + 0x14) & 0xFFFDFFFFu);
    wr32(r13 + 0x5c, rd32(r13 + 0x5c) & 0xFFFFFFD7u);

    f4 = rdf32(r11);
    f5 = rdf32(r11 + 4);
    a.r[0] = r13;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = f4;
    a.fr[1] = f5;
    tc_call(0x8c07c964u, &a);

    a.r[0] = r13;
    a.r[1] = rd32(r11 + 0x10);
    a.r[2] = rd32(r11 + 0x14);
    a.r[3] = 1;
    a.fr[0] = 0.0f; a.fr[1] = 0.0f;
    tc_call(0x8c07ca3cu, &a);

    v = rd32(0x8cffdfecu);
    wr32(r13 + 0x5c, v);

    a.r[0] = r11;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f; a.fr[1] = 0.0f;
    tc_call(0x8c04f102u, &a);

    a.r[0] = r13;
    a.r[1] = 0x70000005u;
    a.r[2] = 1;
    a.r[3] = 0;
    tc_call(0x8c07cf76u, &a);

    wr32(0x8c1128ccu, 1);
    return 1;
}
