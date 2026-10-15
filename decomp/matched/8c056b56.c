#include "tc_rt.h"

void fn_8c056b56(s32 param_1)
{
    u32 r4;
    u32 r3;
    u32 r2;
    f32 fr2;
    f32 fr3;

    /* mov.l @r6,r4 ; mov.l @r4,r4 */
    r4 = rd32(rd32(0x8c0a77f0u));

    /* tst/bt chain on the bits of r4; each arm loads a float constant into fr3 and sets r4 */
    if ((r4 & 0x00400000u) != 0) {
        fr3 = rdf32(0x8c056c20u);
        r4 = 4;
    } else if ((r4 & 0x00200000u) != 0) {
        fr3 = rdf32(0x8c056c28u);
        r4 = 3;
    } else if ((r4 & 0x00100000u) != 0) {
        fr3 = rdf32(0x8c056c30u);
        r4 = 2;
    } else if ((r4 & 0x00080000u) != 0) {
        fr3 = rdf32(0x8c056c38u);
        r4 = 1;
    } else {
        fr3 = rdf32(0x8c056c3c);
        r4 = 0;
    }

    /* fmov.s fr3,@r5 with r5 = 0x8c0fce18 */
    wrf32(0x8c0fce18u, fr3);

    /* mov.l r4,@(0x4,r7) with r7 = param_1 */
    wr32((u32)param_1 + 4u, r4);

    /* mov.l @r6,r3 ; fmov.s @r5,fr2 ; mov.l @(0xc,r3),r2 */
    r3 = rd32(0x8c0a77f0u);
    fr2 = rdf32(0x8c0fce18u);
    r2 = rd32(r3 + 12u);

    /* lds r2,FPUL ; float FPUL,fr3 ; fdiv fr3,fr2 ; fmov.s fr2,@r3 (r3 = 0x8c0fce1c) */
    fr3 = (f32)(s32)r2;
    fr2 = fr2 / fr3;
    wrf32(0x8c0fce1cu, fr2);
}
