#include "tc_rt.h"

/* Call helpers. Each original call is made through tc_call / tc_callf with the argument registers
 * the original sets. */

static void call_0553fc(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c0553fcu, &a);
}

static void call_612f4(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c0612f4u, &a);
}

static void call_61f60(u32 r4, u32 r5)
{
    TcArgs a = { { r4, r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c061f60u, &a);
}

static void call_63198(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c063198u, &a);
}

static void call_630ae(u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c0630aeu, &a);
}

static void call_54adc(u32 r4, f32 f4, f32 f5, f32 f6, f32 f7)
{
    TcArgs a = { { r4, 0u, 0u, 0u }, { f4, f5, f6, f7, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c054adcu, &a);
}

static f32 call_683a0(f32 f4)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { f4, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    return tc_callf(0x8c0683a0u, &a);
}

/* The four-call block that follows the first 8c063198 call in each path (frame base sp = r15). */
static void tail_c(u32 sp)
{
    call_61f60(sp + 300u, sp + 272u);
    call_63198(sp + 272u, 0x8c0fd58cu, sp + 248u);
    call_61f60(sp + 284u, sp + 272u);
    call_54adc(0xffffffffu, rdf32(sp + 304u), rdf32(sp + 308u), rdf32(sp + 288u), rdf32(sp + 292u));
}

void fn_8c025e22(s32 param_r4, s32 param_r5)
{
    /* r15 at entry is 0x8cffe000; the 28-byte register save area and the 316-byte frame sit below it. */
    u32 sp = 0x8cffe000u - 28u - 316u;
    u32 pa = (u32)param_r4;  /* r13: parameter block */
    u32 pb = (u32)param_r5;  /* r12: second parameter, then the loop counter */
    u32 r4 = 0u;
    u32 r2 = 0u;
    u32 t0 = 0u;
    u32 t1 = 0u;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;

    call_0553fc(0x8c0fc4dcu, pb);

    r2 = rd32(pa + 0x30u);
    if ((r2 & 1u) == 0u) {
        goto LAB_8c025e9c;
    }

    /* Path 1: flags bit 0 set. */
    wr32(sp + 260u, rd32(pa + 0x24u));
    wr32(sp + 264u, rd32(pa + 0x28u));
    wr32(sp + 268u, rd32(pa + 0x2cu));
    fr4 = 0.0f;
    wrf32(sp + 248u, fr4);
    wrf32(sp + 256u, fr4);
    wrf32(sp + 252u, fr4);
    goto LAB_8c025fd6;

LAB_8c025e9c:
    r4 = rd32(pa + 0x30u);
    if ((r4 & 2u) != 0u) {
        goto LAB_8c025eae;
    }
    if ((r4 & 4u) != 0u) {
        goto LAB_8c025eae;
    }
    goto LAB_8c02603c;

LAB_8c025eae:
    /* Path 2 setup. */
    t0 = rd32(pa + 0x28u);
    t1 = rd32(pa + 0x24u);
    wr32(sp + 248u, t1);
    wr32(sp + 252u, t0);
    t1 = rd32(pa + 0x2cu);
    wr32(sp + 256u, t1);
    t1 = rd32(pa + 0x24u);
    t0 = rd32(pa + 0x28u);
    wr32(sp + 260u, t1);
    wr32(sp + 264u, t0);
    t1 = rd32(pa + 0x2cu);
    wr32(sp + 268u, t1);
    fr3 = rdf32(0x8c026034u);
    fr2 = rdf32(sp + 260u);
    fr2 = fr2 - fr3;
    wrf32(sp + 260u, fr2);
    fr2 = rdf32(sp + 248u);
    fr2 = fr2 + fr3;
    wrf32(sp + 248u, fr2);
    call_63198(sp + 272u, 0x8c0fd58cu, sp + 260u);
    tail_c(sp);

    /* Path 2 middle block. */
    t1 = rd32(pa + 0x24u);
    t0 = rd32(pa + 0x28u);
    wr32(sp + 248u, t1);
    wr32(sp + 252u, t0);
    t0 = rd32(pa + 0x2cu);
    wr32(sp + 256u, t0);
    t1 = rd32(pa + 0x24u);
    t0 = rd32(pa + 0x28u);
    wr32(sp + 260u, t1);
    wr32(sp + 264u, t0);
    t1 = rd32(pa + 0x2cu);
    wr32(sp + 268u, t1);
    fr3 = rdf32(0x8c026034u);
    fr2 = rdf32(sp + 268u);
    fr2 = fr2 - fr3;
    wrf32(sp + 268u, fr2);
    fr2 = rdf32(sp + 256u);
    fr2 = fr2 + fr3;
    wrf32(sp + 256u, fr2);
    call_63198(sp + 272u, 0x8c0fd58cu, sp + 260u);
    tail_c(sp);

    /* Path 2 last block. */
    t1 = rd32(pa + 0x24u);
    t0 = rd32(pa + 0x28u);
    wr32(sp + 248u, t1);
    wr32(sp + 252u, t0);
    t0 = rd32(pa + 0x2cu);
    wr32(sp + 256u, t0);
    t1 = rd32(pa + 0x24u);
    t0 = rd32(pa + 0x28u);
    wr32(sp + 260u, t1);
    wr32(sp + 264u, t0);
    t1 = rd32(pa + 0x2cu);
    wr32(sp + 268u, t1);
    fr3 = rdf32(0x8c026034u);
    fr2 = rdf32(sp + 264u);
    fr2 = fr2 - fr3;
    wrf32(sp + 264u, fr2);
    fr2 = rdf32(sp + 252u);
    fr2 = fr2 + fr3;
    wrf32(sp + 252u, fr2);

LAB_8c025fd6:
    call_63198(sp + 272u, 0x8c0fd58cu, sp + 260u);
    tail_c(sp);
    goto LAB_8c02655a;

LAB_8c02603c:
    if ((rd32(pa + 0x30u) & 8u) != 0u) {
        goto LAB_8c026046;
    }
    goto LAB_8c02655a;

LAB_8c026046:
    wr32(sp + 156u, rd32(pa + 0x18u));
    wr32(sp + 160u, rd32(pa + 0x1cu));
    wr32(sp + 164u, rd32(pa + 0x20u));
    wr32(sp + 224u, rd32(pa + 0x24u));
    wr32(sp + 228u, rd32(pa + 0x28u));
    wr32(sp + 232u, rd32(pa + 0x2cu));

    fr5 = rdf32(sp + 156u);
    fr7 = rdf32(pb + 0x6cu);
    fr6 = rdf32(sp + 160u);
    fr5 = fr5 * fr7;
    fr4 = rdf32(sp + 164u);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(sp + 116u, fr4);
    wrf32(sp + 112u, fr6);
    wrf32(sp + 108u, fr5);

    fr8 = rdf32(sp + 224u);
    fr7 = rdf32(sp + 108u);
    fr9 = rdf32(sp + 228u);
    fr6 = rdf32(sp + 112u);
    fr5 = rdf32(sp + 232u);
    fr8 = fr8 + fr7;
    fr4 = rdf32(sp + 116u);
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(sp + 220u, fr5);
    wrf32(sp + 216u, fr9);
    wrf32(sp + 212u, fr8);

    fr5 = rdf32(sp + 156u);
    fr7 = rdf32(pb + 0x68u);
    fr6 = rdf32(sp + 160u);
    fr4 = rdf32(sp + 164u);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    wrf32(sp + 116u, fr4);
    wrf32(sp + 112u, fr6);
    wrf32(sp + 108u, fr5);

    fr9 = rdf32(sp + 224u);
    fr7 = rdf32(sp + 108u);
    fr8 = rdf32(sp + 228u);
    fr6 = rdf32(sp + 112u);
    fr9 = fr9 + fr7;
    fr5 = rdf32(sp + 232u);
    fr4 = rdf32(sp + 116u);
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(sp + 208u, fr5);
    wrf32(sp + 204u, fr8);
    wrf32(sp + 200u, fr9);

    call_63198(sp + 108u, 0x8c0fd58cu, sp + 224u);
    call_61f60(sp + 184u, sp + 108u);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 212u);
    call_61f60(sp + 168u, sp + 108u);
    fr7 = rdf32(sp + 176u);
    fr6 = rdf32(sp + 172u);
    fr5 = rdf32(sp + 192u);
    fr4 = rdf32(sp + 188u);
    call_54adc(0xffffffffu, fr4, fr5, fr6, fr7);

    fr3 = 0.0f;
    fr4 = rdf32(sp + 164u);
    if (fr4 != fr3) {
        goto LAB_8c026152;
    }
    fr2 = rdf32(sp + 160u);
    fr1 = rdf32(sp + 156u);
    fr1 = fr1 + fr2;
    if (fr1 == fr3) {
        goto LAB_8c026190;
    }

LAB_8c026152:
    fr4 = -fr4;
    wrf32(sp + 136u, fr4);
    wrf32(sp + 132u, fr4);
    fr3 = rdf32(sp + 160u);
    fr2 = rdf32(sp + 156u);
    fr2 = fr2 + fr3;
    wrf32(sp + 140u, fr2);
    goto LAB_8c0261a8;

LAB_8c026190:
    fr3 = rdf32(sp + 160u);
    fr3 = -fr3;
    wrf32(sp + 132u, fr3);
    fr3 = rdf32(sp + 156u);
    wrf32(sp + 136u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 140u, fr3);

LAB_8c0261a8:
    call_612f4(sp + 132u, sp + 132u);
    r2 = rd32(pb + 0x70u);
    fr2 = rdf32(0x8c026358u);
    fr3 = (f32)(s32)r2;
    fr4 = fr3;
    fr4 = fr4 * fr2;
    fr0 = call_683a0(fr4);

    fr7 = rdf32(pb + 0x6cu);
    fr6 = rdf32(sp + 132u);
    fr5 = rdf32(sp + 136u);
    fr4 = rdf32(sp + 140u);
    fr7 = fr7 * fr0;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(sp + 152u, fr4);
    wrf32(sp + 148u, fr5);
    wrf32(sp + 144u, fr6);
    r2 = rd32(pb + 0x74u);
    fr2 = rdf32(0x8c026358u);
    fr3 = (f32)(s32)r2;
    fr4 = fr3;
    fr4 = fr4 * fr2;
    fr0 = call_683a0(fr4);

    fr7 = rdf32(pb + 0x68u);
    fr7 = fr7 * fr0;
    fr5 = rdf32(sp + 132u);
    fr6 = rdf32(sp + 136u);
    fr4 = rdf32(sp + 140u);
    fr5 = fr5 * fr7;
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(sp + 128u, fr4);
    wrf32(sp + 124u, fr6);
    wrf32(sp + 120u, fr5);
    r2 = rd32(pb + 0x74u);
    fr2 = rdf32(0x8c026358u);
    fr3 = (f32)(s32)r2;
    fr4 = fr3;
    fr4 = fr4 * fr2;
    fr0 = call_683a0(fr4);

    fr7 = rdf32(pb + 0x6cu);
    fr7 = fr7 * fr0;
    fr5 = rdf32(sp + 132u);
    fr6 = rdf32(sp + 136u);
    fr4 = rdf32(sp + 140u);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(sp + 140u, fr4);
    wrf32(sp + 136u, fr6);
    wrf32(sp + 132u, fr5);
    call_630ae(sp + 236u, sp + 156u, 0u);

    call_63198(sp + 108u, sp + 236u, sp + 144u);

    fr6 = rdf32(sp + 108u);
    fr8 = rdf32(sp + 212u);
    fr7 = rdf32(sp + 112u);
    fr9 = rdf32(sp + 216u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 220u);
    fr8 = fr8 + fr6;
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr9);
    wrf32(sp + 96u, fr8);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp + 80u, sp + 108u);

    call_63198(sp + 108u, sp + 236u, sp + 132u);

    fr6 = rdf32(sp + 108u);
    fr9 = rdf32(sp + 212u);
    fr7 = rdf32(sp + 112u);
    fr8 = rdf32(sp + 216u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 220u);
    fr9 = fr9 + fr6;
    fr8 = fr8 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr8);
    wrf32(sp + 96u, fr9);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp + 48u, sp + 108u);

    call_63198(sp + 108u, sp + 236u, sp + 120u);

    fr7 = rdf32(sp + 108u);
    fr9 = rdf32(sp + 200u);
    fr6 = rdf32(sp + 112u);
    fr8 = rdf32(sp + 204u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 208u);
    fr9 = fr9 + fr7;
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr8);
    wrf32(sp + 96u, fr9);

    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp + 16u, sp + 108u);
    pb = 1u;

