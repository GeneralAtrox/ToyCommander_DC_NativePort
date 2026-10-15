#include "tc_rt.h"

static TcArgs make_args(u32 r0, u32 r1, u32 r2, u32 r3)
{
    TcArgs t = { { r0, r1, r2, r3 },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return t;
}

void fn_8c073038(void)
{
    TcArgs args;
    u32 sp;
    f32 v;
    u32 ret;

    /* sts.l PR,@-r15 ; add #-0x10,r15 : r15 = 0x8cffe000 - 0x14 */
    sp = 0x8cffdfecu;

    if (rd32(0x8c110e18u) == 0u) {
        args = make_args(0x8c110e0cu, 0x10u, 5u, 0u);
        ret = tc_call(0x8c06ec10u, &args);
        if (ret == 0u) {
            return;
        }
    }

    v = rdf32(0x8c110dfcu);
    wrf32(sp + 0u, v);
    v = rdf32(0x8c110e00u);
    wrf32(sp + 4u, v);
    v = rdf32(0x8c110e04u);
    wrf32(sp + 8u, v);
    v = rdf32(0x8c110e08u);
    wrf32(sp + 12u, v);

    args = make_args(0x8c110e0cu, sp, 0u, 0u);
    (void)tc_call(0x8c06ec80u, &args);
}
