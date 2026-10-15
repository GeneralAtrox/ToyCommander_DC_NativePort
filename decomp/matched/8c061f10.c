#include "tc_rt.h"

/* FPSCR.DN: a denormal fcmp operand counts as a zero of the same sign. */
static f32 dn_flush(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0u) {
        v.u &= 0x80000000u;
    }
    return v.f;
}

/* Float from raw bits (lds r1,FPUL then fsts FPUL,FRn). */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.u = bits;
    return v.f;
}

u64 fn_8c061f10(void)
{
    f32 fr12 = sh4_fr(12);
    f32 fr13 = sh4_fr(13);
    f32 fr14 = sh4_fr(14);
    f32 fr15;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    u32 t;
    u32 r1;

    fr8 = rdf32(0x8c0fd5fc);
    /* fcmp/gt fr8,fr12: T = fr12 > fr8 */
    t = (dn_flush(fr12) > dn_flush(fr8)) ? 1u : 0u;
    /* fldi1 fr15 (delay slot, always executed) */
    fr15 = 1.0f;
    if (t != 0u) {
        /* fdiv fr12,fr15 */
        fr15 = fr15 / fr12;
    }

    fr6 = rdf32(0x8c0fd604);
    fr7 = rdf32(0x8c0fd608);
    fr6 = fr6 * fr14;
    fr7 = fr7 * fr13;
    fr14 = rdf32(0x8c0fd5f0);
    fr13 = rdf32(0x8c0fd5f4);
    fr14 = fr14 * fr12;
    r1 = 0xffffffffu;
    fr13 = fr13 * fr12;
    fr14 = fr14 - fr6;
    fr13 = fr13 - fr7;

    if (t != 0u) {
        fr14 = fr14 * fr15;
        fr13 = fr13 * fr15;
    } else {
        /* bf/s to 0x8c061f58: lds r1,FPUL; fsts FPUL,fr15 */
        fr15 = bits_to_f32(r1);
    }

    sh4_set_fr(13, fr13);
    sh4_set_fr(14, fr14);
    sh4_set_fr(15, fr15);
    /* r0 = movt (T), r1 = -1 */
    return ((u64)r1 << 32) | (u64)t;
}
