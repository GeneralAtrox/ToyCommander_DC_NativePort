#include "tc_rt.h"

void fn_8c07d068(void)
{
    TcArgs a = {{0}};

    /* mov.l 0x8c07d0e8,r3 ; jsr @r3 : call 8c06ed0c(0x8c1128d0, 0x8c1128b8) */
    a.r[0] = 0x8c1128d0u;
    a.r[1] = 0x8c1128b8u;
    (void)tc_call(0x8c06ed0cu, &a);

    /* jmp @r2 (tail call) : call 8c06ed0c(0x8c1128e0, 0x8c1128bc) */
    a.r[0] = 0x8c1128e0u;
    a.r[1] = 0x8c1128bcu;
    (void)tc_call(0x8c06ed0cu, &a);
    return;
}
