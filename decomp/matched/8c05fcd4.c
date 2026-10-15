#include "tc_rt.h"

/* fabs for the single comparison the original makes against 1.0. */
static f32 sh4_fabs_f32(f32 x)
{
    return x < 0.0f ? -x : x;
}

/* Copies the 7-word record at src to dst, in the order the original reads and writes. */
static void copy_rec7(u32 dst, u32 src)
{
    u32 a;
    u32 b;

    a = rd32(src);
    b = rd32(src + 4);
    wr32(dst, a);
    wr32(dst + 4, b);
    a = rd32(src + 8);
    b = rd32(src + 12);
    wr32(dst + 8, a);
    wr32(dst + 12, b);
    a = rd32(src + 16);
    b = rd32(src + 20);
    wr32(dst + 16, a);
    wr32(dst + 20, b);
    a = rd32(src + 24);
    wr32(dst + 24, a);
}

u32 fn_8c05fcd4(u32 param_r4, u32 param_r5, u32 param_r6, s32 param_r7)
{
    TcArgs a;
    /* Stack frame base (r15 after the prologue). It lives in guest memory because the callees get pointers into it. */
    u32 sp = 0x8cffdfa0u;
    u32 r7 = (u32)param_r7;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 r13 = param_r4;
    u32 r9 = 0;
    u32 r11;
    u32 r12 = 0;
    s32 r10;
    u32 n;
    u32 idx;
    u32 fp;
    u32 cond;
    u32 tmp;
    f32 f0;
    f32 f2;
    f32 f3;
    f32 f4;

    wr32(sp + 0x00, r5);
    n = rd32(rd32(r7 + 0x34) + 0x38);
    wr32(sp + 0x34, r5);
    wr32(sp + 0x24, rd32(r7 + 0x3c));
    wr32(sp + 0x38, rd32(r6));
    wr32(sp + 0x3c, rd32(r6 + 4));
    wr32(sp + 0x40, rd32(r6 + 8));
    wr32(sp + 0x28, rd32(r7 + 0x24));
    wr32(sp + 0x2c, rd32(r7 + 0x28));
    wr32(sp + 0x30, rd32(r7 + 0x2c));

    if (n != 0) {
        a.r[0] = rd32(sp + 0x24);
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        wr32(sp + 0x24, tc_call(0x8c05b424u, &a));
        r11 = n;
    } else {
        r11 = 1;
    }

    r10 = (s32)r11;
    wrf32(r13 + 0x18, rdf32(0x8c0a0ee4u));
    wr32(sp + 4, ((u32)rd8(rd32(sp))) << 2);
    r11 = 1;

    if (r10 > 0) {
        do {
            idx = ((u32)rd8(rd32(sp + 0x24))) | rd32(sp + 4);
            fp = rd32(0x8c0a7c30u + (idx << 2));
            wr32(sp, fp);
            r5 = sp + 0x34;
            r6 = sp + 0x24;
            a.r[0] = sp + 8;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            cond = tc_call(fp, &a);

            if (cond != 0) {
                u32 taken = 0;

                r9 = r11;
                f3 = rdf32(r13 + 0x18);
                f2 = rdf32(sp + 0x20);
                f2 = f2 - f3;
                f3 = 1.0f;
                f2 = sh4_fabs_f32(f2);
                if (f3 > f2) {
                    r5 = r13 + 0xc;
                    a.r[0] = sp + 0x14;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    f0 = tc_callf(0x8c0612ccu, &a);
                    wrf32(sp - 4, f0);

                    a.r[0] = 1024;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    f0 = tc_callf(0x8c0611c8u, &a);
                    f3 = rdf32(sp - 4);
                    if (f3 > f0) {
                        f3 = rdf32(r13 + 0x18);
                        f2 = rdf32(sp + 0x20);
                        if (f3 > f2) {
                            copy_rec7(r13, sp + 8);
                        }
                        r5 = sp + 8;
                        a.r[0] = r13;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        (void)tc_call(0x8c05d586u, &a);
                        r12 += 1;
                        taken = 1;
                    }
                }
                if (taken == 0) {
                    f3 = rdf32(r13 + 0x18);
                    f2 = rdf32(sp + 0x20);
                    if (f3 > f2) {
                        r12 = r11;
                        copy_rec7(r13, sp + 8);
                    }
                }
            }

            a.r[0] = rd32(sp + 0x24);
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            tmp = tc_call(0x8c05b424u, &a);
            r10 -= 1;
            wr32(sp + 0x24, tmp);
        } while (r10 > 0);
    }

    if (r12 != 0) {
        f4 = 1.0f;
        f3 = (f32)(s32)r12;
        f4 = f4 / f3;
        a.r[0] = r13;
        a.r[1] = r13;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = f4;
        (void)tc_call(0x8c05d54cu, &a);
    }

    return r9;
}
