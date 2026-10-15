#include "tc_rt.h"

void fn_8c0670c0(void)
{
    /* sts.l PR,@-r15 / lds.l @r15+,PR save and restore of the return address
       are not modelled: the runtime exposes no r15 or PR. */
    TcArgs first = {{0}};
    TcArgs second = {{0}};

    first.r[0] = 0x8c066f14u;
    tc_call(0x8c0b0a08u, &first);

    second.r[0] = 0x8c067074u;
    tc_call(0x8c0b0a0eu, &second);
    return;
}
