#include "tc_rt.h"

static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs t = {0};
    t.r[0] = r4;
    t.r[1] = r5;
    t.r[2] = r6;
    t.r[3] = r7;
    return tc_call(target, &t);
}

s32 fn_8c08ea7c(s32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    u32 p = (u32)param_1;   /* r14 */
    u32 a = param_2;        /* r12 */
    u32 b = param_3;        /* r11 */
    u32 c = (u32)param_4;   /* r9 */
    u32 f = 0x8cffdfd8u;    /* r15 after the prologue (frame of 40 bytes) */
    u32 t = 0u;
    u32 q = 0u;
    u32 r13 = 0u;

    t = call_r(0x8c097186u, rd32(p + 0x6cu), f + 4u, 8u, c);
    if (t == 8u) {
        goto L_eab4;
    }
    if ((s32)t >= 0) {
        return 0;
    }
    return (s32)t;

L_eab4:
    q = rd32(f + 4u);
    wr32(a, q);
    r13 = rd32(f + 8u);
    if (q != 0x5453494cu) {
        goto L_eb68;
    }

    t = call_r(0x8c097186u, rd32(p + 0x6cu), a, 4u, c);
    if (t == 4u) {
        goto L_eadc;
    }
    if ((s32)t >= 0) {
        return 0;
    }
    return (s32)t;

L_eadc:
    r13 = r13 - 4u;
    if (rd32(a) != 0x69766f6du) {
        goto L_eb68;
    }

    if ((rd32(p + 0x80u) & 0x10000u) != 0u) {
        wr32(p + 0xc4u, 4u);
    } else {
        t = call_r(0x8c09733au, rd32(p + 0x6cu), 0u, 1u, c);
        wr32(p + 0xc4u, t);
    }

    q = rd32(p + 0xc0u);
    wr32(f, q);
    t = rd32(q + 0x10u);
    if (t == 5u || t == 7u) {
        wr32(a, 0x31786469u);
        return 4;
    }
    q = rd32(p + 0xc0u);
    if (rd32(q + 0x44u) != 0u) {
        return 0;
    }

    t = call_r(0x8c09733au, rd32(p + 0x6cu), r13, 1u, c);
    return (s32)call_r(0x8c08ea7cu, p, a, b, c);

L_eb68:
    if (rd32(a) == 0x31786469u) {
        return (s32)r13;
    }
    if (rd32(a) == 0x78646469u) {
        return (s32)r13;
    }
    if (rd32(a) != 0x4b4e554au) {
        goto L_eba6;
    }

    t = call_r(0x8c097186u, rd32(p + 0x6cu), b, r13, c);
    if (t == r13) {
        return (s32)call_r(0x8c08ea7cu, p, a, b, c);
    }
    if ((s32)t >= 0) {
        return 0;
    }
    return (s32)t;

L_eba6:
    if ((s32)r13 > (s32)c) {
        return 0;
    }
    t = call_r(0x8c097186u, rd32(p + 0x6cu), b, r13, c);
    if (t == r13) {
        return (s32)r13;
    }
    if ((s32)t >= 0) {
        return 0;
    }
    return (s32)t;
}
