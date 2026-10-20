#include "tc_rt.h"

/* One pass of the original's FPU shuffle block (8c061e62..8c061e7e, and again at 8c061e80..8c061e9c).
 * Runs with FPSCR.FR = 1, so fr* names the bank that the original addresses through fr* there. */
static void fpu_block(void)
{
    sh4_set_fr(11, sh4_fr(6));   /* fmov fr6,fr11 */
    sh4_set_fr(7, sh4_fr(2));    /* fmov fr2,fr7 */
    sh4_set_fr(3, sh4_fr(1));    /* fmov fr1,fr3 */
    sh4_set_fr(6, sh4_fr(9));    /* fmov fr9,fr6 */
    sh4_set_fr(2, sh4_fr(8));    /* fmov fr8,fr2 */
    sh4_set_fr(1, sh4_fr(4));    /* fmov fr4,fr1 */
    sh4_set_fr(9, sh4_fr(11));   /* fmov fr11,fr9 */
    sh4_set_fr(8, sh4_fr(7));    /* fmov fr7,fr8 */
    sh4_set_fr(4, sh4_fr(3));    /* fmov fr3,fr4 */
    sh4_set_fr(11, 0.0f);        /* fldi0 fr11 */
    sh4_set_fr(7, 0.0f);         /* fldi0 fr7 */
    sh4_set_fr(3, 0.0f);         /* fldi0 fr3 */
    sh4_ftrv_fv(0);              /* ftrv xmtrx,fv0 */
    sh4_ftrv_fv(4);              /* ftrv xmtrx,fv4 */
    sh4_ftrv_fv(8);              /* ftrv xmtrx,fv8 */
}

void fn_8c061e60(u32 param_r2)
{
    TcArgs args = {0};
    s32 i;

    sh4_frchg();
    fpu_block();
    fpu_block();
    sh4_frchg();

    /* fmov.s @r15+,fr15 / fr14 / fr13 / fr12 with r15 = 0x8cffe000 at entry */
    sh4_set_fr(15, rdf32(0x8cffe000u));
    sh4_set_fr(14, rdf32(0x8cffe004u));
    sh4_set_fr(13, rdf32(0x8cffe008u));
    sh4_set_fr(12, rdf32(0x8cffe00cu));

    /* jmp @r2: tail call to r2; the callee sees fr4..fr11 as they are now */
    for (i = 0; i < 8; i++) {
        args.fr[i] = sh4_fr(i + 4);
    }
    tc_call(param_r2, &args);
}
