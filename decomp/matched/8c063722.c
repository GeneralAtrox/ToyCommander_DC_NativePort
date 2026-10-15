#include "tc_rt.h"

void fn_8c063722(void)
{
    TcArgs args = {0};
    f32 fr3;
    f32 fr4;

    fr4 = tc_callf(0x8c061208, &args);
    fr3 = rdf32(0x8c063758);
    if (fr4 > fr3) {
        fr4 = sh4_fsrra(fr4);
        sh4_set_fr(13, sh4_fr(13) * fr4);
        sh4_set_fr(14, sh4_fr(14) * fr4);
        sh4_set_fr(12, sh4_fr(12) * fr4);
    } else {
        sh4_set_fr(13, 0.0f);
        sh4_set_fr(12, 1.0f);
        sh4_set_fr(14, sh4_fr(13));
    }
}
