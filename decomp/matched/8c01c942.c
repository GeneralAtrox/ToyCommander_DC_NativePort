#include "tc_rt.h"

void fn_8c01c942(void)
{
    TcArgs args;
    u32 i;

    for (i = 0; i < 4; i++) {
        args.r[i] = 0;
        args.rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = 0;
    }

    /* mov.l 0x8c01c9f8,r3 ; jmp @r3 : tail call to 0x8c024740 (return value discarded) */
    (void)tc_call(0x8c024740u, &args);
}
