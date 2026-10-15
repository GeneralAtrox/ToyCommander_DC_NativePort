#include "tc_rt.h"

u32 fn_8c010278(void)
{
    TcArgs args = { { 0x8c0c78a0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r2 = 0x8c0c763cu;
    u32 r3;

    /* sts.l PR,@-r15 is a stack save; r15 is not an input, so it is not modeled. */
    wr32(0x8c0c78a0u, r2);
    r3 = r2 + 0x1b0u;
    wr32(0x8c0c73d4u, r3);

    tc_call(0x8c03445cu, &args);
    tc_call(0x8c043310u, &args);
    tc_call(0x8c018e94u, &args);
    tc_call(0x8c010390u, &args);
    tc_call(0x8c04176cu, &args);
    tc_call(0x8c041c08u, &args);

    return 1;
}
