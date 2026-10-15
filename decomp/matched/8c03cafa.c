#include "tc_rt.h"

void fn_8c03cafa(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    u32 r4 = (u32)param_r4, r5 = 0, r6 = 0, r7 = 0;
    u32 r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    f32 fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    int t = 0;

    /* prologue: 6 saved registers (24 bytes), then 152 bytes of locals */
    r15 = 0x8cffe000u - 24u;
    r0 = 0xffffff68u;
    r15 = r15 + r0;
    r0 = 0x108u;
    r12 = r4;
    r13 = 0x100u;
    r11 = rd32(r0 + r12);
    r0 = 0x8c03cc14u;
    fr3 = rdf32(r0);
    r0 = 0x84u;
    r9 = r11;
    r9 = r9 + 0x54u;
    fr2 = rdf32(r0 + r9);
    r0 = 0x10u;
    fr2 = fr2 * fr3;
    wrf32(r0 + r15, fr2);
    r0 = 0x10cu;
    r4 = rd32(r0 + r12);
    r0 = r0 - 0x5cu;
    r3 = rd32(r0 + r4);
    t = (r3 == 0u);
    r10 = r11;
    if (t) goto LAB_8c03cb4e;

    /* LAB_8c03cb32 */
    r0 = 0x218u;
    r0 = rd32(r0 + r4);
    t = ((r0 & 1u) == 0u);
    if (t) goto LAB_8c03cb4e;

    /* LAB_8c03cb3a */
    r1 = 0x8c0a76c4u;
    r3 = 0x1f4u;
    r2 = rd32(r1);
    r0 = 0x21cu;
    r2 = r2 + r3;
    wr32(r0 + r4, r2);
    r0 = 0x64u;
    r2 = rd32(r0 + r12);
    r2 = r2 | r13;
    wr32(r0 + r12, r2);

LAB_8c03cb4e:
    r0 = 0x64u;
    r3 = rd32(r0 + r12);
    t = ((r13 & r3) == 0u);
    if (t) goto LAB_8c03cb6c;

    /* LAB_8c03cb56 */
    r3 = 0x8c0a76c4u;
    r0 = 0x21cu;
    r2 = rd32(r3);
    r1 = rd32(r0 + r4);
    t = (r2 > r1);
    if (!t) goto LAB_8c03cb6c;

    /* LAB_8c03cb62 */
    r0 = 0x64u;
    r3 = 0xfffffeffu;
    r2 = rd32(r0 + r12);
    r2 = r2 & r3;
    wr32(r0 + r12, r2);

LAB_8c03cb6c:
    r3 = 0x8c0612e4u;
    r4 = r9;
    r4 = r4 + 0x6cu;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        fr0 = tc_callf(r3, &a);
    }
    fr0 = sh4_fsqrt_rm(fr0);
    r0 = 4u;
    wrf32(r0 + r15, fr0);
    r0 = 0x8c03cc20u;
    fr4 = rdf32(r0);
    fr3 = fr0;
    t = (fr3 > fr4);
    if (!t) goto LAB_8c03cbc2;

    /* LAB_8c03cb84 */
    fr7 = fr4;
    fr7 = fr7 / fr3;
    r4 = r9;
    r4 = r4 + 0x6cu;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r9;
    r6 = r6 + 0x6cu;
    r2 = 0x8c063082u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    r5 = r5 + 8u;
    fr4 = rdf32(r4);
    r4 = r15;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    r5 = r9;
    wrf32(r6, fr5);
    r5 = r5 + 0x24u;
    r4 = r4 + 0x44u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r2, &a);
    }
    r5 = r15;
    r3 = 0x8c062d38u;
    r6 = r9;
    r4 = r9;
    r6 = r6 + 0x6cu;
    r5 = r5 + 0x44u;
    r4 = r4 + 0x78u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r3, &a);
    }

LAB_8c03cbc2:
    r2 = 0x8c062e1eu;
    r4 = r15;
    r5 = r10;
    r4 = r4 + 0x44u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r2, &a);
    }
    r0 = 0x64u;
    r3 = rd32(r0 + r12);
    t = ((r3 & r13) == 0u);
    if (t) goto LAB_8c03cc34;

    /* LAB_8c03cbd4 */
    r5 = r15;
    r5 = r5 + 0x74u;
    fr4 = 0.0f;
    r0 = 0x8c03cc30u;
    r4 = r5;
    fr6 = 0.0f;
    r4 = r4 + 8u;
    fr5 = 0.0f;
    wrf32(r4, fr6);
    r4 = r4 - 4u;
    wrf32(r4, fr5);
    wrf32(r5, fr4);
    fr4 = rdf32(r0);
    r0 = 0x144u;
    fr3 = rdf32(r0 + r11);
    fr3 = fr3 * fr4;
    wrf32(r0 + r11, fr3);
    r0 = r0 + 4u;
    fr2 = rdf32(r0 + r11);
    fr2 = fr2 * fr4;
    wrf32(r0 + r11, fr2);
    goto LAB_8c03cc56;

