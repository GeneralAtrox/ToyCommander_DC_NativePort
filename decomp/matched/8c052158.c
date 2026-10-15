#include "tc_rt.h"

void fn_8c052158(s32 param_1, f32 param_fr4)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 fr2;
    f32 fr3;
    s32 ftrc_result;
    u32 r2;

    if (rd32(0x8c0a7788u) == 2u) {
        args.r[0] = (u32)param_1;
        args.fr[0] = param_fr4;
        (void)tc_call(0x8c075344u, &args);
    }
    if (rd32(0x8c0a7788u) == 2u) {
        fr3 = rdf32(0x8c0522bcu);
        fr2 = rdf32((u32)param_1 + 12u);
        fr2 = fr2 * fr3;
        ftrc_result = sh4_ftrc(fr2);
        r2 = (u32)ftrc_result;
        r2 = 0u - r2;
        r2 = 0xff0fu + r2;
        wr32((u32)param_1 + 16u, r2);
    }
}
