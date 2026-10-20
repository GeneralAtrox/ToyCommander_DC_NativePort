#include "tc_rt.h"

void fn_8c0757c8(s32 param_2, u32 param_3)
{
    u32 r4;
    u32 r1;
    u32 base;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr11;

    /* r14 entry value; the original's stores are relative to it */
    base = sh4_r(14);
    /* mov.l 0x8c075808,r0 (= 0x8c0fc3b0); fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c0fc3b0u);
    /* add #0x4,r4 */
    r4 = (u32)param_2 + 4u;
    /* fmov.s @r5+,fr5 ... fmov.s @r5,fr11 (r5 = param_3) */
    fr5 = rdf32(param_3 + 0u);
    fr6 = rdf32(param_3 + 4u);
    fr7 = rdf32(param_3 + 8u);
    fr1 = rdf32(param_3 + 12u);
    fr2 = rdf32(param_3 + 16u);
    fr3 = rdf32(param_3 + 20u);
    fr10 = rdf32(param_3 + 24u);
    fr11 = rdf32(param_3 + 28u);
    /* mov.l @r4+,r1 ; fmov.s @r4+,fr8 ; fmov.s @r4,fr9 */
    r1 = rd32(r4);
    r4 += 4u;
    fr8 = rdf32(r4);
    r4 += 4u;
    fr9 = rdf32(r4);
    /* fr4 is never loaded by the original: it keeps its entry value */
    fr4 = sh4_fr(4);
    /* the loaded registers are the FPU state at this point (SZ=0, FR=0) */
    sh4_set_fr(0, fr0);
    sh4_set_fr(1, fr1);
    sh4_set_fr(2, fr2);
    sh4_set_fr(3, fr3);
    sh4_set_fr(5, fr5);
    sh4_set_fr(6, fr6);
    sh4_set_fr(7, fr7);
    sh4_set_fr(8, fr8);
    sh4_set_fr(9, fr9);
    sh4_set_fr(10, fr10);
    sh4_set_fr(11, fr11);
    /* fschg: SZ=1 from here, every fmov moves a register pair */
    sh4_fschg();
    /* add #0x40,r14 ; mov r14,r6 ; fmov.s fr6,@-r6 ; fmov.s fr4,@-r6 ;
       fmov.s fr2,@-r6 ; fmov.s fr0,@-r6 : r6 = base+0x40, then -8 per pair */
    wrf32(base + 0x38u, fr6);
    wrf32(base + 0x3Cu, fr7);
    wrf32(base + 0x30u, fr4);
    wrf32(base + 0x34u, fr5);
    wrf32(base + 0x28u, fr2);
    wrf32(base + 0x2Cu, fr3);
    wrf32(base + 0x20u, fr0);
    wrf32(base + 0x24u, fr1);
    /* add #-0x8,r6 ; fmov.s fr10,@-r6 ; fmov.s fr8,@-r6 */
    wrf32(base + 0x10u, fr10);
    wrf32(base + 0x14u, fr11);
    wrf32(base + 0x08u, fr8);
    wrf32(base + 0x0Cu, fr9);
    /* fschg: back to SZ=0 */
    sh4_fschg();
    /* mov.l r1,@-r6 ; mov.l r0,@-r6 (r0 = 0xe0000000) */
    wr32(base + 4u, r1);
    wr32(base + 0u, 0xe0000000u);
    /* rts ; pref @r6 with r6 = base sends the 32-byte slot base..base+0x1F. Its words 0x18 and 0x1C
       were never stored to: in the store-queue window they still hold the block sent 0x40 bytes
       earlier (base-0x40), so copy those two words from base-0x40 (word by word). */
    if ((base & 0xFC000000u) == 0xE0000000u) {
        wr32(base + 0x18u, rd32(base - 0x28u));
        wr32(base + 0x1Cu, rd32(base - 0x24u));
    }
    /* r14 holds the advanced pointer at exit */
    sh4_set_r(14, base + 0x40u);
}
