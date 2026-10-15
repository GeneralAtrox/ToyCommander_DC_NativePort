#include "tc_rt.h"

/* Call a void-result callee with integer argument registers r4, r5, r6. */
static void call_i(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    (void)tc_call(target, &a);
}

/* Call a float-result callee with one float argument in fr4. */
static f32 call_f(u32 target, f32 x)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    a.fr[0] = x;
    return tc_callf(target, &a);
}

void fn_8c073e28(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    const u32 sp_entry = 0x8cffe000u;     /* r15 at entry */
    const u32 fb = sp_entry - 152u;       /* r15 after the prologue (4 pushes + 136 bytes) */
    const u32 gaddr = 0x8c0a77f4u;        /* global float, literal at 8c073fc0 */
    const u32 p = fb + 100u;              /* r4 of the 8c058360 call blocks */
    f32 k = 0.5f;                         /* float literal at 0x8c073fd0 (mova) */
    u32 r1;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* prologue pushes: r13, r12, r11 (PR not reachable through the runtime API) */
    wr32(sp_entry - 4u, sh4_r(13));
    wr32(sp_entry - 8u, sh4_r(12));
    wr32(sp_entry - 12u, sh4_r(11));

    /* 8c073e3c..8c073e64 */
    fr3 = 1.0f;
    wrf32(fb + 132u, param_fr4);
    fr3 = fr3 + fr3;
    wrf32(fb + 128u, param_fr5);
    wrf32(fb + 124u, param_fr6);
    wrf32(fb + 120u, param_fr7);
    wrf32(fb + 116u, param_fr8);
    fr2 = rdf32(gaddr);
    fr2 = fr2 * fr3;
    wrf32(fb + 16u, fr2);

    /* tst r2,r1 with r2 = 0xc0000000: bt/s taken when no bits set */
    r1 = rd32(fb + 116u);
    if ((r1 & 0xc0000000u) == 0u) {
        /* 8c073e72: if (m132 > m124) call 8c04f6fa(fb+132, fb+124) */
        fr3 = rdf32(fb + 124u);
        fr2 = rdf32(fb + 132u);
        if (fr2 > fr3) {
            call_i(0x8c04f6fau, fb + 132u, fb + 124u, 0u);
        }

        /* 8c073e8a: if (m128 > m120) call 8c04f6fa(fb+128, fb+120) */
        fr3 = rdf32(fb + 120u);
        fr2 = rdf32(fb + 128u);
        if (fr2 > fr3) {
            call_i(0x8c04f6fau, fb + 128u, fb + 120u, 0u);
        }

        /* 8c073ea2..8c073ed2: m += G for the four slots */
        fr3 = rdf32(gaddr);
        fr2 = rdf32(fb + 132u);
        fr2 = fr2 + fr3;
        wrf32(fb + 132u, fr2);
        fr3 = rdf32(gaddr);
        fr1 = rdf32(fb + 128u);
        fr1 = fr1 + fr3;
        wrf32(fb + 128u, fr1);
        fr3 = rdf32(gaddr);
        fr0 = rdf32(fb + 124u);
        fr0 = fr0 + fr3;
        wrf32(fb + 124u, fr0);
        fr3 = rdf32(gaddr);
        fr2 = rdf32(fb + 120u);
        fr2 = fr2 + fr3;
        wrf32(fb + 120u, fr2);

        /* 8c073ed4..8c073f14: four calls to 8c068140(m + K) */
        fr3 = k;
        fr4 = rdf32(fb + 132u);
        fr4 = fr4 + fr3;
        fr0 = call_f(0x8c068140u, fr4);
        wrf32(fb + 132u, fr0);

        fr3 = k;
        fr4 = rdf32(fb + 128u);
        fr4 = fr4 + fr3;
        fr0 = call_f(0x8c068140u, fr4);
        wrf32(fb + 128u, fr0);

        fr3 = k;
        fr4 = rdf32(fb + 124u);
        fr4 = fr4 + fr3;
        fr0 = call_f(0x8c068140u, fr4);
        wrf32(fb + 124u, fr0);

        fr3 = k;
        fr4 = rdf32(fb + 120u);
        fr4 = fr4 + fr3;
        fr0 = call_f(0x8c068140u, fr4);
        wrf32(fb + 120u, fr0);

        /* 8c073f16..8c073f4e: slot differences and copies into the argument block */
        fr3 = rdf32(fb + 16u);
        fr2 = rdf32(fb + 132u);
        fr2 = fr2 - fr3;
        wrf32(fb + 0u, fr2);
        fr1 = rdf32(fb + 128u);
        fr1 = fr1 - fr3;
        wrf32(fb + 4u, fr1);
        fr3 = rdf32(fb + 16u);
        fr1 = rdf32(fb + 124u);
        fr1 = fr1 - fr3;
        wrf32(fb + 8u, fr1);
        fr2 = rdf32(fb + 120u);
        fr2 = fr2 - fr3;
        wrf32(fb + 12u, fr2);
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 28u, fr3);

        /* 8c073f50..8c073f72: argument block at p, call 8c058360(p, r13, 0xe0000000) */
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 0u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 4u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 28u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c073f76..8c073fb2 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 40u, fr3);
        fr3 = rdf32(fb + 128u);
        wrf32(fb + 64u, fr3);
        fr3 = rdf32(fb + 132u);
        wrf32(fb + 68u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 68u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 64u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 40u);
        wrf32(p + 12u, fr3);
        /* 8c073fdc */
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c073fe0..8c074016 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 76u, fr3);
        fr3 = rdf32(fb + 124u);
        wrf32(fb + 80u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 80u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 4u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 76u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c07401a..8c074050 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 84u, fr3);
        fr3 = rdf32(fb + 128u);
        wrf32(fb + 72u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 8u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 72u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 84u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c074054..8c074092 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 36u, fr3);
        fr3 = rdf32(fb + 120u);
        wrf32(fb + 60u, fr3);
        fr3 = rdf32(fb + 124u);
        wrf32(fb + 96u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 96u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 60u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 36u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c074096..8c0740c4 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 20u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 8u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 12u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 20u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c0740c8..8c0740fc */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 32u, fr3);
        fr3 = rdf32(fb + 120u);
        wrf32(fb + 44u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 0u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 44u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 32u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c074100..8c074136 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 92u, fr3);
        fr3 = rdf32(fb + 132u);
        wrf32(fb + 88u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 88u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 12u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 92u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c07413a..8c074166 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 24u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 0u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 4u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 24u);
        wrf32(p + 12u, fr3);
        call_i(0x8c058360u, p, param_r4, 0xe0000000u);

        /* 8c07416a..8c0741a4 */
        fr3 = rdf32(fb + 116u);
        wrf32(fb + 56u, fr3);
        fr3 = rdf32(fb + 128u);
        wrf32(fb + 52u, fr3);
        fr3 = rdf32(fb + 132u);
        wrf32(fb + 48u, fr3);
        fr3 = 0.0f;
        wrf32(p + 0u, fr3);
        fr2 = rdf32(fb + 48u);
        wrf32(p + 4u, fr2);
        fr3 = rdf32(fb + 52u);
        wrf32(p + 8u, fr3);
        fr3 = rdf32(fb + 56u);
        wrf32(p + 12u, fr3);
        /* 8c0741ac: r6 = 0xf0000000 */
        call_i(0x8c058360u, p, param_r4, 0xf0000000u);
    }

    /* 8c0741b4: epilogue (restores registers and PR; no memory writes) */
}
