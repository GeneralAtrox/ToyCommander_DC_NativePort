#include "tc_rt.h"

static void clear_args(TcArgs *args)
{
    u32 k;
    for (k = 0; k < 4; k++) {
        args->r[k] = 0;
        args->rlo[k] = 0;
    }
    for (k = 0; k < 8; k++) {
        args->fr[k] = 0.0f;
        args->s[k] = 0;
    }
}

void fn_8c098cb4(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args;
    u32 a;      /* r12: struct pointer */
    u32 p;      /* r14: output cursor */
    u32 cnt;    /* r8 */
    u32 step;   /* r9 */
    u32 acc;    /* r10 */
    u32 rec;    /* r13 */
    u32 l0;     /* @r15 */
    u32 l4;     /* @(4,r15) */
    u32 l8;     /* @(8,r15) */
    u32 l10;    /* @(0x10,r15) */
    u32 b;
    u32 mode;
    u32 i;
    u32 count;
    u32 w0;
    u32 ch;
    u32 flags;
    u32 v2;
    u32 cur;
    u32 t;
    u32 v;
    u32 res;

    clear_args(&args);

    a = param_1;
    p = param_2;
    cnt = param_3;
    acc = 0;
    l10 = 0;

    wr32(a + 0x44, 0);
    wr32(a + 0x50, 0);
    wr32(a + 0x38, param_2);

    mode = rd32(a + 0x10);
    if (mode == 5 || mode == 7) {
        return;
    }

    step = 65536;
    l4 = param_2 + 12;
    if ((s32)cnt > (s32)step) {
        for (;;) {
            step = (u32)(((s32)step) >> 1);
            if (!((s32)step > 0)) {
                return;
            }
            clear_args(&args);
            args.r[0] = step;
            args.r[1] = 1;
            res = tc_call(0x8c04c164, &args);
            l4 = res;
            if (res != 0) {
                break;
            }
        }
        l10 = 1;
    }

    /* 8c098d1c */
    b = rd32(a);
    (void)rd32(b + 0xb8);

    if ((s32)cnt > 0) {
        do {
            /* 8c098d28 */
            if ((s32)cnt > (s32)step) {
                l8 = step;
            } else {
                l8 = cnt;
            }
            rec = l4;
            b = rd32(a);
            clear_args(&args);
            args.r[0] = rd32(b + 0x6c);
            args.r[1] = l4;
            args.r[2] = l8;
            l0 = tc_call(0x8c097186, &args);

            /* 8c098d4a / 8c098d4e */
            if (l0 != l8 && !((s32)l0 >= 0 && (l0 & 0xf) == 0)) {
                /* 8c098d54 */
                if (l10 == 0) {
                    return;
                }
                /* 8c098d5e: tail call */
                clear_args(&args);
                args.r[0] = l4;
                (void)tc_call(0x8c04c1be, &args);
                return;
            }

            /* 8c098d88 */
            mode = rd32(a + 0x10);
            if (mode == 6 || mode == 7) {
                /* 8c098d98 */
                b = rd32(a);
                clear_args(&args);
                args.r[0] = rd32(b + 0x6c);
                args.r[1] = 1;
                (void)tc_call(0x8c097114, &args);
            }

            /* 8c098da4 */
            count = l0 >> 4;
            cnt = cnt - l0;
            i = 0;
            if ((s32)count > 0) {
                do {
                    /* 8c098db4 */
                    w0 = rd32(rec);
                    ch = w0 & 0xff;
                    if (ch >= 0x30 && ch <= 0x39) {
                        /* 8c098dc4 */
                        wr32(p + 0, rd32(rec + 8));
                        wr32(p + 4, rd32(rec + 0xc));
                        flags = rd32(rec + 4);
                        if ((flags & 0x10) != 0) {
                            wr8(p + 9, (u8)8);
                        } else {
                            wr8(p + 9, (u8)0);
                        }
                        /* 8c098de0 */
                        v2 = rd32(p + 4);
                        cur = rd32(a + 0x50);
                        if (v2 > cur) {
                            wr32(a + 0x50, rd32(p + 4));
                        }
                        /* 8c098dea */
                        w0 = rd32(rec);
                        t = w0 + 208;
                        v = t * 10 + (w0 >> 8) + 208;
                        wr8(p + 8, (u8)v);
                        /* 8c098e04 */
                        res = rd32(p + 4);
                        acc = acc + res;
                        p = p + 12;
                    }
                    /* 8c098e12 */
                    i = i + 1;
                    rec = rec + 16;
                } while ((s32)i < (s32)count);
            }
            /* 8c098e1a */
        } while ((s32)cnt > 0);
    }

    /* 8c098e1e */
    b = rd32(a);
    w0 = rd32(b + 0x68);
    if (w0 != 0) {
        b = rd32(a);
        rec = rd32(b + 0x68);
    } else {
        rec = 1;
    }

    /* 8c098e30 */
    p = p - rd32(a + 0x38);
    clear_args(&args);
    args.rlo[0] = 12;
    args.rlo[1] = p;
    res = tc_call(0x8c067d18, &args);
    wr32(a + 0x44, res);

    if (l10 != 0) {
        clear_args(&args);
        args.r[0] = l4;
        (void)tc_call(0x8c04c1be, &args);
    }

    /* 8c098e4e */
    clear_args(&args);
    args.rlo[0] = rec;
    args.rlo[1] = acc;
    res = tc_call(0x8c067c64, &args);

    v = res + 2047;
    v = (u32)(((s32)v) >> 11) << 11;
    wr32(a + 0x54, v);
    wr32(a + 0x58, rd32(a + 0x54));
    wr32(a + 0x5c, 0);
}
