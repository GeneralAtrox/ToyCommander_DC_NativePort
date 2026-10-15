#include "tc_rt.h"

static u32 call_8c0b2db8(u32 r4v, s32 r5v)
{
    TcArgs a = { { r4v, (u32)r5v, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    return tc_call(0x8c0b2db8u, &a);
}

static void call_8c0b315c(u32 r4v, s32 r5v)
{
    TcArgs a = { { r4v, (u32)r5v, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c0b315cu, &a);
}

u32 fn_8c097114(u32 param_1, s32 param_2)
{
    u32 r4;
    u32 r0;
    u32 r14;

    if (param_2 != 0) {
        r4 = param_1;
        for (;;) {
            call_8c0b315c(r4, param_2);
            r0 = call_8c0b2db8(param_1, param_2);
            if (r0 == 1u) {
                break;
            }
            r4 = r0;
            if (r4 == 0u) {
                break;
            }
        }
        return 1u;
    }

    r0 = call_8c0b2db8(param_1, param_2);
    r14 = r0;
    call_8c0b315c(param_1, param_2);
    if (r14 == 1u || r14 == 0u) {
        return 1u;
    }
    return 0u;
}
