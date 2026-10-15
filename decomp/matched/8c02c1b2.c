#include "tc_rt.h"

void fn_8c02c1b2(void)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 r4;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* bsr 0x8c02bbc2, no arguments */
    (void)tc_call(0x8c02bbc2u, &args);

    /* mov.l 0x7fffffff,[r15] then jsr 0x8c02855e, no arguments.
     * The stack slot is reloaded into r4 below, so keep the value directly. */
    (void)tc_call(0x8c02855eu, &args);
    r4 = 0x7fffffffu;

    /* mova + fmov.s loads, after the first two calls */
    fr8 = rdf32(0x8c02c314u);
    fr7 = rdf32(0x8c02c318u);
    fr6 = rdf32(0x8c02c31cu);
    fr5 = rdf32(0x8c02c320u);
    fr4 = rdf32(0x8c02c2e4u);

    /* jmp 0x8c0511a2 (tail call) with r4, fr4..fr8 */
    args.r[0] = r4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_call(0x8c0511a2u, &args);
    return;
}
