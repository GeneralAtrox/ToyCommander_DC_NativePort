#include "tc_rt.h"

void fn_8c061e54(void)
{
    TcArgs args = {{0}};

    /* fmov.s fr12..fr15,@-r15 (r15 = 0x8cffe000 at entry) */
    wrf32(0x8cffdffc, sh4_fr(12));
    wrf32(0x8cffdff8, sh4_fr(13));
    wrf32(0x8cffdff4, sh4_fr(14));
    wrf32(0x8cffdff0, sh4_fr(15));

    /* bsr 0x8c061520 with frchg in its delay slot: frchg runs before the call */
    sh4_frchg();
    tc_call(0x8c061520, &args);

    /* asm lines 10-24 */
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);

    /* asm lines 25-39 */
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);

    sh4_frchg();

    /* fmov.s @r15+,fr15 / fr14 / fr13, and fr12 in the jmp delay slot */
    sh4_set_fr(15, rdf32(0x8cffdff0));
    sh4_set_fr(14, rdf32(0x8cffdff4));
    sh4_set_fr(13, rdf32(0x8cffdff8));
    sh4_set_fr(12, rdf32(0x8cffdffc));

    /* jmp @r2, r2 = PR at entry: the return to the caller */
}
