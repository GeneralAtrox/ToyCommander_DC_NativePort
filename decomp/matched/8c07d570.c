#include "tc_rt.h"

u32 fn_8c07d570(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 r12;
    u32 r11;
    u32 r4;
    u32 v;
    f32 c;
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    TcArgs a3 = {0};
    TcArgs a4 = {0};
    TcArgs a5 = {0};
    TcArgs a6 = {0};
    TcArgs a7 = {0};

    if (r13 == 0u) {
        return 0;
    }
    a1.r[0] = r13;
    a1.r[1] = 0x70000006u;
    r12 = tc_call(0x8c077098u, &a1);
    if (r12 == 0u) {
        return 0;
    }
    if ((rd32(r13 + 0x5cu) & 0x200u) == 0u) {
        return 0;
    }
    a2.r[0] = 0x18u;
    r4 = tc_call(0x8c04f0ccu, &a2);
    if (r4 != 0u) {
        wrf32(r4 + 0x0u, rdf32(r13 + 0x3cu));
        wrf32(r4 + 0x4u, rdf32(r13 + 0x40u));
        wrf32(r4 + 0x8u, rdf32(r13 + 0x44u));
        wrf32(r4 + 0xcu, rdf32(r13 + 0x48u));
        wr32(r4 + 0x10u, rd32(r13 + 0x24u));
        wr32(r4 + 0x14u, rd32(r13 + 0x28u));
        wr32(r12 + 0x28u, r4);
    }

    wr32(r12 + 0x1cu, 0x70000007u);
    v = rd32(r12 + 0x14u) & 0xffffffeeu;
    wr32(r12 + 0x14u, v | 0x20u);
    wr32(r13 + 0x5cu, rd32(r13 + 0x5cu) & 0xfffffdffu);
    r11 = rd32(r13 + 0x5cu) | 0x4000u;
    wr32(r13 + 0x5cu, r11);
    v = rd32(r12 + 0x14u) | (r11 & 0x00020000u);
    wr32(r12 + 0x14u, v);
    r11 = r11 & 0xfffdffffu;
    wr32(r13 + 0x5cu, rd32(r13 + 0x5cu) & 0xffffffd7u);

    a3.r[0] = r13;
    a3.r[1] = rd32(r13 + 0x34u);
    a3.r[2] = rd32(r13 + 0x38u);
    a3.r[3] = 1u;
    (void)tc_call(0x8c07ca3cu, &a3);

    c = rdf32(0x8c07d670u);
    a4.r[0] = r13;
    a4.fr[0] = c;
    a4.fr[1] = c;
    (void)tc_call(0x8c07c964u, &a4);

    wr32(r13 + 0x5cu, r11);
    a5.r[0] = r13;
    a5.r[1] = 0x70000001u;
    a5.r[2] = 2u;
    (void)tc_call(0x8c0771b2u, &a5);

    a6.r[0] = r13;
    a6.r[1] = 0x70000001u;
    a6.r[2] = 0x7000000au;
    (void)tc_call(0x8c0779b4u, &a6);

    a7.r[0] = r13;
    a7.r[1] = 0x70000005u;
    a7.r[2] = 0u;
    (void)tc_call(0x8c07cf76u, &a7);

    wr32(0x8c1128ccu, 1u);
    return 1;
}
