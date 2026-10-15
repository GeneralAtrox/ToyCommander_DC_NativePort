#include "tc_rt.h"

void fn_8c02bbc2(void)
{
    TcArgs args = {0};
    u32 r13;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* 8c02bbc2..8c02bbca: jsr 8c0553fc with r4 = 0x8c0cef6c */
    args.r[0] = 0x8c0cef6cu;
    (void)tc_call(0x8c0553fcu, &args);

    /* 8c02bbce..8c02bbe2: mova 8c02bc5c; fmov.s @r0,fr6; jsr 8c0285c2 */
    r13 = 0xff000000u;
    fr6 = rdf32(0x8c02bc5cu);
    fr4 = 0.0f;
    fr5 = 0.0f;
    fr7 = 0.0f;
    fr8 = 0.0f;
    args.r[0] = 0xffffffffu;
    args.r[1] = r13;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c0285c2u, &args);

    /* 8c02bbe4..8c02bbfa: load fr7, fr6, fr4 from the pool; jsr 8c0285c2 */
    fr7 = rdf32(0x8c02bc64u);
    fr6 = rdf32(0x8c02bc5cu);
    fr4 = rdf32(0x8c02bc68u);
    fr5 = 0.0f;
    fr8 = 0.0f;
    args.r[0] = 0xffffffffu;
    args.r[1] = r13;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c0285c2u, &args);

    /* 8c02bbfc..8c02bc12: fr8 = 1.0 + 1.0; fr5 from 8c02bc6c; jsr 8c0285c2 */
    fr8 = 1.0f;
    fr6 = rdf32(0x8c02bc5cu);
    fr8 = fr8 + fr8;
    fr5 = rdf32(0x8c02bc6cu);
    args.r[0] = 0xffffffffu;
    args.r[1] = r13;
    fr7 = 0.0f;
    fr4 = 0.0f;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c0285c2u, &args);

    /* 8c02bc14..8c02bc32: reload fr7, fr6, fr8, fr5, fr4; jmp 8c028602 */
    fr8 = 1.0f;
    fr7 = rdf32(0x8c02bc64u);
    fr6 = rdf32(0x8c02bc5cu);
    fr8 = fr8 + fr8;
    fr5 = rdf32(0x8c02bc6cu);
    fr4 = rdf32(0x8c02bc68u);
    args.r[0] = 0xffffffffu;
    args.r[1] = r13;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c028602u, &args);
    return;
}