LAB_8c026550:
    if ((s32)pb >= 21) {
        goto LAB_8c02655a;
    }

    call_630ae(sp + 236u, sp + 156u, pb * 3641u);
    call_63198(sp + 108u, sp + 236u, sp + 144u);

    fr7 = rdf32(sp + 108u);
    fr8 = rdf32(sp + 212u);
    fr6 = rdf32(sp + 112u);
    fr9 = rdf32(sp + 216u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 220u);
    fr8 = fr8 + fr7;
    fr9 = fr9 + fr6;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr9);
    wrf32(sp + 96u, fr8);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp + 64u, sp + 108u);

    call_63198(sp + 108u, sp + 236u, sp + 132u);

    fr6 = rdf32(sp + 108u);
    fr8 = rdf32(sp + 212u);
    fr7 = rdf32(sp + 112u);
    fr9 = rdf32(sp + 216u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 220u);
    fr8 = fr8 + fr6;
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr8);
    wrf32(sp + 96u, fr9);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp + 32u, sp + 108u);

    call_63198(sp + 108u, sp + 236u, sp + 120u);

    fr6 = rdf32(sp + 108u);
    fr8 = rdf32(sp + 200u);
    fr7 = rdf32(sp + 112u);
    fr9 = rdf32(sp + 204u);
    fr4 = rdf32(sp + 116u);
    fr5 = rdf32(sp + 208u);
    fr8 = fr8 + fr6;
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    wrf32(sp + 104u, fr5);
    wrf32(sp + 100u, fr9);
    wrf32(sp + 96u, fr8);
    call_63198(sp + 108u, 0x8c0fd58cu, sp + 96u);
    call_61f60(sp, sp + 108u);

    fr7 = rdf32(sp + 72u);
    fr6 = rdf32(sp + 68u);
    fr5 = rdf32(sp + 88u);
    fr4 = rdf32(sp + 84u);
    call_54adc(0xffffffffu, fr4, fr5, fr6, fr7);
    fr7 = rdf32(sp + 40u);
    fr6 = rdf32(sp + 36u);
    fr5 = rdf32(sp + 56u);
    fr4 = rdf32(sp + 52u);
    call_54adc(0xff7f7f7fu, fr4, fr5, fr6, fr7);
    fr7 = rdf32(sp + 8u);
    fr6 = rdf32(sp + 4u);
    fr5 = rdf32(sp + 24u);
    fr4 = rdf32(sp + 20u);
    call_54adc(0xffc8c8c8u, fr4, fr5, fr6, fr7);

    if ((pb & 1u) == 0u) {
        goto LAB_8c0264e0;
    }
    fr7 = rdf32(sp + 72u);
    fr6 = rdf32(sp + 68u);
    fr5 = rdf32(sp + 192u);
    fr4 = rdf32(sp + 188u);
    call_54adc(0xffffffffu, fr4, fr5, fr6, fr7);
    fr7 = rdf32(sp + 40u);
    fr6 = rdf32(sp + 36u);
    fr5 = rdf32(sp + 192u);
    fr4 = rdf32(sp + 188u);
    call_54adc(0xffffffffu, fr4, fr5, fr6, fr7);

LAB_8c0264e0:
    t1 = rd32(sp + 64u);
    t0 = rd32(sp + 68u);
    wr32(sp + 80u, t1);
    wr32(sp + 84u, t0);
    t0 = rd32(sp + 76u);
    t1 = rd32(sp + 72u);
    wr32(sp + 88u, t1);
    wr32(sp + 92u, t0);
    t1 = rd32(sp + 32u);
    t0 = rd32(sp + 36u);
    wr32(sp + 48u, t1);
    wr32(sp + 52u, t0);
    t0 = rd32(sp + 44u);
    t1 = rd32(sp + 40u);
    wr32(sp + 56u, t1);
    wr32(sp + 60u, t0);
    t1 = rd32(sp + 0u);
    t0 = rd32(sp + 4u);
    wr32(sp + 16u, t1);
    wr32(sp + 20u, t0);
    t1 = rd32(sp + 8u);
    t0 = rd32(sp + 12u);
    wr32(sp + 24u, t1);
    wr32(sp + 28u, t0);
    pb = pb + 1u;
    goto LAB_8c026550;

LAB_8c02655a:
    return;
}
