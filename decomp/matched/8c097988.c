#include "tc_rt.h"

u32 fn_8c097988(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 P = param_1;      /* r13: state block */
    u32 o1 = param_2;     /* r9: u16 output pointer */
    u32 o2 = param_3;     /* r10: second u16 output pointer (0 = none) */
    u32 cnt = param_4;    /* r11: remaining count */
    u32 saved4 = param_4; /* [r15+0] */
    u32 loc4 = 0;         /* [r15+4] */
    u32 r14 = 0;
    u32 r8 = 0;
    u32 old = 0;
    u32 b = 0;
    u32 r2v = 0;
    u32 a1 = 0;
    u32 a2 = 0;
    u32 c = 0;
    u32 r5v = 0;
    u32 r7v = 0;
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };

    for (;;) {
        if (rd32(P + 0x2c) != 0) {
            /* 8c0979ac */
            r2v = rd32(P + 0x4) + (rd32(P + 0x18) << 2);
            wr32(P + 0x4, r2v);
            if ((s32)r2v > (s32)rd32(P + 0x8)) {
                return saved4 - cnt;
            }
            /* 8c0979c4: byte -> u16 at P+0x24 */
            old = rd32(P);
            wr32(P, old + 1);
            wr16(P + 0x24, (u16)rd8(old));
            /* byte -> high half of u16 at P+0x24 */
            old = rd32(P);
            wr32(P, old + 1);
            b = (u32)rd8(old);
            wr16(P + 0x24, (u16)(rd16(P + 0x24) | (b << 8)));
            /* byte -> u16 at P+0x28 */
            old = rd32(P);
            wr32(P, old + 1);
            wr16(P + 0x28, (u16)rd8(old));
            /* skip one byte */
            wr32(P, rd32(P) + 1);

            r7v = (u32)(s32)(s16)rd16(P + 0x24);
            wr16(o1, (u16)r7v);
            o1 += 2;
            if (o2 != 0) {
                /* 8c097a14 */
                old = rd32(P);
                wr32(P, old + 1);
                wr16(P + 0x26, (u16)rd8(old));
                old = rd32(P);
                wr32(P, old + 1);
                b = (u32)rd8(old);
                wr16(P + 0x26, (u16)(rd16(P + 0x26) | (b << 8)));
                old = rd32(P);
                wr32(P, old + 1);
                wr16(P + 0x2a, (u16)rd8(old));
                /* skip one byte */
                wr32(P, rd32(P) + 1);
                wr16(o2, (u16)rd16(P + 0x26));
                o2 += 2;
            } else {
                /* 8c097a58 */
                wr16(P + 0x34, 1);
            }
            cnt -= 1;
            wr32(P + 0x2c, 0);
            wr32(P + 0x30, 1);
            if ((s32)cnt <= 0) {
                return saved4;
            }
        }

        /* 8c097a68 */
        r14 = rd32(P + 0x20) - rd32(P + 0x30);
        if ((s32)cnt >= (s32)r14) {
            /* 8c097a7c */
            wr32(P + 0x2c, 1);
        } else {
            /* 8c097a72 */
            r14 = cnt;
            wr32(P + 0x30, rd32(P + 0x30) + cnt);
        }
        /* 8c097a7e */
        r8 = r14 << 1;
        cnt -= r14;
        if (o2 == 0) {
            /* 8c097ab4 */
            a1 = (u32)(s32)(s16)rd16(P + 0x34) + r14;
            c = ((s32)a1 < 0) ? 1u : 0u;
            wr32(P + 0x4, rd32(P + 0x4) + (u32)(((s32)(a1 + c)) >> 1));
            r7v = (u32)(s32)(s16)rd16(P + 0x34);
            r5v = rd32(P);
            a2 = r7v + r14;
            c = ((s32)a2 < 0) ? 1u : 0u;
            loc4 = r5v + (u32)(((s32)(a2 + c)) >> 1);
            args.r[0] = r14;
            args.r[1] = r5v;
            args.r[2] = o1;
            args.r[3] = r7v;
            args.s[0] = P + 0x24;
            args.s[1] = P + 0x28;
            args.s[2] = P + 0x36;
            (void)tc_call(0x8c09ae88, &args);
            if ((r14 & 1) != 0) {
                wr16(P + 0x34, (u16)(rd16(P + 0x34) ^ 1));
            }
            o1 += r8;
            wr32(P, loc4);
        } else {
            /* 8c097a88 */
            wr32(P + 0x4, rd32(P + 0x4) + r14);
            args.r[0] = r14;
            args.r[1] = rd32(P);
            args.r[2] = o1;
            args.r[3] = o2;
            args.s[0] = P + 0x24;
            args.s[1] = P + 0x28;
            (void)tc_call(0x8c09af40, &args);
            wr32(P, rd32(P) + r14);
            o2 += r8;
            o1 += r8;
        }
        /* 8c097b0c */
        if ((s32)cnt <= 0) {
            return saved4;
        }
    }
}
