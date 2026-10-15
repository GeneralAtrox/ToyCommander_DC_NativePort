#include "tc_rt.h"

void fn_8c0615c0(void)
{
    TcArgs args = {0};

    sh4_fschg();                        /* 8c0615c0 fschg: SZ = 1 */
    sh4_set_fr(0, sh4_xf(12));          /* 8c0615c2 fmov fr13,fr0: fr0 = xf12, fr1 = xf13 */
    sh4_set_fr(1, sh4_xf(13));
    sh4_set_fr(2, sh4_xf(14));          /* 8c0615c4 fmov fr15,fr2: fr2 = xf14, fr3 = xf15 */
    sh4_set_fr(3, sh4_xf(15));
    sh4_fschg();                        /* 8c0615c6 fschg: SZ = 0 */
    sh4_set_fr(0, -sh4_fr(0));          /* 8c0615c8 fneg fr0 */
    /* 8c0615ca sts PR,r2 (return address is kept in r2 for the jmp at the end) */
    sh4_set_fr(1, -sh4_fr(1));          /* 8c0615ce fneg fr1, delay slot of bsr */
    (void)tc_call(0x8c0615a0u, &args);  /* 8c0615cc bsr 0x8c0615a0 */
    sh4_set_fr(2, -sh4_fr(2));          /* 8c0615d0 fneg fr2 */
    sh4_set_fr(3, 0.0f);                /* 8c0615d2 fldi0 fr3 */
    sh4_ftrv_fv(0);                     /* 8c0615d4 ftrv xmtrx,fv0 */
    sh4_fschg();                        /* 8c0615d6 fschg: SZ = 1 */
    sh4_set_xf(12, sh4_fr(0));          /* 8c0615d8 fmov fr0,fr13: xf12 = fr0, xf13 = fr1 */
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));          /* 8c0615da fmov fr2,fr15: xf14 = fr2, xf15 = fr3 */
    sh4_set_xf(15, sh4_fr(3));
    /* 8c0615dc jmp @r2, delay slot 8c0615de fschg: SZ = 0. r2 is the caller's return
       address, so the jump leaves this function: nothing more to do here. */
    sh4_fschg();
}
