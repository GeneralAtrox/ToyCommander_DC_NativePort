#include "tc_rt.h"

void fn_8c061ae0(void)
{
    TcArgs args = {0};
    int i;

    sh4_frchg();
    sh4_set_fr(10, sh4_fr(4));
    sh4_set_fr(5, sh4_fr(4));
    sh4_set_fr(0, sh4_fr(4));
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    /* delay slot of the bra below */
    sh4_set_fr(4, 0.0f);

    for (i = 0; i < 8; i++) {
        args.fr[i] = sh4_fr(4 + i);
    }

    /* bra 0x8c0613b8: tail call, the result is discarded (void) */
    tc_call(0x8c0613b8u, &args);
}
