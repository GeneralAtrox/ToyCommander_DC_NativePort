#include "tc_rt.h"

/* float FPUL,FRn of an unsigned value: signed convert, then +2^32 when the sign bit is set. */
static f32 sh4_utof(u32 v)
{
    f32 f = (f32)(s32)v;
    if ((s32)v < 0) {
        f = f + 4294967296.0f;
    }
    return f;
}

/* Form A: dst = F + t * (dst - F), F = table float at e+off. */
static void blend_a(u32 dst, u32 e, u32 off, f32 t)
{
    f32 cur = rdf32(dst);
    f32 fv = rdf32(e + off);
    f32 d = cur - fv;
    wrf32(dst, fv + t * d);
}

/* Form B: dst = dst + t * (F - dst), F = table float at e+off. */
static void blend_b(u32 dst, u32 e, u32 off, f32 t)
{
    f32 cur = rdf32(dst);
    f32 fv = rdf32(e + off);
    f32 d = fv - cur;
    wrf32(dst, cur + t * d);
}

/* dst = (f32)I7 + t * (f32)(OLD - I7), truncated to int, stored to dst. */
static void blend_pi(u32 dst, u32 e, f32 t)
{
    u32 i7 = rd32(e + 0x1c);
    u32 old = rd32(dst);
    f32 fa = (f32)(s32)i7;
    f32 fb = (f32)(s32)(old - i7);
    fa = fa + t * fb;
    wr32(dst, (u32)sh4_ftrc(fa));
}

/* dst = OLD + trunc(((f32)(I7 - OLD)) * t). */
static void blend_q(u32 dst, u32 e, f32 t)
{
    u32 i7 = rd32(e + 0x1c);
    u32 old = rd32(dst);
    f32 d = (f32)(s32)(i7 - old);
    d = d * t;
    wr32(dst, old + (u32)sh4_ftrc(d));
}

s32 fn_8c0295f6(s32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_6, u32 param_7, u32 param_8, f32 param_fr4)
{
    u32 e;
    u32 flag;
    u32 counter;
    u32 uval;
    u32 period;
    u32 mode;
    u32 tog;
    f32 fa;
    f32 fb;
    f32 t;
    f32 a;
    f32 g;
    f32 f2;
    f32 f3;
    f32 f5;
    f32 cur;

    wr32(param_8, 1);
    if (param_r4 < 0) {
        return 1;
    }
    e = 0x8c0c892cu + (u32)param_r4 * 0x38u;
    if (rd32(e + 0x4) == 0) {
        return 1;
    }
    flag = rd32(0x8c0a5a6cu) & 0x8u;
    counter = rd32(0x8c0a76c4u);
    uval = counter - rd32(e);
    mode = rd32(e + 0x20);

    if (mode == 0) {
        fa = sh4_utof(uval);
        fb = sh4_utof(rd32(e + 0x4));
        t = fa / fb;
        period = rd32(e + 0x4);
        if (flag != 0) {
            if (uval > period) {
                wrf32(param_r5, rdf32(e + 0xc));
                wrf32(param_r6, rdf32(e + 0x10));
                wrf32(param_r7, rdf32(e + 0x14));
                wrf32(param_6, rdf32(e + 0x18));
                wr32(param_7, rd32(e + 0x1c));
                return 1;
            }
            wr32(param_8, 0);
            blend_b(param_r5, e, 0xc, t);
            blend_b(param_r6, e, 0x10, t);
            blend_b(param_r7, e, 0x14, t);
            blend_b(param_6, e, 0x18, t);
            blend_q(param_7, e, t);
            return 1;
        }
        if (uval >= period) {
            return 1;
        }
        wr32(param_8, 0);
        blend_a(param_r5, e, 0xc, t);
        blend_a(param_r6, e, 0x10, t);
        blend_a(param_r7, e, 0x14, t);
        blend_a(param_6, e, 0x18, t);
        blend_pi(param_7, e, t);
        return 1;
    }

    if (mode == 1) {
        period = rd32(e + 0x4);
        if (uval > period) {
            wr32(e, counter);
            tog = (rd32(e + 0x8) == 0) ? 1u : 0u;
            wr32(e + 0x8, tog);
        }
        return (s32)rd32(e + 0x8);
    }

    if (mode == 2) {
        period = rd32(e + 0x4);
        if (period == 0) {
            return 1;
        }
        if (uval > period) {
            uval = 0;
            wr32(e, counter);
            tog = (rd32(e + 0x8) == 0) ? 1u : 0u;
            wr32(e + 0x8, tog);
        }
        wr32(param_8, 0);
        fa = sh4_utof(uval);
        fb = sh4_utof(rd32(e + 0x4));
        t = fa / fb;
        if (rd32(e + 0x8) == 0) {
            blend_b(param_r5, e, 0xc, t);
            blend_b(param_r6, e, 0x10, t);
            blend_b(param_r7, e, 0x14, t);
            blend_b(param_6, e, 0x18, t);
            blend_q(param_7, e, t);
        } else {
            blend_a(param_r5, e, 0xc, t);
            blend_a(param_r6, e, 0x10, t);
            blend_a(param_r7, e, 0x14, t);
            blend_a(param_6, e, 0x18, t);
            blend_pi(param_7, e, t);
        }
        return 1;
    }

    if (mode == 3) {
        period = rd32(e + 0x4);
        if (period == 0) {
            return 1;
        }
        if (flag != 0) {
            return 1;
        }
        if (uval > period) {
            uval = 0;
            wr32(e, counter);
            tog = (rd32(e + 0x8) == 0) ? 1u : 0u;
            wr32(e + 0x8, tog);
        }
        wr32(param_8, 0);
        fa = sh4_utof(uval);
        fb = sh4_utof(rd32(e + 0x4));
        t = fa / fb;
        a = param_fr4 * rdf32(param_6);
        g = rdf32(0x8c0fc430u);
        f2 = g + a;
        f5 = f2 * t;
        if (rd32(e + 0x1c) != 0) {
            cur = rdf32(param_r5);
            cur = cur + f5;
            wrf32(param_r5, cur);
            g = rdf32(0x8c0fc430u);
            f2 = g + a;
            if (cur > f2) {
                f3 = rdf32(0x8c0fc430u);
                f2 = rdf32(param_r5);
                f3 = f3 + a;
                wrf32(param_r5, f2 - f3);
            }
            return 1;
        }
        cur = rdf32(param_r5);
        f3 = cur - f5;
        wrf32(param_r5, f3);
        f2 = -a;
        if (!(f2 > f3)) {
            return 1;
        }
        g = rdf32(0x8c0fc430u);
        cur = rdf32(param_r5);
        g = g + a;
        wrf32(param_r5, cur + g);
        return 1;
    }

    return 1;
}