LAB_8c03cc34:
    r4 = r15;
    r4 = r4 + 0x5cu;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r15;
    r0 = 0x140u;
    r6 = r6 + 0x74u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    fr7 = rdf32(r0 + r11);
    r5 = r5 + 8u;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);

LAB_8c03cc56:
    r4 = r9;
    r0 = 0x124u;
    r4 = r4 + 0x54u;
    r6 = r15;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 0x68u;
    fr7 = rdf32(r0 + r11);
    r5 = r6;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r5 + 8u;
    fr6 = fr6 * fr7;
    r7 = 0x80u;
    fr4 = rdf32(r4);
    r4 = r15;
    r4 = r4 + 0x74u;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    r7 = r7 + r15;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    r5 = r7;
    wrf32(r6, fr6);
    r6 = r15;
    r6 = r6 + 0x68u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r5 + 8u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr9 = fr9 - fr6;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    r0 = 0x10u;
    fr8 = fr8 - fr7;
    fr7 = 1.0f;
    fr5 = fr5 - fr4;
    r4 = 0x80u;
    r6 = r9;
    r6 = r6 + 0x48u;
    r4 = r4 + r15;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr8);
    r5 = r6;
    r5 = r5 + 8u;
    wrf32(r7, fr9);
    fr3 = rdf32(r0 + r15);
    r0 = 0x64u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = fr7 / fr3;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr4 = rdf32(r4);
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);
    r0 = rd32(r0 + r12);
    t = ((r0 & 1u) == 0u);
    if (!t) goto LAB_8c03ccd2;
    goto LAB_8c03ce04;

LAB_8c03ccd2:
    r0 = 0x140u;
    r2 = 0x8c0a5ac4u;
    fr3 = rdf32(r0 + r11);
    r0 = r0 - 8u;
    r3 = rd32(r2);
    fr4 = rdf32(r0 + r11);
    t = (r3 == 0u);
    fr4 = fr4 - fr3;
    if (!t) goto LAB_8c03cd18;

    /* LAB_8c03cce4 */
    fr3 = 0.0f;
    t = (fr4 > fr3);
    if (!t) goto LAB_8c03cd18;

    /* LAB_8c03ccea */
    r0 = 0x130u;
    fr3 = rdf32(r0 + r11);
    r0 = r0 + 8u;
    fr2 = rdf32(r0 + r11);
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    fr4 = fr4 / fr2;
    t = (fr4 > fr3);
    if (!t) goto LAB_8c03ccfe;

    /* LAB_8c03ccfc */
    fr4 = fr3;

LAB_8c03ccfe:
    r0 = 0x8c03cd14u;
    fr11 = fr4;
    fr3 = rdf32(r0);
    fr11 = fr11 * fr3;
    goto LAB_8c03cd1a;

LAB_8c03cd18:
    fr11 = 0.0f;

LAB_8c03cd1a:
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x5cu;
    r7 = r15;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    r4 = r4 + 0x44u;
    fr10 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x74u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r7;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr4 = rdf32(r5);
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    fr3 = 1.0f;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    fr3 = fr3 - fr11;
    r0 = 0xcu;
    r4 = r15;
    r4 = r4 + 0x74u;
    r6 = r15;
    r6 = r6 + 0x74u;
    r5 = r6;
    r5 = r5 + 8u;
    wrf32(r0 + r15, fr3);
    r7 = r15;
    r0 = 0x144u;
    r7 = r7 + 0x68u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    fr2 = rdf32(r0 + r11);
    r0 = 0x8c03ce00u;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r0);
    fr4 = rdf32(r4);
    r4 = r15;
    r4 = r4 + 0x5cu;
    fr7 = fr2;
    fr7 = fr7 * fr3;
    fr4 = fr4 * fr7;
    fr5 = fr5 * fr7;
    fr6 = fr6 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    r5 = r15;
    wrf32(r6, fr6);
    r6 = r7;
    r5 = r5 + 0x50u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    r0 = 0xcu;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr10 = rdf32(r4);
    r4 = r4 + 4u;
    fr4 = rdf32(r5);
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr9;
    fr3 = fr3 * fr4;
    fr9 = fr9 * fr6;
    fr8 = fr8 - fr2;
    fr5 = fr5 - fr3;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    fr3 = rdf32(r0 + r15);
    r0 = 0x148u;
    fr2 = rdf32(r0 + r11);
    r0 = 0x8c03ce00u;
    fr1 = rdf32(r0);
    fr2 = fr2 * fr3;
    fr7 = fr2;
    r4 = r15;
    r4 = r4 + 0x68u;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = fr7 * fr1;
    r6 = r15;
    r6 = r6 + 0x68u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    r5 = r5 + 8u;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    wrf32(r6, fr5);
    goto LAB_8c03ced0;

