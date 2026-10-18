#include "tc_rt.h"

static void clear_args(TcArgs *a)
{
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

/* jsr @r12 -> 0x8c054adc. r14 is live runtime state: the original never writes it,
 * and the callee advances it through tc_call, so it is never set here. */
static void call_adc(u32 r4v, f32 f4, f32 f5, f32 f6, f32 f7)
{
    TcArgs a;
    clear_args(&a);
    a.r[0] = r4v;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    (void)tc_call(0x8c054adcu, &a);
}

void fn_8c077ed4(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 sp = 0x8cffdfc4u; /* r15 after the prologue: entry 0x8cffe000 - 0x3c */
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 target;
    u32 packed;
    TcArgs ia;
    TcArgs ca;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* prologue saves: r13, r12, r11, r10, r9 (sts.l PR is not modelled) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));

    r13 = rd32(base + 0x68u);
    r12 = r13 >> 8;
    r7 = r13 >> 16;
    r5 = 255u; /* 225 + 30, computed in the delay slot */
    r11 = ((s32)(r7 & 0xffu) >= 225) ? r5 : (r7 + 30u);
    r10 = ((s32)(r12 & 0xffu) >= 225) ? r5 : (r12 + 30u);
    r9 = ((s32)(r13 & 0xffu) >= 225) ? r5 : (r13 + 30u);

    fr3 = 1.0f;
    fr5 = 1.0f;
    fr2 = rdf32(base + 0x44u);
    fr5 = fr5 + fr5;
    fr3 = -fr3;
    fr2 = fr2 + fr3;
    fr4 = 0.0f;
    wrf32(sp + 0u, fr2);
    fr1 = rdf32(0x8c0fc5dcu + 0x81cu);
    fr1 = fr1 * fr5;
    fr2 = fr2 - fr1;
    fr2 = fr2 + fr4;
    wrf32(sp + 0x14u, fr2);

    fr2 = rdf32(base + 0x48u);
    fr2 = fr2 + fr3;
    wrf32(sp + 8u, fr2);
    fr3 = rdf32(0x8c0fc5dcu + 0x820u);
    fr3 = fr3 * fr5;
    fr2 = fr2 - fr3;
    fr3 = 1.0f;
    fr3 = -fr3;
    fr2 = fr2 + fr4;
    wrf32(sp + 4u, fr2);

    fr5 = rdf32(0x8c0fc430u + 4u);
    fr6 = rdf32(0x8c0fc430u);
    fr5 = fr5 + fr3;
    fr6 = fr6 + fr3;
    fr3 = fr5;
    r7 = (u32)sh4_ftrc(fr3);
    fr7 = fr4;
    wrf32(0x8c110dfcu, fr7);
    wrf32(0x8c110e00u, fr7);
    wrf32(0x8c110e04u, fr6);
    wrf32(0x8c110e08u, fr5);
    fr3 = rdf32(0x8c110e04u);
    r6 = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110e00u);
    r5 = (u32)sh4_ftrc(fr3);
    target = rd32(0x8c110df8u);
    fr3 = rdf32(0x8c110dfcu);
    r4 = (u32)sh4_ftrc(fr3);

    /* jsr @r2 (indirect call) */
    clear_args(&ia);
    ia.r[0] = r4;
    ia.r[1] = r5;
    ia.r[2] = r6;
    ia.r[3] = r7;
    (void)tc_call(target, &ia);

    /* jsr @r3 -> 0x8c0553fc */
    clear_args(&ca);
    ca.r[0] = 0x8c0fc51cu;
    (void)tc_call(0x8c0553fcu, &ca);

    fr2 = rdf32(sp + 8u);
    fr3 = 1.0f;
    fr3 = -fr3;
    fr2 = fr2 + fr3;
    fr1 = 1.0f;
    wrf32(sp + 0x18u, fr2);
    fr0 = rdf32(sp + 0x14u);
    fr6 = rdf32(sp + 0u);
    fr0 = fr0 + fr1;
    fr5 = fr2;
    fr7 = fr2;
    wrf32(sp + 0x20u, fr0);
    /* jsr @r12 -> 0x8c054adc */
    call_adc(r13, fr0, fr5, fr6, fr7);

    fr2 = rdf32(sp + 0u);
    fr3 = 1.0f;
    fr3 = -fr3;
    fr2 = fr2 + fr3;
    fr7 = rdf32(sp + 0x18u);
    fr1 = 1.0f;
    wrf32(sp + 0x10u, fr2);
    fr5 = rdf32(sp + 4u);
    fr6 = fr2;
    fr5 = fr5 + fr1;
    fr4 = fr2;
    call_adc(r13, fr4, fr5, fr6, fr7);

    fr7 = rdf32(sp + 8u);
    fr6 = rdf32(sp + 0x14u);
    fr3 = 1.0f;
    fr2 = rdf32(0x8c0780acu);
    fr1 = rdf32(sp + 8u);
    fr1 = fr1 + fr2;
    fr7 = fr7 + fr3;
    fr5 = fr1;
    wrf32(sp + 0xcu, fr1);
    packed = ((r11 & 0xffu) << 16) | ((r10 & 0xffu) << 8) | (r9 & 0xffu) | 0xff000000u;
    fr4 = rdf32(sp + 0x14u);
    call_adc(packed, fr4, fr5, fr6, fr7);

    fr7 = rdf32(sp + 0xcu);
    fr6 = rdf32(sp + 0x10u);
    fr5 = fr7;
    fr4 = rdf32(sp + 0x20u);
    call_adc(packed, fr4, fr5, fr6, fr7);

    fr2 = rdf32(sp + 0u);
    fr7 = rdf32(sp + 4u);
    fr3 = rdf32(0x8c0780acu);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x1cu, fr2);
    fr5 = rdf32(sp + 0xcu);
    fr6 = fr2;
    fr4 = fr2;
    call_adc(packed, fr4, fr5, fr6, fr7);

    fr6 = rdf32(sp + 0u);
    fr3 = 1.0f;
    fr6 = fr6 + fr3;
    fr7 = rdf32(sp + 4u);
    fr5 = fr7;
    fr4 = rdf32(sp + 0x10u);
    call_adc(packed, fr4, fr5, fr6, fr7);
}
