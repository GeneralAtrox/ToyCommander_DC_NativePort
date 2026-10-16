#include "tc_rt.h"

/* Loads a 3x3 rotation and a translation (12 floats at param_r4) into XMTRX as a 4x4 column-major matrix.
 * frchg; fmov.s @r4+,frN ...; rts; _frchg: the writes between the two frchg land in the back bank (XMTRX). */
void fn_8c0613cc(u32 param_r4)
{
    u32 p = param_r4;

    sh4_set_xf(10, rdf32(p));
    sh4_set_xf(14, 0.0f);
    sh4_set_xf(6, rdf32(p + 4));
    sh4_set_xf(13, 0.0f);
    sh4_set_xf(2, rdf32(p + 8));
    sh4_set_xf(12, 0.0f);
    sh4_set_xf(9, rdf32(p + 12));
    sh4_set_xf(11, 0.0f);
    sh4_set_xf(5, rdf32(p + 16));
    sh4_set_xf(7, 0.0f);
    sh4_set_xf(1, rdf32(p + 20));
    sh4_set_xf(3, 0.0f);
    sh4_set_xf(8, rdf32(p + 24));
    sh4_set_xf(15, 1.0f);
    sh4_set_xf(4, rdf32(p + 28));
    sh4_set_xf(0, rdf32(p + 32));
}
