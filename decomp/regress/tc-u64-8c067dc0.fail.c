#include "tc_rt.h"

/* FAIL fixture: the high word (r1, the quotient bits rotcl leaves) is dropped: a u64 result in r0:r1 returned as if
 * it were a u32 in r0 (RETX differs). */

/* One SH-4 DIV1 step: rn = (rn << 1 | T) -/+ rm, subtract when Q == M, add otherwise.
 * Q is the new sign of the partial remainder, T = (Q == M) becomes the quotient bit. */
static u32 div1_step(u32 rn, u32 rm, u32 m, u32 *q, u32 *t)
{
    u32 msb = rn >> 31;
    u32 x = (rn << 1) | *t;
    u32 r;
    u32 c;

    if (*q == m) {
        r = x - rm;
        c = (x < rm) ? 1u : 0u;
    } else {
        r = x + rm;
        c = (r < x) ? 1u : 0u;
    }
    *q = msb ^ m ^ c;
    *t = (*q == m) ? 1u : 0u;
    return r;
}

u64 fn_8c067dc0(u32 param_r0, u32 param_r1)
{
    u32 r0 = param_r0;
    u32 r1 = param_r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 q;
    u32 m;
    u32 t;
    u32 tt;
    u32 k;

    if (r0 == 0) {
        wr32(0x8c1129f4u, 0x44eu);
        return (u64)0x8c1129f4u << 32;
    }

    /* div0s r2,r1 with r2 = 0: Q = msb(r1), M = 0, T = Q */
    q = r1 >> 31;
    m = 0;
    t = q ^ m;
    /* movt r4 */
    r4 = t;
    /* subc r3,r3: r3 = -T, T unchanged */
    r3 = 0u - t;
    /* subc r2,r1 with r2 = 0: r1 = r1 - T (T is redefined by the next div0s) */
    r1 = r1 - t;

    /* div0s r0,r3 */
    q = r3 >> 31;
    m = r0 >> 31;
    t = q ^ m;
    /* 32 x (rotcl r1; div1 r0,r3) */
    for (k = 0; k < 32; k++) {
        tt = r1 >> 31;
        r1 = (r1 << 1) | t;
        t = tt;
        r3 = div1_step(r3, r0, m, &q, &t);
    }

    /* div0s r2,r3 with r2 = 0: T = msb(r3) */
    q = r3 >> 31;
    m = 0;
    t = q ^ m;
    /* movt r2; xor r4,r2; rotcr r2 (T = new lsb of r2) */
    r2 = t;
    r2 = r2 ^ r4;
    t = r2 & 1u;
    if (t != 0) {
        /* div0s r0,r3 */
        q = r3 >> 31;
        m = r0 >> 31;
        t = q ^ m;
        /* shar r3 */
        t = r3 & 1u;
        r3 = (u32)((s32)r3 >> 1);
        /* div1 r0,r3 */
        r3 = div1_step(r3, r0, m, &q, &t);
    }

    /* add r4,r3; mov r3,r0 */
    r3 = r3 + r4;
    r0 = r3;
    return (u64)r0;
}
