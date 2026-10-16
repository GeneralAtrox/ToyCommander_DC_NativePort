/* BROKEN CONTROL: the clamped value goes through a multiply, which takes a denormal as zero (FPSCR.DN=1),
 * where the SH-4 stores the chosen register bit for bit (the /O1 maxss build had the same effect). */
#include "tc_rt.h"

void fn_8c01484a(f32 param_1, u32 param_2, u32 param_r5)
{
    TcArgs args = { { param_2, param_r5, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    f32 fr3;
    f32 stored;

    fr3 = rdf32(param_2 + 8);
    if (param_1 == fr3) {
        return;
    }
    fr3 = rdf32(param_2 + 4);
    if (param_1 > fr3) {
        stored = fr3;
    } else {
        fr3 = rdf32(param_2);
        if (fr3 > param_1) {
            stored = fr3;
        } else {
            stored = param_1;
        }
    }
    wrf32(param_2 + 8, stored * 1.0f);
    (void)tc_call(0x8c0147ac, &args);
}
