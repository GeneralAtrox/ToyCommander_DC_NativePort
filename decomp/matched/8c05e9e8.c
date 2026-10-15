#include "tc_rt.h"

u32 fn_8c05e9e8(s32 param_1, u32 param_2, u32 param_3)
{
    /* Frame base: the original's r15 after its prologue. */
    u32 sp = 0x8cffdf6cu;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 iVar2;
    u32 iVar3;
    u32 r0;
    f32 fr2;
    f32 fr3;

    wr32(sp, param_2);
    iVar2 = rd32(param_2);
    iVar3 = rd32(param_3);

    args.r[0] = sp + 0x10u;
    args.r[1] = iVar2 + 4u;
    args.r[2] = param_2 + 4u;
    (void)tc_call(0x8c05d566u, &args);

    args.r[0] = sp + 4u;
    args.r[1] = iVar3 + 4u;
    args.r[2] = param_3 + 4u;
    (void)tc_call(0x8c05d566u, &args);

    args.r[0] = sp + 0x10u;
    args.r[1] = sp + 4u;
    args.fr[0] = rdf32(iVar2 + 0x10u);
    args.fr[1] = rdf32(iVar3 + 0x10u);
    r0 = tc_call(0x8c07eadc, &args);
    if (r0 == 0u) {
        return 0u;
    }

    args.r[0] = sp + 0x1cu;
    args.r[1] = iVar3 + 0x14u;
    args.r[2] = param_3 + 4u;
    (void)tc_call(0x8c05d7b8u, &args);

    args.r[0] = (u32)param_1;
    args.r[1] = sp + 0x10u;
    args.r[2] = sp + 0x1cu;
    args.r[3] = iVar3 + 0x74u;
    args.fr[0] = rdf32(iVar2 + 0x10u);
    (void)tc_call(0x8c07eb14u, &args);

    fr3 = rdf32(0x8c05eb84u);
    fr2 = rdf32((u32)param_1 + 0x18u);
    if (fr3 > fr2) {
        return 0u;
    }
    fr3 = rdf32((u32)param_1 + 0x18u);
    fr3 = -fr3;
    wrf32((u32)param_1 + 0x18u, fr3);
    return 1u;
}
