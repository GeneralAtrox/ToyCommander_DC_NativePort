#include "tc_rt.h"

/* Calls 0x8c0702b0 with r4..r7. */
static void call_b0(u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    (void)tc_call(0x8c0702b0u, &a);
}

/* Calls 0x8c075810 with r4, r5 and fr4. */
static void call_810(u32 a4, u32 a5, f32 f4)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.fr[0] = f4;
    (void)tc_call(0x8c075810u, &a);
}

/* Calls 0x8c075850 with no arguments. */
static void call_850(void)
{
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)tc_call(0x8c075850u, &a);
}

s32 fn_8c0703f4(s32 param_1, s32 param_2, f32 param_fr4)
{
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r12;
    u32 r13;

    /* prologue: push r13, r12, r11, r10, r9, r8, PR; sp = 0x8cffe000 - 0x1c; local at sp */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    wr32(0x8cffdfe4u, 0u); /* sts.l PR: the entry PR is not visible to this function */
    wr32(0x8cffdfe0u, (u32)param_2); /* mov.l r5,@r15 */

    r9 = rd32(0x8c110da8u);
    r12 = rd32(0x8c110db0u);
    r13 = rd32(0x8c110decu);
    r8 = rd32(0x8c110de4u);

    if (param_1 == 2) {
        /* L450 */
        call_810(r13, r12, param_fr4);
        r5 = rd32(0x8c110dacu);
        r6 = rd32(0x8c110decu);
        r7 = rd32(0x8c110db0u);
        r4 = rd32(0x8c110de8u);
        call_b0(r4, r5, r6, r7);
        if (rd32(0x8cffdfe0u) == 0u) {
            call_850();
        }
        return (s32)rd32(0x8cffdfe0u);
    }

    if (param_1 == 3) {
        /* L476 */
        call_b0(r8, r9, r13, r12);
        r5 = rd32(0x8c110dacu);
        r6 = rd32(0x8c110decu);
        r7 = rd32(0x8c110db0u);
        r4 = rd32(0x8c110de8u);
        call_b0(r4, r5, r6, r7);
        r5 = rd32(0x8c110db0u);
        r4 = rd32(0x8c110decu);
        call_810(r4, r5, param_fr4);
        return (s32)rd32(0x8cffdfe0u);
    }

    if (param_1 == 4) {
        /* L49a */
        call_b0(r13, r12, r8, r9);
        if (rd32(0x8cffdfe0u) == 0u) {
            call_850();
        }
        /* L4b0 */
        r5 = rd32(0x8c110db0u);
        r6 = rd32(0x8c110de8u);
        r7 = rd32(0x8c110dacu);
        r4 = rd32(0x8c110decu);
        call_b0(r4, r5, r6, r7);
        return (s32)rd32(0x8cffdfe0u);
    }

    if (param_1 == 5) {
        /* L4c2 */
        r6 = rd32(0x8c110de8u);
        r7 = rd32(0x8c110dacu);
        call_b0(r13, r12, r6, r7);
        return (s32)rd32(0x8cffdfe0u);
    }

    if (param_1 == 6) {
        /* L4d4 */
        call_b0(r13, r12, r8, r9);
        return 1;
    }

    /* L42e: default */
    call_b0(r8, r9, r13, r12);
    if (rd32(0x8cffdfe0u) == 0u) {
        call_850();
    }
    /* L444 */
    r5 = rd32(0x8c110db0u);
    r4 = rd32(0x8c110decu);
    call_810(r4, r5, param_fr4);
    return (s32)rd32(0x8cffdfe0u);
}
