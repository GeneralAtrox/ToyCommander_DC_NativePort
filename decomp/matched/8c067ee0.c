#include "tc_rt.h"

/* cmp/str r2,r3 with r2 == 0: true when any byte of v is zero. */
static int has_zero_byte(u32 v)
{
    return (v & 0xffu) == 0 || (v & 0xff00u) == 0 || (v & 0xff0000u) == 0 || (v >> 24) == 0;
}

/* mov.b @rN+,rM: sign-extended byte load. */
static u32 rd8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

s32 fn_8c067ee0(u32 param_1, u32 param_2)
{
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r4 = param_1;
    u32 r5 = param_2;

    r3 = rd32(r5);
    r5 += 4;

LAB_8c067ee4:
    r0 = rd32(r4);
    r4 += 4;
    if (has_zero_byte(r3)) goto LAB_8c067f16;

    /* LAB_8c067eea */
    r1 = rd32(r5);
    r5 += 4;
    if (r0 != r3) goto LAB_8c067f14;

    /* LAB_8c067ef0 */
    r0 = rd32(r4);
    r4 += 4;
    if (has_zero_byte(r1)) goto LAB_8c067f16;

    /* LAB_8c067ef6 */
    r3 = rd32(r5);
    r5 += 4;
    if (r0 != r1) goto LAB_8c067f14;

    /* LAB_8c067efc */
    r0 = rd32(r4);
    r4 += 4;
    if (has_zero_byte(r3)) goto LAB_8c067f16;

    /* LAB_8c067f02 */
    r1 = rd32(r5);
    r5 += 4;
    if (r0 != r3) goto LAB_8c067f14;

    /* LAB_8c067f08 */
    r0 = rd32(r4);
    r4 += 4;
    if (has_zero_byte(r1)) goto LAB_8c067f16;

    /* LAB_8c067f0e */
    r3 = rd32(r5);
    r5 += 4;
    if (r0 == r1) goto LAB_8c067ee4;

LAB_8c067f14:
    r5 -= 4;

LAB_8c067f16:
    r5 -= 4;
    r1 = rd8s(r5);
    r5 += 1;
    r4 -= 4;
    r0 = rd8s(r4);
    r4 += 1;
    if (r1 == 0) goto LAB_8c067f42;

    /* LAB_8c067f22 */
    if (r0 != r1) goto LAB_8c067f42;

    /* LAB_8c067f26 */
    r1 = rd8s(r5);
    r5 += 1;
    r0 = rd8s(r4);
    r4 += 1;
    if (r1 == 0) goto LAB_8c067f42;

    /* LAB_8c067f2e */
    if (r0 != r1) goto LAB_8c067f42;

    /* LAB_8c067f32 */
    r1 = rd8s(r5);
    r5 += 1;
    r0 = rd8s(r4);
    r4 += 1;
    if (r1 == 0) goto LAB_8c067f42;

    /* LAB_8c067f3a */
    if (r0 != r1) goto LAB_8c067f42;

    /* LAB_8c067f3e */
    r0 = rd8s(r4);
    r4 += 1;
    r1 = rd8s(r5);
    r5 += 1;

LAB_8c067f42:
    return (s32)(r0 - r1);
}
