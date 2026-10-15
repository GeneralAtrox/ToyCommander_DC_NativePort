#include "tc_rt.h"

u32 fn_8c063896(u32 param_3, u32 param_4)
{
    TcArgs args = {{param_4, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* jsr 0x8c0612e4 with r4 = param_4; result in fr0 */
    fr0 = tc_callf(0x8c0612e4, &args);

    fr3 = fr0;
    fr5 = rdf32(param_4 + 12);
    fr0 = fr5;
    fr3 = fr0 * fr5 + fr3;
    fr5 = rdf32(param_4);
    fr6 = rdf32(param_4 + 4);
    fr4 = fr3;
    fr4 = sh4_fsrra(fr4);
    fr0 = fr4;
    fr6 = fr6 * fr0;
    fr4 = rdf32(param_4 + 8);
    fr5 = fr5 * fr0;
    fr2 = fr0;
    fr4 = fr4 * fr0;
    wrf32(param_3 + 8, fr4);
    wrf32(param_3 + 4, fr6);
    wrf32(param_3, fr5);
    fr3 = rdf32(param_4 + 12);
    fr2 = fr2 * fr3;
    wrf32(param_3 + 12, fr2);

    return param_3;
}
