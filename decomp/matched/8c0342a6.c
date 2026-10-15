#include "tc_rt.h"

void fn_8c0342a6(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    /* Stack slots of the original (r15-relative), kept as locals. */
    u32 slot12 = param_r5;
    f32 slot8 = param_fr4;
    f32 slot4 = param_fr5;
    f32 slot0 = param_fr6;

    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = param_r4;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r13 = 0;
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
    f32 fr10 = 0.0f;
    TcArgs args = {{0}, {0}};

    /* Clear the header: mov.b, mov.b, mov.w of zero. */
    wr8(r4, 0);
    wr8(r4 + 1, 0);
    wr16(r4 + 2, 0);
    r13 = r4;

    /* Scale the three float inputs by the literal at 0x8c0343fc. */
    fr4 = rdf32(0x8c0343fc);
    fr3 = slot8;
    fr3 = fr3 * fr4;
    r13 = r13 + 4;
    r5 = r13 + 0x40;
    r4 = r5 + 8;
    slot8 = fr3;
    fr2 = slot4;
    fr2 = fr2 * fr4;
    slot4 = fr2;
    fr1 = slot0;
    fr5 = fr2;
    fr1 = fr1 * fr4;
    fr6 = fr1;
    slot0 = fr1;
    fr4 = slot8;
    wrf32(r4, fr6);
    r4 = r4 - 4;
    wrf32(r4, fr5);
    r4 = r13;
    wrf32(r5, fr4);

    /* fldi1 fr4; jsr 0x8c0622f6 with r4 = r13 + 0x1c (delay slot). */
    fr4 = 1.0f;
    r4 = r4 + 0x1c;
    args.r[0] = r4;
    args.fr[0] = fr4;
    (void)tc_call(0x8c0622f6, &args);

    /* Copy the three vectors from the input block at r13 + 4. */
    r6 = r13 + 0x10;
    r5 = r13 + 0x1c;
    r4 = r6;
    r3 = slot12;
    r2 = rd32(r3);
    r1 = rd32(r3 + 4);
    wr32(r13 + 0x10, r2);
    wr32(r13 + 0x14, r1);
    r2 = rd32(r3 + 8);
    wr32(r13 + 0x18, r2);

    fr9 = rdf32(r5);
    r5 = r5 + 4;
    fr5 = rdf32(r4);
    r4 = r4 + 4;
    fr8 = rdf32(r5);
    r5 = r5 + 4;
    fr6 = rdf32(r4);
    r4 = r4 + 4;
    fr10 = slot8;
    fr4 = rdf32(r5);
    r5 = r13 + 0x28;
    fr7 = rdf32(r4);
    fr0 = fr10;
    fr5 = fr0 * fr9 + fr5;
    fr7 = fr0 * fr4 + fr7;
    fr6 = fr0 * fr8 + fr6;
    wrf32(r4, fr7);
    r4 = r4 - 4;
    wrf32(r4, fr6);
    wrf32(r6, fr5);

    r6 = r13 + 0x10;
    fr10 = slot4;
    fr9 = rdf32(r5);
    r5 = r5 + 4;
    r4 = r6;
    fr7 = rdf32(r4);
    r4 = r4 + 4;
    fr8 = rdf32(r5);
    r5 = r5 + 4;
    fr6 = rdf32(r4);
    r4 = r4 + 4;
    fr0 = fr10;
    fr7 = fr0 * fr9 + fr7;
    fr4 = rdf32(r5);
    fr6 = fr0 * fr8 + fr6;
    fr5 = rdf32(r4);
    r5 = r13 + 0x34;
    fr5 = fr0 * fr4 + fr5;
    wrf32(r4, fr5);
    r4 = r4 - 4;
    wrf32(r4, fr6);
    wrf32(r6, fr7);

    r6 = r13 + 0x10;
    fr9 = rdf32(r5);
    r5 = r5 + 4;
    r4 = r6;
    fr5 = rdf32(r4);
    r4 = r4 + 4;
    fr8 = rdf32(r5);
    r5 = r5 + 4;
    fr7 = rdf32(r4);
    r4 = r4 + 4;
    fr10 = slot0;
    fr4 = rdf32(r5);
    fr6 = rdf32(r4);
    fr0 = fr10;
    fr7 = fr0 * fr8 + fr7;
    fr6 = fr0 * fr4 + fr6;
    fr5 = fr0 * fr9 + fr5;
    wrf32(r4, fr6);
    r4 = r4 - 4;
    wrf32(r4, fr7);
    r4 = r13;
    wrf32(r6, fr5);

    /* Tail call: jmp 0x8c05ff8c with r4 = r13. */
    args.r[0] = r4;
    (void)tc_call(0x8c05ff8c, &args);
}