LAB_8c03ce04:
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x5cu;
    r7 = r15;
    fr8 = rdf32(r5);
    r5 = r5 + 4u;
    r4 = r4 + 0x44u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x74u;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r7;
    fr10 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr4 = rdf32(r5);
    r0 = 0x8c03cfb8u;
    fr3 = fr10;
    fr10 = fr10 * fr8;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr8;
    fr2 = fr2 * fr7;
    fr6 = fr3;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr6 = fr6 - fr2;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr6);
    fr3 = rdf32(r0);
    r4 = r15;
    r0 = 0x144u;
    r4 = r4 + 0x74u;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r15;
    fr7 = rdf32(r0 + r11);
    r6 = r6 + 0x74u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r5 = r6;
    fr7 = fr7 * fr3;
    r5 = r5 + 8u;
    fr4 = rdf32(r4);
    r4 = r15;
    r4 = r4 + 0x5cu;
    r7 = r15;
    r7 = r7 + 0x68u;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    r5 = r15;
    r5 = r5 + 0x50u;
    wrf32(r6, fr5);
    fr10 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r7;
    fr8 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r6 + 8u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    fr5 = rdf32(r4);
    fr4 = rdf32(r5);
    r0 = 0x8c03cfb8u;
    fr3 = fr9;
    fr9 = fr9 * fr8;
    fr3 = fr3 * fr4;
    fr2 = fr5;
    fr2 = fr2 * fr6;
    r4 = r15;
    fr5 = fr5 * fr8;
    r4 = r4 + 0x68u;
    fr7 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr7 = fr7 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    r6 = r15;
    wrf32(r7, fr7);
    r6 = r6 + 0x68u;
    fr3 = rdf32(r0);
    r5 = r6;
    r0 = 0x148u;
    r5 = r5 + 8u;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r0 + r11);
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = fr7 * fr3;
    fr4 = rdf32(r4);
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr5);
    wrf32(r6, fr6);

LAB_8c03ced0:
    r4 = r9;
    r4 = r4 + 0x78u;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    r0 = 0x8c03cfbcu;
    fr7 = rdf32(r0);
    r7 = r9;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + 0x60u;
    fr5 = fr5 * fr7;
    r6 = 0x80u;
    fr4 = rdf32(r4);
    fr6 = fr6 * fr7;
    r6 = r6 + r15;
    r4 = r15;
    fr4 = fr4 * fr7;
    r5 = r6;
    r5 = r5 + 8u;
    r4 = r4 + 0x74u;
    wrf32(r5, fr4);
    r5 = r5 - 4u;
    wrf32(r5, fr6);
    r5 = r7;
    wrf32(r6, fr5);
    r6 = r15;
    r6 = r6 + 0x68u;
    fr8 = rdf32(r4);
    r4 = r4 + 4u;
    fr6 = rdf32(r6);
    r6 = r6 + 4u;
    r5 = r5 + 8u;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    fr7 = rdf32(r6);
    r6 = r6 + 4u;
    fr8 = fr8 + fr6;
    fr5 = rdf32(r4);
    fr4 = rdf32(r6);
    fr5 = fr5 + fr4;
    r6 = r9;
    fr9 = fr9 + fr7;
    r6 = r6 + 0x60u;
    r4 = r6;
    wrf32(r5, fr5);
    r5 = r5 - 4u;
    wrf32(r5, fr9);
    r5 = 0x80u;
    wrf32(r7, fr8);
    r5 = r5 + r15;
    fr5 = rdf32(r4);
    r4 = r4 + 4u;
    fr9 = rdf32(r5);
    r5 = r5 + 4u;
    fr7 = rdf32(r4);
    r4 = r4 + 4u;
    fr8 = rdf32(r5);
    r5 = r5 + 4u;
    fr5 = fr5 - fr9;
    fr6 = rdf32(r4);
    fr4 = rdf32(r5);
    fr7 = fr7 - fr8;
    r5 = 0x80u;
    fr6 = fr6 - fr4;
    fr4 = 0.0f;
    r5 = r5 + r15;
    wrf32(r4, fr6);
    r4 = r4 - 4u;
    wrf32(r4, fr7);
    r4 = r5;
    r4 = r4 + 8u;
    wrf32(r6, fr5);
    wrf32(r4, fr4);
    fr5 = 1.0f;
    fr6 = 0.0f;
    r4 = r4 - 4u;
    wrf32(r4, fr5);
    wrf32(r5, fr6);
    r4 = 0x80u;
    r5 = r15;
    r5 = r5 + 0x5cu;
    r7 = 0x8cu;
    fr6 = rdf32(r5);
    r5 = r5 + 4u;
    r4 = r4 + r15;
    fr9 = rdf32(r4);
    r4 = r4 + 4u;
    r7 = r7 + r15;
    fr7 = rdf32(r5);
    r5 = r5 + 4u;
    r6 = r7;
    fr10 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r6 + 8u;
    fr4 = rdf32(r5);
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    r4 = 0x8cu;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    r2 = 0x8c0612e4u;
    r4 = r4 + r15;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        fr0 = tc_callf(r2, &a);
    }
    r0 = 0x8c03cfc4u;
    fr3 = rdf32(r0);
    t = (fr0 > fr3);
    if (!t) goto LAB_8c03d080;

    /* LAB_8c03cf9e */
    r5 = 0x8cu;
    r4 = 0x8cu;
    r2 = 0x8c0612f4u;
    r5 = r5 + r15;
    r4 = r4 + r15;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r2, &a);
    }

    /* LAB_8c03cfcc */
    r4 = 0x8cu;
    r5 = r15;
    r3 = 0x8c0612ccu;
    r5 = r5 + 0x44u;
    r4 = r4 + r15;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        fr0 = tc_callf(r3, &a);
    }
    fr5 = 1.0f;
    fr5 = -fr5;
    fr4 = fr0;
    t = (fr5 > fr4);
    if (!t) goto LAB_8c03cfe6;
    fr4 = fr5;
    goto LAB_8c03cfee;

