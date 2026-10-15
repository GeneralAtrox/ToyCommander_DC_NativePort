#include "tc_rt.h"

static u32 call_noargs(u32 target)
{
    TcArgs args = {0};
    return tc_call(target, &args);
}

u32 fn_8c027104(void)
{
    /* sts.l PR,@-r15: PR is the caller's return address, not reachable through tc_rt.h. */
    wr32(0x8cffdffc, 0);

    call_noargs(0x8c049820);
    call_noargs(0x8c049f90);
    call_noargs(0x8c066f00);
    call_noargs(0x8c0102fa);

    /* lds.l @r15+,PR and rts: r0 = 1 from the delay slot. */
    return 1;
}
