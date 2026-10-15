#include "tc_rt.h"

void fn_8c075258(u32 param_1)
{
    TcArgs a;

    wr32(0x8c0a76ecu, param_1);
    wr32(0x8c1127e8u, 0x03f3ffffu);
    wr32(0x8c1127ecu, 0u);
    wr32(0x8c1127f0u, 0u);
    wr32(0x8c1127f4u, 0u);
    wr32(0x8c1127f8u, 0u);
    wr32(0x8c1127fcu, 7u);
    wr32(0x8c112800u, 0u);
    wr32(0x8c112804u, 0u);
    wr32(0x8c112808u, 1u);
    wr32(0x8c11280cu, 0u);
    wr32(0x8c112810u, 0u);
    wr32(0x8c112814u, 8u);
    wr32(0x8c112818u, 6u);
    wr32(0x8c11281cu, 0u);
    wr32(0x8c112820u, 0u);
    wr32(0x8c112824u, 2u);
    wr32(0x8c112828u, 0u);
    wr32(0x8c11282cu, 0u);
    wr32(0x8c112830u, 0u);
    wr32(0x8c112834u, 0u);
    wr32(0x8c112838u, 0u);
    wr32(0x8c11283cu, 0u);
    wr32(0x8c112840u, 0u);
    wr32(0x8c112844u, 4u);
    wr32(0x8c112848u, 3u);
    wr32(0x8c11284cu, 0u);
    wr32(0x8c112850u, 0u);
    wr32(0x8c112854u, 0u);
    wrf32(0x8c112858u, 1.0f);
    wrf32(0x8c11285cu, 1.0f);
    wrf32(0x8c112860u, 1.0f);
    wrf32(0x8c112864u, 1.0f);
    wrf32(0x8c112868u, 1.0f);
    wrf32(0x8c11286cu, 0.0f);
    wrf32(0x8c112870u, 0.0f);
    wrf32(0x8c112874u, 0.0f);
    wr32(0x8c112888u, 0u);
    wr32(0x8c11289cu, 0u);
    wr32(0x8c1128a0u, 0u);
    wr32(0x8c1128a4u, 0u);

    a.r[0] = 0x8c1127e8u;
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
    (void)tc_call(0x8c08cdecu, &a);

    a.r[0] = 0x8c1127e8u;
    (void)tc_call(0x8c0898d8u, &a);

    wr32(0x8c0ad63cu, param_1);
    wr32(0x8c0ad65cu, param_1);
    wr32(0x8c0ad67cu, param_1);

    a.r[0] = 0x8c0ad684u;
    a.r[1] = 0u;
    a.r[2] = 0x20u;
    a.r[3] = 0u;
    (void)tc_call(0x8c089a04u, &a);
    return;
}
