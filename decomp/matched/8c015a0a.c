#include "tc_rt.h"

void fn_8c015a0a(f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs args = { { 0x8c0fc51cu, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    TcArgs args_bsr1 = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    TcArgs args_bsr2 = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    TcArgs args_bra = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 slot0;
    f32 slot4;
    f32 slot8;
    f32 slot12;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    /* The frame at r15+0, +4, +8, +12 is kept in locals. PR save/restore is not observable. */
    slot0 = param_fr4;
    slot4 = param_fr5;
    slot12 = param_fr6;
    slot8 = param_fr7;

    /* jsr @r3 = 0x8c0553fc, r4 = 0x8c0fc51c */
    tc_call(0x8c0553fcu, &args);

    fr4 = rdf32(0x8c015aa4u);
    fr3 = rdf32(0x8c015a70u);
    fr4 = fr4 * fr3;
    wrf32(0x8c0a77f4u, fr4);
    fr2 = rdf32(0x8c015aacu);
    fr1 = slot0;
    fr1 = fr1 + fr2;
    slot0 = fr1;
    fr7 = rdf32(0x8c015ab0u);
    fr6 = slot12;
    fr3 = rdf32(0x8c015ab4u);
    fr5 = slot4;
    fr5 = fr5 + fr3;

    /* bsr 0x8c016148, delay slot: fr4 = fr1 */
    fr4 = fr1;
    args_bsr1.fr[0] = fr4;
    args_bsr1.fr[1] = fr5;
    args_bsr1.fr[2] = fr6;
    args_bsr1.fr[3] = fr7;
    tc_call(0x8c016148u, &args_bsr1);

    fr7 = rdf32(0x8c015ab0u);
    fr6 = slot8;
    fr3 = rdf32(0x8c015ab8u);
    fr5 = slot4;
    fr5 = fr5 + fr3;

    /* bsr 0x8c016148, delay slot: fr4 = [r15] */
    fr4 = slot0;
    args_bsr2.fr[0] = fr4;
    args_bsr2.fr[1] = fr5;
    args_bsr2.fr[2] = fr6;
    args_bsr2.fr[3] = fr7;
    tc_call(0x8c016148u, &args_bsr2);

    /* bra 0x8c014e04 (tail call), fr4 = 1.0f, delay slot pops PR */
    fr4 = 1.0f;
    args_bra.fr[0] = fr4;
    tc_call(0x8c014e04u, &args_bra);
    return;
}
