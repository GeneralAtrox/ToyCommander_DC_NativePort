#include "tc_rt.h"

/* Control: when fr12 is not above the limit, fr15 keeps 1.0f; the original stores the bits 0xffffffff
 * (lds r1,FPUL; fsts FPUL,fr15). */
u64 fn_8c061f10(void)
{
    f32 fr12 = sh4_fr(12);
    f32 fr13 = sh4_fr(13);
    f32 fr14 = sh4_fr(14);
    f32 fr15 = 1.0f;
    f32 fr6;
    f32 fr7;
    u32 t = fr12 > rdf32(0x8c0fd5fcu);

    if (t) {
        fr15 = fr15 / fr12;
    }
    fr6 = rdf32(0x8c0fd604u) * fr14;
    fr7 = rdf32(0x8c0fd608u) * fr13;
    fr14 = rdf32(0x8c0fd5f0u) * fr12 - fr6;
    fr13 = rdf32(0x8c0fd5f4u) * fr12 - fr7;
    if (t) {
        fr14 = fr14 * fr15;
        fr13 = fr13 * fr15;
    }
    sh4_set_fr(13, fr13);
    sh4_set_fr(14, fr14);
    sh4_set_fr(15, fr15);
    return ((u64)0xffffffffu << 32) | t;
}
