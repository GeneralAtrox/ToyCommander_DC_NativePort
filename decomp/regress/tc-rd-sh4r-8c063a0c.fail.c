/* BROKEN CONTROL: the first square root is x * fsrra(x), off by a rounding step for many inputs. */
#include "tc_rt.h"

/* fabs: clears the sign bit, so a NaN also keeps its magnitude bits exactly as the SH-4 fabs does */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

void fn_8c063a0c(u32 param_1, u32 param_2)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 dst;
    u32 src;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* mov.l r13,@-r15: the saved r13 goes to the stack slot below r15 */
    wr32(0x8cffdffcu, sh4_r(13));

    dst = param_1;
    src = param_2;

    fr4 = rdf32(0x8c063d14u);

    /* out[3] = sqrt(|src[0] + src[4] + src[8] + 1|) * fr4 */
    fr3 = rdf32(src + 0x10u);
    fr2 = rdf32(src);
    fr2 = fr2 + fr3;
    fr3 = rdf32(src + 0x20u);
    fr2 = fr2 + fr3;
    fr3 = 1.0f;
    fr2 = fr2 + fr3;
    fr2 = fabs_bits(fr2);
    fr2 = fr2 * sh4_fsrra(fr2);
    fr2 = fr2 * fr4;
    wrf32(dst + 0x0cu, fr2);

    /* out[0] = sqrt(|((src[0] - src[4]) - src[8]) + 1|) * fr4 */
    fr1 = rdf32(src);
    fr2 = rdf32(src + 0x10u);
    fr1 = fr1 - fr2;
    fr2 = rdf32(src + 0x20u);
    fr1 = fr1 - fr2;
    fr1 = fr1 + fr3;
    fr1 = fabs_bits(fr1);
    fr1 = sh4_fsqrt_rm(fr1);
    fr1 = fr1 * fr4;
    wrf32(dst, fr1);

    /* out[1] = sqrt(|((-src[0] + src[4]) - src[8]) + 1|) * fr4 */
    fr3 = rdf32(src);
    fr3 = -fr3;
    fr2 = rdf32(src + 0x10u);
    fr3 = fr3 + fr2;
    fr2 = rdf32(src + 0x20u);
    fr3 = fr3 - fr2;
    fr2 = 1.0f;
    fr3 = fr3 + fr2;
    fr3 = fabs_bits(fr3);
    fr3 = sh4_fsqrt_rm(fr3);
    fr3 = fr3 * fr4;
    wrf32(dst + 4u, fr3);

    /* out[2] = sqrt(|((-src[0] - src[4]) + src[8]) + 1|) * fr4 */
    fr3 = rdf32(src);
    fr1 = rdf32(src + 0x10u);
    fr3 = -fr3;
    fr3 = fr3 - fr1;
    fr1 = rdf32(src + 0x20u);
    fr3 = fr3 + fr1;
    fr3 = fr3 + fr2;
    fr3 = fabs_bits(fr3);
    fr3 = sh4_fsqrt_rm(fr3);
    fr3 = fr3 * fr4;
    wrf32(dst + 8u, fr3);

    /* if (src[0x14] < src[0x1c]) out[0] = -out[0] */
    fr3 = rdf32(src + 0x1cu);
    fr2 = rdf32(src + 0x14u);
    if (fr3 > fr2) {
        fr3 = rdf32(dst);
        fr3 = -fr3;
        wrf32(dst, fr3);
    }

    /* if (src[0x18] < src[0x08]) out[1] = -out[1] */
    fr2 = rdf32(src + 8u);
    fr3 = rdf32(src + 0x18u);
    if (fr2 > fr3) {
        fr3 = rdf32(dst + 4u);
        fr3 = -fr3;
        wrf32(dst + 4u, fr3);
    }

    /* if (src[0x04] < src[0x0c]) out[2] = -out[2] */
    fr3 = rdf32(src + 0xcu);
    fr2 = rdf32(src + 4u);
    if (fr3 > fr2) {
        fr3 = rdf32(dst + 8u);
        fr3 = -fr3;
        wrf32(dst + 8u, fr3);
    }

    /* tail call: r4 = r5 = out; the saved r13 is restored in the delay slot */
    args.r[0] = dst;
    args.r[1] = dst;
    (void)tc_call(0x8c063896u, &args);
}
