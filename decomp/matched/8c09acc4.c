#include "tc_rt.h"

static u32 ld16s(u32 addr)
{
    return (u32)(s32)(s16)rd16(addr);
}

static u32 ld8s(u32 addr)
{
    return (u32)(s32)(s8)rd8(addr);
}

static u32 clamp58(u32 v)
{
    s32 sv = (s32)v;
    if (sv < 0) {
        return 0u;
    }
    if (sv > 0x58) {
        return 0x58u;
    }
    return v;
}

/* ((coef * t0) + t1) >> 3, coef = s16 at tab + 2*c + 0x40, t0 = s8 at tab + ix, t1 = s8 at tab + ix + 1 */
static u32 pred_delta(u32 tab, u32 ix, u32 c)
{
    s32 coef = (s32)(s16)rd16(tab + c * 2u + 0x40u);
    s32 t0 = (s32)(s8)rd8(tab + ix);
    s32 t1 = (s32)(s8)rd8(tab + ix + 1u);
    return (u32)((coef * t0 + t1) >> 3);
}

s32 fn_8c09acc4(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, s32 param_8, u32 param_9, u32 param_10, u32 param_11)
{
    const u32 tab = 0x8c0b0240u;
    s32 cnt = param_1;
    u32 src = param_2;
    u32 dst3 = param_3;
    u32 dst4 = param_4;
    s32 flag = param_8;
    u32 g = param_9;
    u32 a = ld16s(param_5);
    u32 b = ld16s(param_5 + 2u);
    u32 c = ld16s(param_6);
    u32 d = ld16s(param_6 + 2u);
    u32 e = ld16s(param_7);
    u32 f = ld16s(param_11);
    u32 ix;
    u32 da;
    u32 t;

    if (flag == 0) {
        goto L_ada4;
    }

L_acf4:
    e = ld8s(src);
    src += 1u;
    ix = (e & 0xfu) * 4u;
    da = pred_delta(tab, ix, c);
    t = ld8s(tab + ix + 2u);
    c = clamp58(c + t);
    a += da;
    if ((g & 1u) != 0u) {
        flag = 0;
    } else {
        ix = (e & 0xf0u) >> 2;
        da = pred_delta(tab, ix, d);
        t = ld8s(tab + ix + 2u);
        d = clamp58(d + t);
        b += da;
        f = (u32)(s32)(s16)(u16)((f + b) >> 1);
    }
    goto L_tail;

L_ada4:
    ix = (e & 0xf0u) >> 2;
    da = pred_delta(tab, ix, c);
    t = ld8s(tab + ix + 2u);
    c = clamp58(c + t);
    a += da;
    if ((g & 1u) != 0u) {
        flag = 1;
    } else {
        e = ld8s(src);
        src += 1u;
        ix = (e & 0xfu) * 4u;
        da = pred_delta(tab, ix, d);
        t = ld8s(tab + ix + 2u);
        d = clamp58(d + t);
        b += da;
        f = (u32)(s32)(s16)(u16)((f + b) >> 1);
    }

L_tail:
    a += f;
    wr16(dst3, (u16)a);
    dst3 += 2u;
    a -= f;
    a -= f;
    cnt -= 1;
    wr16(dst4, (u16)a);
    a += f;
    dst4 += 2u;
    f = b;
    if (cnt == 0) {
        goto L_exit;
    }
    g += 1u;
    if (flag != 0) {
        goto L_acf4;
    }
    goto L_ada4;

L_exit:
    wr16(param_5 + 2u, (u16)b);
    wr16(param_5, (u16)a);
    wr16(param_6 + 2u, (u16)d);
    wr16(param_6, (u16)c);
    wr16(param_6, (u16)c);
    wr16(param_7, (u16)e);
    wr32(param_10, src);
    wr16(param_11, (u16)f);
    return flag;
}
