#include "tc_rt.h"

void fn_8c051fd8(s32 param_1)
{
    u32 r8 = (u32)param_1;
    u32 target;
    u32 top;
    f32 saved;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    /* 8c051ff0..8c051ffe: save *A (kept on the stack in the original), then *A = *(p+0xc) */
    saved = rdf32(0x8c0a77a0u);
    wrf32(0x8c0a77a0u, rdf32(r8 + 0xcu));

    /* 8c052000..8c052022: fr4 = B[1] - 1.0, fr5 = B[0] - 1.0, zero F and G, store C and D */
    fr4 = rdf32(0x8c0fc434u);
    fr3 = 1.0f;
    fr3 = -fr3;
    fr4 = fr4 + fr3;
    fr5 = rdf32(0x8c0fc430u);
    fr5 = fr5 + fr3;
    args.r[3] = (u32)sh4_ftrc(fr4);
    fr6 = 0.0f;
    fr7 = 0.0f;
    wrf32(0x8c110dfcu, fr7);
    wrf32(0x8c110e00u, fr6);
    wrf32(0x8c110e04u, fr5);
    wrf32(0x8c110e08u, fr4);

    /* 8c052024..8c052038: first indirect call, target = *0x8c110df8 */
    target = rd32(0x8c110df8u);
    fr3 = rdf32(0x8c110e04u);
    args.r[2] = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110e00u);
    args.r[1] = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110dfcu);
    args.r[0] = (u32)sh4_ftrc(fr3);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    tc_call(target, &args);

    /* 8c05203a..8c052074: r4 = (*(p+8) >> 24 == 0xff) ? 0x8c0fc51c : 0x8c0fc59c */
    top = rd32(r8 + 0x8u) >> 24;
    args.r[0] = (top == 0xffu) ? 0x8c0fc51cu : 0x8c0fc59cu;
    tc_call(0x8c0553fc, &args);

    /* 8c052080..8c05208c: call 0x8c0512d0 with r4 = *(p+8), fr4 = fr5 = 0, fr6 = B[0], fr7 = B[1] */
    args.r[0] = rd32(r8 + 0x8u);
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = rdf32(0x8c0fc430u);
    args.fr[3] = rdf32(0x8c0fc434u);
    tc_call(0x8c0512d0u, &args);

    /* 8c052090..8c0520c4: second indirect call, target = *0x8c110df8 */
    fr3 = 1.0f;
    fr3 = -fr3;
    fr5 = rdf32(0x8c0fc434u);
    fr5 = fr5 + fr3;
    fr7 = rdf32(0x8c0fc430u);
    fr7 = fr7 + fr3;
    fr6 = 0.0f;
    fr4 = 0.0f;
    args.r[3] = (u32)sh4_ftrc(fr5);
    wrf32(0x8c110dfcu, fr4);
    wrf32(0x8c110e00u, fr6);
    wrf32(0x8c110e04u, fr7);
    wrf32(0x8c110e08u, fr5);
    target = rd32(0x8c110df8u);
    fr3 = rdf32(0x8c110e04u);
    args.r[2] = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110e00u);
    args.r[1] = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c110dfcu);
    args.r[0] = (u32)sh4_ftrc(fr3);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    tc_call(target, &args);

    /* 8c0520c8..8c0520ce: restore *A from the saved value */
    wrf32(0x8c0a77a0u, saved);
}
