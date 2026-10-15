#include "tc_rt.h"

void fn_8c03591e(s32 param_r4)
{
    u32 self = (u32)param_r4;
    u32 obj = rd32(self + 0x108);
    u32 frame = 0x8cffdfc0u;
    u32 ret_u32;
    u32 i;
    f32 ret;
    f32 limit;
    f32 fr4;
    TcArgs a;

    if (rd32(obj + 0x114) != 0) {
        return;
    }

    a.r[0] = obj + 0xa8;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    ret = tc_callf(0x8c0612e4u, &a);

    limit = rdf32(0x8c0359f8u);
    if (limit > ret) {
        wrf32(obj + 0xa8, 0.0f);
        wrf32(obj + 0xb0, 0.0f);
        wrf32(obj + 0xac, 0.0f);
    }

    for (i = 0; i < 12; i++) {
        wr32(frame + 4 * i, rd32(obj + 4 * i));
    }

    a.r[0] = obj + 0x54;
    a.r[1] = obj;
    a.r[2] = 0;
    a.r[3] = 0;
    (void)tc_call(0x8c0633ccu, &a);

    a.r[0] = frame;
    a.r[1] = obj;
    a.r[2] = 0;
    a.r[3] = 0;
    ret_u32 = tc_call(0x8c06322cu, &a);
    if (ret_u32 == 0) {
        wr32(self + 0x68, rd32(self + 0x68) | 1u);
    }

    a.r[0] = obj + 0x78;
    a.r[1] = obj;
    a.r[2] = obj + 0x54;
    a.r[3] = 0;
    (void)tc_call(0x8c06315au, &a);

    fr4 = rdf32(0x8c035a00u);
    a.r[0] = obj + 0x78;
    a.r[1] = obj + 0x78;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    (void)tc_call(0x8c06263au, &a);

    a.r[0] = obj + 0xc0;
    a.r[1] = obj + 0x78;
    a.r[2] = obj + 0xcc;
    a.r[3] = 0;
    (void)tc_call(0x8c062d38u, &a);
}
