#include "tc_rt.h"

/* fcmp/gt fr3,fr0 with fr3 = 0.0 and FPSCR.DN=1: T = (fr0 > 0), a denormal operand counts as zero.
 * Positive normal values (>= FLT_MIN) are true; NaN, zero, negatives and denormals are false. */
static u32 fgt0(f32 x)
{
    if (x >= 1.17549435e-38f) {
        return 1u;
    }
    return 0u;
}

/* jsr with r4 = r4 only (integer result unused). */
static void call_r4(u32 target, u32 r4)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4;
    (void)tc_call(target, &a);
}

/* jsr with r4 only, float result in fr0 (unused by the caller). */
static void callf_r4(u32 target, u32 r4)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4;
    (void)tc_callf(target, &a);
}

/* jsr with r4, r5, float result in fr0. */
static f32 callf_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4;
    a.r[1] = r5;
    return tc_callf(target, &a);
}

u32 fn_8c07f350(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6)
{
    /* r15 at entry is 0x8cffe000; the function's locals sit at r15 - 0x28 after its prologue. */
    u32 fp = 0x8cffe000u - 0x28u;
    f32 f0;

    wr32(fp, param_2);
    wr32(fp + 4u, param_4);
    wr32(fp + 8u, param_3);

    /* block 1 */
    call_r4(0x8c063588u, param_3);
    call_r4(0x8c063606u, param_2);
    callf_r4(0x8c061238u, param_6);
    f0 = callf_r4_r5(0x8c061280u, param_1, param_2);
    if (fgt0(f0) != 0u) {
        return 0u;
    }

    /* block 2 */
    call_r4(0x8c063588u, param_4);
    call_r4(0x8c063606u, param_3);
    callf_r4(0x8c061238u, param_6);
    f0 = callf_r4_r5(0x8c061280u, param_1, param_3);
    if (fgt0(f0) != 0u) {
        return 0u;
    }

    /* block 3 */
    call_r4(0x8c063588u, param_5);
    call_r4(0x8c063606u, param_4);
    callf_r4(0x8c061238u, param_6);
    f0 = callf_r4_r5(0x8c061280u, param_1, param_4);
    if (fgt0(f0) != 0u) {
        return 0u;
    }

    /* block 4 */
    call_r4(0x8c063588u, param_2);
    call_r4(0x8c063606u, param_5);
    callf_r4(0x8c061238u, param_6);
    f0 = callf_r4_r5(0x8c061280u, param_1, param_5);
    if (fgt0(f0) != 0u) {
        return 0u;
    }

    return 1u;
}
