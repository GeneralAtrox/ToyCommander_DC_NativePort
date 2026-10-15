#include "tc_rt.h"

static void call_8c0553fc(u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    (void)tc_call(0x8c0553fc, &a);
}

static void call_8c051190(u32 buf, f32 fr4, f32 fr5)
{
    TcArgs a = {0};
    a.r[0] = buf;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = rdf32(0x8c051e48);
    (void)tc_call(0x8c051190, &a);
}

static void call_8c058360(u32 buf, u32 r5, u32 r6)
{
    TcArgs a = {0};
    a.r[0] = buf;
    a.r[1] = r5;
    a.r[2] = r6;
    (void)tc_call(0x8c058360, &a);
}

void fn_8c051d92(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 buf = 0x8cffdfe0u;

    call_8c0553fc(0x8c0fc51c);

    call_8c051190(buf, param_fr4, param_fr5);
    call_8c058360(buf, param_r4, 0xe0000000u);

    call_8c051190(buf, param_fr6, param_fr5);
    call_8c058360(buf, param_r4, 0xe0000000u);

    call_8c051190(buf, param_fr4, param_fr7);
    call_8c058360(buf, param_r4, 0xe0000000u);

    call_8c051190(buf, param_fr6, param_fr7);
    call_8c058360(buf, param_r4, 0xf0000000u);
}
