#include "tc_rt.h"

u32 fn_8c01cb98(f32 param_fr4, u32 param_r4)
{
    u32 r15 = 0x8cffe000u;
    TcArgs args = { { param_r4, 0u, 0u, 0u }, { param_fr4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };
    f32 fr0;
    f32 fr3;

    r15 = r15 - 4u;
    r15 = r15 - 4u;
    wrf32(r15, param_fr4);
    fr0 = tc_callf(0x8c01c0e8u, &args);
    fr3 = rdf32(r15);
    r15 = r15 + 4u;
    return (u32)(fr0 == fr3);
}
