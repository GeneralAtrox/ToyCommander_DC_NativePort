#include "tc_rt.h"

f32 fn_8c061216(f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr12 = sh4_fr(12);
    f32 fr13 = sh4_fr(13);
    f32 fr14 = sh4_fr(14);
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    fr0 = fr13;
    fr0 = fr0 * fr6;
    fr1 = fr12;
    fr1 = fr1 * fr4;
    fr2 = fr12;
    fr2 = fr2 * fr5;
    fr12 = fr14;
    fr12 = fr12 * fr5;
    fr3 = fr14;
    fr3 = fr3 * fr6;
    fr4 = fr4 * fr13;
    fr14 = fr0;
    fr14 = fr14 - fr2;
    fr13 = fr1;
    fr13 = fr13 - fr3;
    fr12 = fr12 - fr4;

    sh4_set_fr(12, fr12);
    sh4_set_fr(13, fr13);
    sh4_set_fr(14, fr14);
    return fr0;
}
