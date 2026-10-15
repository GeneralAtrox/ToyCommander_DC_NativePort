#include "tc_rt.h"

static TcArgs tc_args(u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, u32 base)
{
    TcArgs a;
    u32 k;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    for (k = 1; k < 8; k++) {
        a.fr[k] = 0.0f;
    }
    for (k = 0; k < 8; k++) {
        a.s[k] = rd32(base + 4 * k);
    }
    return a;
}

void fn_8c04b724(u32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 r11 = param_r4;
    u32 sp = 0x8cffdfa8u;
    u32 r10 = 0;
    u32 r9 = 0;
    s32 r8 = 0;
    s32 r12 = 0;
    s32 R = 0;
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;

    wrf32(sp + 0x30, param_fr4);
    wr32(sp + 0x28, (u32)param_r5);
    wr32(sp + 0x34, 0);
    wr32(sp + 0x38, 1);
    if (rd32(r11) == 0) {
        wr32(sp + 0x34, 1);
        wr32(r11, rd32(0x8c0a76c4u));
    }
    wr32(sp + 0x14, 0);

L_ba1a:
    if ((s32)rd32(sp + 0x14) >= (s32)rd32(r11 + 0x74)) {
        return;
    }
    r10 = rd32(sp + 0x14) << 2;
    wr32(sp + 0x2c, r10);
    r10 = r10 + r11 + 0x7c;
    wr32(sp, 140u * rd32(sp + 0x14) + rd32(r11 + 0x78));
    r10 = rd32(r10);
    if (r10 != 0xffffffffu) goto L_b7a2;
    if (rd32(sp + 0x34) != 0) goto L_b796;
    if (rd16(r11 + 0xa) != 0) goto L_b796;
    if (rd8(rd32(sp) + 2) == 0) goto L_b796;
    goto L_ba14;

L_b796:
    {
        TcArgs a = tc_args(rd32(sp), 0, 0, 0, 0.0f, sp);
        (void)tc_call(0x8c04aed2u, &a);
    }

L_b7a2:
    {
        TcArgs a = tc_args(rd32(sp), sp + 4, sp + 0x24, 0, rdf32(r11 + 0xc), sp);
        (void)tc_call(0x8c04b328u, &a);
    }
    f3 = rdf32(sp + 0x30);
    f2 = rdf32(sp + 4);
    f2 = f2 * f3;
    wrf32(sp + 4, f2);
    if (1.0f > f2) goto L_b9fa;

    r12 = 0x40;
    if (rd32(r11 + 0x10) != 0) goto L_b7dc;
    r9 = (u32)sh4_ftrc(rdf32(sp + 4));
    goto L_b9ae;

L_b7dc:
    wrf32(sp + 0x18, 0.0f);
    r8 = 0;
    goto L_b812;

L_b7f0:
    {
        TcArgs a = tc_args(rd32(sp), r11, (u32)r8, 0, 0.0f, sp);
        f0 = tc_callf(0x8c04b3f4u, &a);
    }
    f3 = rdf32(sp + 4);
    r8 = r8 + 1;
    f3 = f3 * f0;
    f3 = rdf32(r9 + ((u32)sh4_ftrc(f3) << 2));
    f2 = rdf32(sp + 0x18);
    f2 = f2 + f3;
    wrf32(sp + 0x18, f2);

L_b812:
    r9 = 0x8c0a7350u;
    if (r8 < (s32)rd32(sp + 0x28)) goto L_b7f0;

    f4 = rdf32(0x8c04b910u);
    f3 = rdf32(sp + 0x18);
    if (f3 > f4) goto L_b82a;
    goto L_b9fa;

L_b82a:
    r8 = 0x7f;
    if (rd32(sp + 0x38) == 0) goto L_b8e4;
    wrf32(sp + 0x10, 0.0f);
    wrf32(sp + 0xc, 0.0f);
    wr32(sp + 8, 0);
    goto L_b8c6;

L_b840:
    {
        TcArgs a = tc_args(r11, rd32(sp + 8), 0, 0, 0.0f, sp);
        R = (s32)tc_call(0x8c04b438u, &a);
    }
    if (R >= 0x40) goto L_b874;
    f2 = rdf32(sp + 0xc);
    f3 = 1.0f;
    f2 = f2 + f3;
    wrf32(sp + 0xc, f2);
    if (!(R > 0)) goto L_b8c0;
    f1 = rdf32(r9 + ((u32)R << 3));
    f0 = rdf32(sp + 0x10);
    f0 = f0 + f1;
    wrf32(sp + 0x10, f0);
    goto L_b8c0;

L_b874:
    if (R != 0x40) goto L_b894;
    f3 = 1.0f;
    f2 = rdf32(sp + 0xc);
    f2 = f2 + f3;
    wrf32(sp + 0xc, f2);
    f1 = rdf32(sp + 0x10);
    f1 = f1 + f3;
    wrf32(sp + 0x10, f1);
    goto L_b8c0;

L_b894:
    f3 = 1.0f;
    f2 = rdf32(sp + 0x10);
    f2 = f2 + f3;
    wrf32(sp + 0x10, f2);
    if (R >= r8) goto L_b8c0;
    f1 = rdf32(r9 + ((u32)(128 - R) << 3));
    f0 = rdf32(sp + 0xc);
    f0 = f0 + f1;
    wrf32(sp + 0xc, f0);

L_b8c0:
    wr32(sp + 8, rd32(sp + 8) + 1);
L_b8c6:
    if ((s32)rd32(sp + 8) < (s32)rd32(sp + 0x28)) goto L_b840;

    f3 = rdf32(sp + 0x10);
    f2 = rdf32(sp + 0xc);
    if (f3 > f2) goto L_b8e0;
    wr32(sp + 8, 1);
    goto L_b8e2;

L_b8e0:
    wr32(sp + 8, 0);

L_b8e2:
    wr32(sp + 0x38, 0);

L_b8e4:
    f3 = rdf32(sp + 0xc);
    f5 = rdf32(sp + 0x18);
    f2 = rdf32(sp + 0x10);
    f5 = f5 * f3;
    f4 = rdf32(sp + 0x18);
    f4 = f4 * f2;
    if (rd32(sp + 8) == 0) goto L_b914;
    wrf32(sp + 0x1c, f5);
    wrf32(sp + 0x20, f4);
    goto L_b91c;

L_b914:
    wrf32(sp + 0x1c, f4);
    wrf32(sp + 0x20, f5);

L_b91c:
    f2 = rdf32(sp + 0x1c);
    f3 = 1.0f;
    if (f3 > f2) goto L_b92a;
    r9 = (u32)r8;
    goto L_b962;

L_b92a:
    f1 = rdf32(0x8c04ba6cu);
    if (!(f2 > f1)) goto L_b960;
    {
        TcArgs a = tc_args(0, 0, 0, 0, rdf32(sp + 0x1c), sp);
        f0 = tc_callf(0x8c082bbcu, &a);
    }
    f3 = f0;
    f2 = rdf32(0x8c04ba74u);
    f0 = rdf32(0x8c04ba78u);
    f2 = f0 * f3 + f2;
    r9 = (u32)sh4_ftrc(f2);
    if ((s32)r9 >= 0) goto L_b950;
    r9 = 0;

L_b950:
    f3 = rdf32(sp + 0x1c);
    f2 = rdf32(sp + 0x20);
    f2 = f2 / f3;
    wrf32(sp + 0x20, f2);
    goto L_b962;

L_b960:
    r9 = 0;

L_b962:
    if ((s32)r9 <= 0) goto L_b9fa;

    f2 = rdf32(sp + 0x20);
    f3 = 1.0f;
    if (!(f3 > f2)) goto L_b9ae;
    f1 = rdf32(0x8c04ba6cu);
    if (!(f2 > f1)) goto L_b98e;
    {
        TcArgs a = tc_args(0, 0, 0, 0, rdf32(sp + 0x20), sp);
        f0 = tc_callf(0x8c082bbcu, &a);
    }
    f2 = f0;
    f3 = rdf32(0x8c04ba7cu);
    f2 = f2 * f3;
    r12 = sh4_ftrc(f2);
    goto L_b992;

L_b98e:
    r12 = -0x40;

L_b992:
    if (rd32(sp + 8) == 0) goto L_b9a2;
    r12 = r12 + 0x40;
    if (r12 >= 0) goto L_b9ae;
    r12 = 0;
    goto L_b9ae;

L_b9a2:
    r12 = 0x40 - r12;
    if (!(r12 > r8)) goto L_b9ae;
    r12 = r8;

L_b9ae:
    if (r10 != 0xffffffffu) goto L_b9dc;
    {
        TcArgs a;
        u32 ea = r11 + 0x7c + rd32(sp + 0x2c);
        u32 ret;
        wr32(sp - 4, ea);
        a = tc_args(rd32(rd32(sp) + 4), r9, (u32)r12, (u32)rd8(rd32(sp) + 2), rdf32(sp + 0x24), sp - 4);
        ret = tc_call(0x8c04ac6au, &a);
        wr32(rd32(sp - 4), ret);
    }
    goto L_ba14;

L_b9dc:
    {
        TcArgs a = tc_args(r10, 0, 0, 0, rdf32(sp + 0x24), sp);
        (void)tc_callf(0x8c04ad6cu, &a);
    }
    {
        TcArgs a = tc_args(r10, r9, 0, 0, 0.0f, sp);
        (void)tc_call(0x8c04ad94u, &a);
    }
    {
        TcArgs a = tc_args(r10, (u32)r12, 0, 0, 0.0f, sp);
        (void)tc_call(0x8c04adcau, &a);
    }
    goto L_ba14;

L_b9fa:
    if (r10 == 0xffffffffu) goto L_ba14;
    {
        TcArgs a = tc_args(r10, 0, 0, 0, 0.0f, sp);
        (void)tc_call(0x8c04ad22u, &a);
    }
    wr32(r11 + 0x7c + rd32(sp + 0x2c), 0xffffffffu);

L_ba14:
    wr32(sp + 0x14, rd32(sp + 0x14) + 1);
    goto L_ba1a;
}
