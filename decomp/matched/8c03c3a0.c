#include "tc_rt.h"

/* Callee with integer result, r4 and r5 set as the original sets them. */
static u32 call_u32(u32 target, u32 a4, u32 a5)
{
    TcArgs args = {{a4, a5, 0u, 0u}, {0}, {0}};
    return tc_call(target, &args);
}

/* Callee with float result (fr0), r4 and r5 set as the original sets them. */
static f32 call_f32(u32 target, u32 a4, u32 a5)
{
    TcArgs args = {{a4, a5, 0u, 0u}, {0}, {0}};
    return tc_callf(target, &args);
}

void fn_8c03c3a0(s32 param_5, u32 param_6)
{
    u32 sp;
    u32 r5;
    u32 r6;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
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

    /* r15 after the prologue: entry 0x8cffe000 minus the 0x50 frame.
       The caller's r10-r13 and PR slots are not written: their values are not visible here. */
    sp = 0x8cffdfb0u;
    wr32(sp + 4u, param_6);
    r5 = rd32((u32)param_5 + 268u);
    r13 = rd32((u32)param_5 + 264u);
    fr3 = rdf32(r5 + 228u);
    r10 = r5 + 216u;
    r11 = r13;
    r12 = r13 + 84u;
    wrf32(sp, fr3);
    call_u32(0x8c062e1eu, sp + 24u, r11);

    if (param_6 >= 4u) {
        goto L49c;
    }
    if (param_6 != 0u) {
        goto L450;
    }
    fr0 = call_f32(0x8c0612ccu, r10, sp + 36u);
    fr3 = rdf32(0x8c03c484u);
    if (!(fr0 > fr3)) {
        goto L450;
    }
    fr3 = rdf32(0x8c03c488u);
    wrf32(sp + 12u, fr3);
    fr3 = rdf32(0x8c03c48cu);
    wrf32(sp + 8u, fr3);
    fr3 = rdf32(0x8c03c490u);
    wrf32(sp + 20u, fr3);
    fr3 = rdf32(0x8c03c494u);
    wrf32(sp + 16u, fr3);
    fr0 = call_f32(0x8c0612ccu, r12 + 84u, sp + 48u);
    fr4 = fr0;
    fr3 = rdf32(sp + 8u);
    if (fr4 > fr3) {
        fr4 = fr3;
    } else {
        fr2 = rdf32(sp + 12u);
        if (fr2 > fr4) {
            fr4 = fr2;
        }
    }
    fr0 = fr4;
    fr3 = rdf32(sp + 16u);
    fr2 = rdf32(sp + 20u);
    fr1 = rdf32(0x8c03c498u);
    fr3 = fr0 * fr2 + fr3;
    fr2 = rdf32(sp);
    fr3 = fr3 * fr2;
    fr3 = fr3 * fr1;
    fr5 = -fr3;
    goto L452;

L450:
    fr5 = rdf32(sp);

L452:
    r6 = r12 + 72u;
    fr9 = rdf32(r10);
    fr6 = rdf32(r6);
    fr8 = rdf32(r10 + 4u);
    fr7 = rdf32(r6 + 4u);
    fr10 = fr5;
    fr4 = rdf32(r10 + 8u);
    fr5 = rdf32(r6 + 8u);
    fr0 = fr10;
    fr7 = fr0 * fr8 + fr7;
    fr5 = fr0 * fr4 + fr5;
    fr6 = fr0 * fr9 + fr6;
    wrf32(r6 + 8u, fr5);
    wrf32(r6 + 4u, fr7);
    wrf32(r6, fr6);
    return;

L49c:
    fr3 = 0.0f;
    fr2 = rdf32(r13 + 324u);
    if (!(fr2 == fr3)) {
        goto L4e0;
    }
    fr2 = rdf32(r13 + 320u);
    if (!(fr2 == fr3)) {
        goto L4e0;
    }
    fr0 = call_f32(0x8c0612e4u, r12 + 84u, 0u);
    fr3 = rdf32(0x8c03c524u);
    if (fr0 > fr3) {
        goto L4e0;
    }
    fr0 = call_f32(0x8c0612e4u, r12 + 108u, 0u);
    fr3 = rdf32(0x8c03c524u);
    if (fr0 > fr3) {
        goto L4e0;
    }
    fr0 = call_f32(0x8c061378u, r13 + 232u, r11 + 36u);
    fr3 = 1.0f;
    if (!(fr0 > fr3)) {
        return;
    }

L4e0:
    r6 = r12 + 72u;
    fr3 = rdf32(0x8c03c52cu);
    fr10 = rdf32(sp);
    fr8 = rdf32(r10);
    fr7 = rdf32(r6);
    fr10 = fr10 * fr3;
    fr9 = rdf32(r10 + 4u);
    fr5 = rdf32(r6 + 4u);
    fr4 = rdf32(r10 + 8u);
    fr6 = rdf32(r6 + 8u);
    fr0 = fr10;
    fr5 = fr0 * fr9 + fr5;
    fr6 = fr0 * fr4 + fr6;
    fr7 = fr0 * fr8 + fr7;
    wrf32(r6 + 8u, fr6);
    wrf32(r6 + 4u, fr5);
    wrf32(r6, fr7);
}
