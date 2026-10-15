#include "tc_rt.h"

static TcArgs mk_args(u32 r4, u32 r5, u32 r6, u32 r7, u32 r0, u32 r1)
{
    TcArgs a = {{r4, r5, r6, r7},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {r0, r1, 0u, 0u}};
    return a;
}

void fn_8c0761f6(s32 param_1, s32 param_2, s32 param_3)
{
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    TcArgs a;
    u32 ptr;
    u32 inc;
    u32 cnt;
    u32 n;
    u32 v;
    u32 base;
    u32 r3a;

    /* 8c0761f6 .. 8c076226 */
    if (p2 != 0u) {
        a = mk_args(p2, p1, 0u, 0u, 0u, 0u);
        if (tc_call(0x8c067ed8u, &a) != 0u) {
            goto L226;
        }
    }
    /* 8c076214 */
    if (p3 == 0u) {
        return;
    }
    /* 8c076218 */
    a = mk_args(p3, p1 + 256u, 0u, 0u, 0u, 0u);
    if (tc_call(0x8c067ed8u, &a) == 0u) {
        return;
    }
L226:
    /* 8c076226 */
    a = mk_args(p2, 0u, 0u, 0u, 0u, 0u);
    if (tc_call(0x8c04d170u, &a) == 0u) {
        return;
    }
    /* 8c076230 */
    if (p2 != 0u) {
        a = mk_args(0u, 0u, 0u, 0u, p1, p2);
        (void)tc_call(0x8c067e88u, &a);
    }
    /* 8c07623c */
    if (p3 != 0u) {
        a = mk_args(0u, 0u, 0u, 0u, p1 + 256u, p3);
        (void)tc_call(0x8c067e88u, &a);
    }

    /* 8c07624a: clear the block fields, set 0x224 = -1 */
    wr32(p1 + 0x220u, 0u);
    wr32(p1 + 0x200u, 0u);
    wr32(p1 + 0x204u, 0u);
    wr32(p1 + 0x208u, 0u);
    wr32(p1 + 0x20cu, 0u);
    wr32(p1 + 0x224u, 0xffffffffu);

    /* 8c07626a */
    if ((rd32(p1 + 0x21cu) & 4u) != 0u) {
        a = mk_args(p1, 0u, 0u, 0u, 0u, 0u);
        (void)tc_call(0x8c075ec8u, &a);
    }
    /* 8c076274 */
    if ((rd32(p1 + 0x21cu) & 2u) != 0u) {
        a = mk_args(p1, 0u, 0u, 0u, 0u, 0u);
        (void)tc_call(0x8c075b4cu, &a);
    }

    /* 8c07627e */
    ptr = rd32(p1 + 0x240u);            /* r4 after the mul.l (r6 = 0) */
    inc = rd32(p1 + 0x234u);            /* r7 after the mul.l (r6 = 0) */
    base = rd32(p1 + 0x230u);           /* r3 */
    wr32(base + 4u, ptr);
    cnt = rd32(p1 + 0x200u);

    /* 8c0762b0 */
    if ((s32)cnt > 0) {
        n = cnt;
        do {
            v = rd32(ptr);
            n = n - 1u;
            v = v + inc;
            wr32(ptr, v);
            ptr = ptr + 4u;
        } while ((s32)n > 0);
    }

    /* 8c0762c2 */
    cnt = rd32(p1 + 0x200u);
    a = mk_args(rd32(p1 + 0x22cu), rd32(p1 + 0x228u), cnt, 0u, 0u, 0u);
    (void)tc_call(0x8c076cfau, &a);

    /* 8c0762d2 */
    r3a = rd32(p1 + 0x24cu);
    a = mk_args(rd32(p1 + 0x230u), r3a, 0u, 0u, 0u, 0u);
    (void)tc_call(0x8c076daau, &a);

    /* 8c0762ec: tail call with r4 = p1 */
    a = mk_args(p1, 0u, 0u, 0u, 0u, 0u);
    (void)tc_call(0x8c0760a4u, &a);
    return;
}
