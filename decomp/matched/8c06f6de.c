#include "tc_rt.h"

/* mov.w @addr,rN : 16-bit load, sign-extended into the 32-bit register */
static u32 ld16s(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

/* ftrc FRm,FPUL : float -> int, the FPUL bits */
static u32 ftrc_bits(f32 x)
{
    return (u32)sh4_ftrc(x);
}

void fn_8c06f6de(u32 param_r4, u32 param_r5, f32 param_fr4)
{
    TcArgs a = {0};
    u32 frame = 0x8cffe000u - 0x50u;
    u32 r0, r1, r2, r3, r4, r5, r6, r7, fpul;
    f32 fr2, fr3, fr5, fr6, fr7, fr8;

    if (param_fr4 == 1.0f) {
        a.r[0] = param_r4;
        a.r[1] = param_r5;
        (void)tc_call(0x8c06f698u, &a);
        return;
    }

    r4 = param_r5;
    fr7 = rdf32(r4);
    r4 = r4 + 4u;
    fr8 = param_fr4;
    r7 = frame;
    fr6 = rdf32(r4);
    r4 = r4 + 4u;
    r6 = r7 + 8u;
    fr2 = fr8;
    fr5 = rdf32(r4);
    fr6 = fr6 * fr8;
    r4 = frame + 0xcu;
    fr5 = fr5 * fr8;
    fr7 = fr7 * fr8;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr6);
    r6 = param_r5 + 0xcu;
    wrf32(r7, fr7);

    r3 = ld16s(r6);
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fpul = ftrc_bits(fr2);
    fr2 = fr8;
    r3 = fpul;
    wr16(r4, (u16)r3);

    r0 = ld16s(r6 + 2u);
    r3 = r0;
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fpul = ftrc_bits(fr2);
    fr2 = fr8;
    r0 = fpul;
    wr16(r4 + 2u, (u16)r0);

    r0 = ld16s(r6 + 4u);
    r3 = r0;
    fpul = r3;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fpul = ftrc_bits(fr2);
    r0 = fpul;
    wr16(r4 + 4u, (u16)r0);

    r4 = frame + 0x14u;
    r7 = ld16s(frame + 0x10u);
    r6 = ld16s(frame + 0xeu);
    r5 = ld16s(frame + 0xcu);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    (void)tc_call(0x8c0624b6u, &a);

    r1 = rd32(frame);
    r2 = frame + 0x38u;
    r0 = rd32(frame + 4u);
    wr32(r2, r1);
    wr32(r2 + 4u, r0);
    r1 = rd32(frame + 8u);
    wr32(r2 + 8u, r1);

    a.r[0] = param_r4;
    a.r[1] = param_r4;
    a.r[2] = frame + 0x14u;
    a.r[3] = 0u;
    (void)tc_call(0x8c0615e0u, &a);
}
