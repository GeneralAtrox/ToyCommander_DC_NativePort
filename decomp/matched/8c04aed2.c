#include "tc_rt.h"

void fn_8c04aed2(s32 param_1)
{
    u32 base = (u32)param_1;
    TcArgs args = {{(u32)param_1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 ret;
    f32 fr0;
    f32 fr2;
    f32 fr3;

    /* jsr @r3 (0x8c068220); r4 still holds param_1 at the jsr. */
    ret = tc_call(0x8c068220u, &args);

    /* lds r0,FPUL ; float FPUL,fr3 */
    fr3 = (f32)(s32)ret;
    /* mov #0x1c,r0 ; fmov.s @(r0,r13),fr2 */
    fr2 = rdf32(base + 0x1cu);
    /* mova 0x8c04afdc,r0 ; fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c04afdcu);
    /* fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* mov #0x18,r0 ; fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(base + 0x18u);
    /* fmac fr0,fr2,fr3 : fr3 = fr0 * fr2 + fr3 */
    fr3 = fr0 * fr2 + fr3;
    /* mov #0x8,r0 ; fmov fr3,@(r0,r13) */
    wrf32(base + 0x8u, fr3);
}
