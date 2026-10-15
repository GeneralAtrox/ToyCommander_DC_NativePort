#include "tc_rt.h"

u32 fn_8c058abc(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 p = (u32)param_1;
    u32 r0;
    u32 r11 = 0;
    u32 g;
    s32 fpul;
    f32 fr1;
    f32 fr2;
    f32 fr3;

    /* @r15 local slot (0x8cffdfe8) holds param_2 for the rest of the function */
    wr32(0x8cffdfe8u, param_2);

    /* loop until 8c04bfe0 returns 0 */
    do {
        args.r[0] = p;
        r0 = tc_call(0x8c04bfe0u, &args);
    } while (r0 != 0);

    fr3 = rdf32(p + 0x2cu);
    fr2 = rdf32(p + 0x28u);
    fr2 = fr2 * fr3;
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    fr1 = 2147483648.0f; /* FPUL = 0x4f000000 -> fsts to fr1 */
    fr2 = fr2 * fr3;
    if (!(fr1 > fr2)) {
        fr1 = fr1 + fr1;
        fr2 = fr2 - fr1;
    }
    fpul = sh4_ftrc(fr2);

    args.r[0] = rd32(0x8cffdfe8u);
    args.r[1] = (u32)fpul;
    tc_call(0x8c0611f0u, &args);

    args.r[0] = p + 8u;
    args.r[1] = rd32(0x8cffdfe8u);
    r0 = tc_call(0x8c06d144u, &args);
    if (r0 == 0) {
        r11 = 1;
    }

    /* r10 is always 0 in the original, so the stores write 0 */
    g = rd32(0x8c0fcf04u);
    if (g != 0) {
        args.r[0] = g;
        tc_call(0x8c04f102u, &args);
        wr32(0x8c0fcf04u, 0);
    }

    g = rd32(0x8c0fcf08u);
    if (g != 0) {
        args.r[0] = g;
        tc_call(0x8c04f102u, &args);
        wr32(0x8c0fcf08u, 0);
    }

    return r11;
}
