#include "tc_rt.h"

void fn_8c0346f4(s32 param_2)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    u32 r13 = (u32)param_2;
    u32 r11 = rd32(r13 + 0x88u);
    u32 r12 = rd32(r11 + 0x108u);

    a.r[0] = r13 + 0x24u;
    a.r[1] = r12;
    a.r[2] = r13;
    tc_call(0x8c06315au, &a);

    if (rd32(0x8c0a76c8u) != 0) {
        f32 fr3 = rdf32(0x8c0a76ccu);
        a.r[0] = r13 + 0x24u;
        a.r[1] = r13 + 0x24u;
        a.fr[0] = 1.0f / fr3;
        tc_call(0x8c06263au, &a);
    }

    a.r[0] = r13 + 0x6cu;
    a.r[1] = r13 + 0x24u;
    a.r[2] = r13 + 0x78u;
    tc_call(0x8c062d38u, &a);

    a.r[0] = r11;
    a.r[1] = r13;
    a.r[2] = rd32(r12 + 0x114u);
    tc_call(0x8c0344a4u, &a);

    wr32(r12 + 0x110u, 0u);
}
