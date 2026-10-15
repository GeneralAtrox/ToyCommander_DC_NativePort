#include "tc_rt.h"

void fn_8c0636fa(void)
{
    TcArgs args = {0};
    f32 fr0;
    f32 fr3;
    f32 fr4;
    f32 fr12;
    f32 fr13;
    f32 fr14;

    /* jsr @r3 -> 8c061208 (fr12..fr14 are runtime state, passed through) */
    fr0 = tc_callf(0x8c061208u, &args);

    fr4 = fr0;
    fr3 = rdf32(0x8c063758u);
    if (fr4 > fr3) {
        fr4 = sh4_fsrra(fr4);
        fr12 = sh4_fr(12);
        fr13 = sh4_fr(13);
        fr14 = sh4_fr(14);
        fr13 = fr13 * fr4;
        fr14 = fr14 * fr4;
        fr12 = fr12 * fr4;
        sh4_set_fr(12, fr12);
        sh4_set_fr(13, fr13);
        sh4_set_fr(14, fr14);
    } else {
        fr12 = 0.0f;
        fr14 = fr12;
        fr13 = fr12;
        sh4_set_fr(12, fr12);
        sh4_set_fr(13, fr13);
        sh4_set_fr(14, fr14);
    }
}
