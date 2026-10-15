#include "tc_rt.h"

static void call_0553fc(u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0u, 0u } };
    (void)tc_call(0x8c0553fcu, &args);
}

static void call_054958(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = { { r4, r5, r6, 0u } };
    (void)tc_call(0x8c054958u, &args);
}

void fn_8c03e95c(s32 param_1, u32 param_2)
{
    u32 a = (u32)param_1;
    u32 b = param_2;

    call_0553fc(0x8c0fc4dcu, b);
    call_054958(a, a + 0x0cu, b);
    call_054958(a + 0x0cu, a + 0x18u, b);
    call_054958(a + 0x18u, a + 0x24u, b);
    call_054958(a + 0x24u, a, b);
    call_054958(a + 0x30u, a + 0x3cu, b);
    call_054958(a + 0x3cu, a + 0x48u, b);
    call_054958(a + 0x48u, a + 0x54u, b);
    call_054958(a + 0x54u, a + 0x30u, b);
    call_054958(a, a + 0x30u, b);
    call_054958(a + 0x0cu, a + 0x3cu, b);
    call_054958(a + 0x18u, a + 0x48u, b);
    call_054958(a + 0x24u, a + 0x54u, b);
}
