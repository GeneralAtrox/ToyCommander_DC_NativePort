#include "tc_rt.h"

void fn_8c022cb4(u32 param_2)
{
    u32 count;
    u32 p;
    u32 neg1;
    f32 fr3;
    f32 fr4;
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    count = rd32(0x8c0a5a8cu);
    if ((s32)count >= 16) {
        return;
    }
    p = 0x8c0c7fccu + count * 0x3cu;

    args.r[0] = p;
    args.r[1] = param_2;
    if (tc_call(0x8c022634u, &args) == 0) {
        return;
    }

    fr4 = 0.0f;
    fr3 = rdf32(0x8c022dc4u);
    wrf32(p + 0x1cu, fr3);
    fr3 = rdf32(0x8c022dc8u);
    wrf32(p + 0x20u, fr3);
    wrf32(p + 0x14u, fr4);
    wrf32(p + 0x18u, fr4);
    fr3 = rdf32(0x8c022dccu);
    wrf32(p + 0x24u, fr3);
    fr3 = 1.0f;
    wrf32(p + 0x28u, fr3);
    neg1 = 0xffffffffu;
    wr32(p + 0x2cu, neg1);
    wr32(p + 0x34u, neg1);
    wr32(p + 0x30u, 0u);
    wr32(p + 0x38u, 0u);
    wr32(0x8c0a5aa8u, 0u);
    wr32(0x8c0a5aa4u, 0u);
    wr32(0x8c0a5a8cu, rd32(0x8c0a5a8cu) + 1u);
}
