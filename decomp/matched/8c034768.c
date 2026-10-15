#include "tc_rt.h"

/* Calls 0x8c033eb0 with r4 = arg and fr4 = 0.0f, as fldi0 + add set them. */
static void call_8c033eb0(u32 arg)
{
    TcArgs args = { { arg, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    tc_call(0x8c033eb0u, &args);
}

void fn_8c034768(s32 param_1)
{
    u32 base = (u32)param_1;

    call_8c033eb0(base + 0x48u);
    call_8c033eb0(base + 0x54u);
    call_8c033eb0(base + 0x60u);
    call_8c033eb0(base + 0x78u);
    call_8c033eb0(base + 0x6cu);
}