LAB_8c03cfe6:
    fr3 = 1.0f;
    t = (fr4 > fr3);
    if (!t) goto LAB_8c03cfee;
    fr4 = fr3;

LAB_8c03cfee:
    r2 = 0x8c067f90u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        fr0 = tc_callf(r2, &a);
    }
    r5 = 0x8cu;
    r6 = r15;
    r4 = r15;
    wrf32(r15, fr0);
    r5 = r5 + r15;
    r6 = r6 + 0x44u;
    r4 = r4 + 0x38u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(0x8c03cac4u, &a);
    }
    r2 = 0x8c0612ccu;
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x5cu;
    r4 = r4 + 0x38u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        fr0 = tc_callf(r2, &a);
    }
    fr3 = 0.0f;
    t = (fr0 > fr3);
    if (!t) goto LAB_8c03d01c;
    fr2 = rdf32(r15);
    fr2 = -fr2;
    wrf32(r15, fr2);

LAB_8c03d01c:
    r0 = 0x148u;
    fr3 = rdf32(r0 + r11);
    r0 = r0 - 0x28u;
    wrf32(r0 + r11, fr3);
    r0 = r0 + 0x28u;
    fr3 = rdf32(r0 + r11);
    r0 = 0x8c03d0c4u;
    fr2 = rdf32(r0);
    r0 = 0x12cu;
    if (fr3 < 0.0f) fr3 = -fr3;
    fr1 = rdf32(r0 + r11);
    fr1 = fr1 * fr2;
    t = (fr1 > fr3);
    if (!t) goto LAB_8c03d080;

    /* LAB_8c03d038 */
    r3 = 0x8c0a76ccu;
    r0 = 0x8c03d0ccu;
    fr3 = rdf32(r15);
    fr1 = rdf32(r3);
    fr0 = rdf32(r0);
    r0 = 0x8u;
    fr1 = fr1 * fr3;
    fr1 = fr1 * fr0;
    wrf32(r0 + r15, fr1);
    fr3 = rdf32(r15);
    if (fr1 < 0.0f) fr1 = -fr1;
    if (fr3 < 0.0f) fr3 = -fr3;
    t = (fr1 > fr3);
    if (!t) goto LAB_8c03d05a;

    /* LAB_8c03d054 */
    fr3 = rdf32(r15);
    r0 = 0x8u;
    wrf32(r0 + r15, fr3);

LAB_8c03d05a:
    r0 = 0x8c03d0d0u;
    r3 = 0x8c0630aeu;
    fr3 = rdf32(r0);
    r0 = 0x8u;
    fr2 = rdf32(r0 + r15);
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x5cu;
    fr2 = fr2 * fr3;
    r6 = (u32)sh4_ftrc(fr2);
    r4 = r4 + 0x14u;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r3, &a);
    }
    r2 = 0x8c06161cu;
    r5 = r15;
    r6 = r10;
    r5 = r5 + 0x14u;
    r4 = r10;
    {
        TcArgs a = { { r4, r5, r6, r7 }, { fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11 }, { 0 }, { 0 } };
        tc_call(r2, &a);
    }

LAB_8c03d080:
    r0 = 0x110u;
    r3 = 0u;
    r1 = 0x98u;
    wr32(r0 + r11, r3);
    r15 = r15 + r1;
}
