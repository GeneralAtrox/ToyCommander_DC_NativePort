#include "tc_rt.h"

/* Argument block for one call: r4..r6 as given, fr4..fr11 zero, and the words at @(0..28,r15) as they are now. */
static void set_args(TcArgs *a, u32 f, u32 r4, u32 r5, u32 r6)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(f + 4u * i);
    }
}

s32 fn_8c03ea14(u32 param_4, s32 param_5, u32 param_6)
{
    /* r15 = 0x8cffe000 at entry; 16 bytes of register saves, then the 164-byte frame. */
    u32 f = 0x8cffe000u - 16u - 164u;
    u32 p5 = (u32)param_5;
    u32 g = 0x8c0fd58cu;
    u32 blk;
    u32 x;
    u32 t0;
    u32 t1;
    TcArgs a;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    /* 8c03ea26..8c03ea28 */
    wr32(f + 0u, param_4);
    wr32(f + 4u, param_6);

    /* 8c03ea34, 8c03ea40, 8c03ea4c, 8c03ea5c */
    set_args(&a, f, f + 128u, g, p5 + 32u);
    (void)tc_call(0x8c062d38u, &a);
    set_args(&a, f, f + 140u, g, p5 + 44u);
    (void)tc_call(0x8c062d38u, &a);
    set_args(&a, f, f + 152u, g, p5 + 56u);
    (void)tc_call(0x8c062d38u, &a);
    set_args(&a, f, f + 128u, f + 128u, p5 + 68u);
    (void)tc_call(0x8c062696u, &a);

    /* 8c03ea60..8c03ea86 */
    x = rd32(f + 0u);
    fr7 = rdf32(p5 + 20u);
    fr9 = rdf32(x + 36u);
    fr6 = rdf32(p5 + 24u);
    fr8 = rdf32(x + 40u);
    fr4 = rdf32(p5 + 28u);
    fr5 = rdf32(x + 44u);
    fr9 = fr9 + fr7;
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    /* 8c03ea8a..8c03ea90 */
    wrf32(f + 16u, fr5);
    wrf32(f + 12u, fr8);
    wrf32(f + 8u, fr9);
    /* 8c03ea92 */
    set_args(&a, f, f + 20u, g, f + 8u);
    (void)tc_call(0x8c063198u, &a);

    /* 8c03ea96..8c03eab0 */
    fr9 = rdf32(f + 20u);
    fr6 = rdf32(f + 128u);
    fr8 = rdf32(f + 24u);
    fr7 = rdf32(f + 132u);
    fr5 = rdf32(f + 28u);
    fr4 = rdf32(f + 136u);
    fr9 = fr9 - fr6;
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(f + 28u, fr5);
    wrf32(f + 24u, fr8);
    wrf32(f + 20u, fr9);

    /* 8c03eac8..8c03eaec */
    fr8 = rdf32(f + 20u);
    fr7 = rdf32(f + 140u);
    fr9 = rdf32(f + 24u);
    fr5 = rdf32(f + 28u);
    fr6 = rdf32(f + 144u);
    fr4 = rdf32(f + 148u);
    fr8 = fr8 - fr7;
    fr9 = fr9 - fr6;
    fr5 = fr5 - fr4;
    wrf32(f + 28u, fr5);
    wrf32(f + 24u, fr9);
    wrf32(f + 20u, fr8);

    /* 8c03eaee..8c03eb12 */
    fr8 = rdf32(f + 20u);
    fr6 = rdf32(f + 152u);
    fr9 = rdf32(f + 24u);
    fr7 = rdf32(f + 156u);
    fr5 = rdf32(f + 28u);
    fr4 = rdf32(f + 160u);
    fr8 = fr8 - fr6;
    fr9 = fr9 - fr7;
    fr5 = fr5 - fr4;
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    wrf32(f + 28u, fr5);
    wrf32(f + 24u, fr9);
    wrf32(f + 20u, fr8);

    /* 8c03eb14..8c03eb1a: 8c06263a(f+128, f+128, fr4 = 2.0) */
    set_args(&a, f, f + 128u, f + 128u, f + 160u);
    a.fr[0] = fr4;
    (void)tc_callf(0x8c06263au, &a);

    /* 8c03eb1e..8c03eb42: copy three words from f+20..f+28 to blk = f+32 */
    blk = f + 32u;
    wr32(f + 0u, blk);
    t1 = rd32(f + 20u);
    t0 = rd32(f + 24u);
    wr32(blk + 0u, t1);
    wr32(blk + 4u, t0);
    t1 = rd32(f + 28u);
    wr32(blk + 8u, t1);

    /* 8c03eb44..8c03eb5c */
    fr6 = rdf32(f + 128u);
    fr8 = rdf32(blk + 0u);
    fr7 = rdf32(f + 132u);
    fr9 = rdf32(blk + 4u);
    fr8 = fr8 + fr6;
    fr4 = rdf32(f + 136u);
    fr5 = rdf32(blk + 8u);
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(f + 52u, fr5);
    wrf32(f + 48u, fr9);
    wrf32(blk + 12u, fr8);

    /* 8c03eb64..8c03eb8a */
    fr8 = rdf32(blk + 12u);
    fr7 = rdf32(f + 140u);
    fr9 = rdf32(f + 48u);
    fr6 = rdf32(f + 144u);
    fr8 = fr8 + fr7;
    fr5 = rdf32(f + 52u);
    fr4 = rdf32(f + 148u);
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(f + 64u, fr5);
    wrf32(f + 60u, fr9);
    wrf32(blk + 24u, fr8);

    /* 8c03eb8e..8c03ebb0 */
    fr8 = rdf32(blk + 24u);
    fr7 = rdf32(f + 128u);
    fr9 = rdf32(f + 60u);
    fr6 = rdf32(f + 132u);
    fr5 = rdf32(f + 64u);
    fr4 = rdf32(f + 136u);
    fr9 = fr9 - fr6;
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(f + 76u, fr5);
    wrf32(f + 72u, fr9);
    wrf32(f + 68u, fr8);

    /* 8c03ebb4..8c03ebc4 */
    fr7 = rdf32(f + 152u);
    fr9 = rdf32(blk + 0u);
    fr6 = rdf32(f + 156u);
    fr8 = rdf32(blk + 4u);
    fr4 = rdf32(f + 160u);
    fr5 = rdf32(blk + 8u);

    /* bra 0x8c03ebe8 (8c03ebe8..8c03ec0a) */
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    fr8 = fr8 + fr6;
    wrf32(f + 88u, fr5);
    wrf32(f + 84u, fr8);
    wrf32(f + 80u, fr9);

    fr9 = rdf32(f + 80u);
    fr7 = rdf32(f + 128u);
    fr8 = rdf32(f + 84u);
    fr6 = rdf32(f + 132u);
    fr9 = fr9 + fr7;
    fr5 = rdf32(f + 88u);
    fr4 = rdf32(f + 136u);
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(f + 100u, fr5);
    wrf32(f + 96u, fr8);
    wrf32(f + 92u, fr9);

    /* 8c03ec28..8c03ec4a */
    fr8 = rdf32(f + 92u);
    fr6 = rdf32(f + 140u);
    fr9 = rdf32(f + 96u);
    fr7 = rdf32(f + 144u);
    fr8 = fr8 + fr6;
    fr5 = rdf32(f + 100u);
    fr4 = rdf32(f + 148u);
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(f + 112u, fr5);
    wrf32(f + 108u, fr9);
    wrf32(f + 104u, fr8);

    /* 8c03ec4e..8c03ec6c */
    fr6 = rdf32(f + 128u);
    fr9 = rdf32(f + 104u);
    fr7 = rdf32(f + 132u);
    fr8 = rdf32(f + 108u);
    fr9 = fr9 - fr6;
    fr4 = rdf32(f + 136u);
    fr5 = rdf32(f + 112u);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(f + 124u, fr5);
    wrf32(f + 120u, fr8);
    wrf32(f + 116u, fr9);

    /* 8c03ec6e..8c03ec70: 8c05baac(blk, @(4,r15)) */
    t0 = rd32(f + 4u);
    set_args(&a, f, blk, t0, f + 136u);
    (void)tc_call(0x8c05baacu, &a);

    /* 8c03ec74: return r11 + 0x50, where r11 = param_5 + 4 */
    return (s32)(p5 + 0x50u);
}
