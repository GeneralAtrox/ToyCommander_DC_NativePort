#include "tc_rt.h"

/* Call with r4..r7 set (r0..r3 are not inputs of these callees). */
static u32 call_r4(u32 target, u32 a4, u32 a5, u32 a6, u32 a7)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    return tc_call(target, &a);
}

/* Call of an SHC runtime helper: r4..r7 and r0..r3 at the call. */
static u32 call_shc(u32 target, u32 a4, u32 a5, u32 a6, u32 a7,
                    u32 b0, u32 b1, u32 b2, u32 b3)
{
    TcArgs a = {{0}, {0}, {0}, {0}};
    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.rlo[0] = b0;
    a.rlo[1] = b1;
    a.rlo[2] = b2;
    a.rlo[3] = b3;
    return tc_call(target, &a);
}

void fn_8c097dee(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    /* r15: 0x8cffe000 minus 8 saved registers (not observable here) minus the 0x110 frame */
    u32 sp = 0x8cffded0u;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u;
    u32 r4 = param_1, r5 = param_2, r6 = param_3, r7 = param_4;
    u32 r8 = 0u, r9 = param_4, r10 = 0u, r11 = 0xffffffffu, r12 = 0x70u;
    u32 r13 = 0u, r14 = param_1;
    u32 mac = 0u, ret = 0u, fpul = 0u, t = 0u;
    f32 fr2 = 0.0f, fr3 = 0.0f;

    wr32(sp, r5);
    wr32(sp + 4u, r6);
    wr32(sp + 8u, r11);
    if (r14 != 0u) goto L_3c;
    r2 = rd32(sp);
    if (r2 != 0u) goto L_1c;
    return;
L_1c:
    r0 = 0xc0u;
    r14 = rd32(sp);
    r14 = rd32(r0 + r14);
    goto L_46;
L_3c:
    r2 = rd32(sp);
    if (r2 != 0u) goto L_46;
    r3 = rd32(r14);
    wr32(sp, r3);
L_46:
    r2 = rd32(sp);
    if (r2 == 0u) return;
    if (r14 == 0u) return;

    /* 8c097e58 */
    r0 = 0xc0u;
    r10 = 0u;
    r1 = rd32(sp);
    wr32(r14, r1);
    r3 = rd32(sp);
    wr32(r3 + r0, r14);
    wr32(r14 + 0x180u, r10);
    r3 = rd32(r14 + 0xcu);
    wr32(r14 + 0x18u, r3);
    wr32(r14 + 0x4cu, r10);
    r3 = rd32(r14);
    r2 = rd32(sp + 4u);
    r1 = rd32(r3 + 0x68u);
    r1 = r1 - r2;
    wr32(r14 + 0x74u, r1);
    r3 = rd32(r14 + 8u);
    wr32(r14 + 0x1cu, r3);
    r2 = rd32(r14 + 0x3cu);
    r12 = 0x70u;
    if (r2 != 0u) goto L_90;
    r2 = rd32(r14 + 0x44u);
    wr32(r14 + 0x3cu, r2);
L_90:
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 == 5u) goto L_a0;
    if (r4 != 7u) goto L_2e;
L_a0:
    r5 = r10;
    r6 = r10;
    wr32(r14 + 0x1a0u, r10);
    wr32(r14 + 0x188u, r10);
    wr32(r14 + 0x18cu, r10);
    wr32(r14 + 0x1a8u, r10);
    r3 = rd32(r14);
    r2 = rd32(r3 + 4u);
    r4 = r10;
    if ((s32)r2 <= 0) goto L_ef2;
L_ebe:
    mac = r4 * r12;
    r2 = 0xd0u;
    r7 = rd32(r14);
    r3 = mac;
    r7 = r7 + r2;
    r7 = r7 + r3;
    r0 = rd32(r7);
    r3 = rd32(r7 + 0x10u);
    r5 = r5 + r3;
    if (r0 != 2u) goto L_ee8;
    mac = r4 * r12;
    r3 = 0xd0u;
    r7 = rd32(r14);
    r6 = mac;
    r3 = r7 + r3;
    r6 = r6 + r3;
    r3 = rd32(r7 + 4u);
    r1 = rd32(r6 + 0x10u);
    r1 = r1 * r3;
    r6 = r1;
L_ee8:
    r3 = rd32(r14);
    r4 = r4 + 1u;
    r2 = rd32(r3 + 4u);
    if ((s32)r4 < (s32)r2) goto L_ebe;
L_ef2:
    if ((s32)r5 >= (s32)r6) goto L_efc;
    wr32(r14 + 0x1a8u, r5);
    goto L_f00;
L_efc:
    wr32(r14 + 0x1a8u, r6);
L_f00:
    r0 = 0x1a8u;
    r1 = rd32(r14 + 0x1cu);
    r3 = rd32(r14 + 0x1a8u);
    r2 = r3;
    r3 = r3 << 1;
    r3 = r3 + r2;
    r3 = r3 << 2;
    r1 = r1 + r3;
    wr32(r14 + 0x1cu, r1);
    r3 = rd32(r14 + 0x1a8u);
    r1 = rd32(r14 + 0x18u);
    r2 = r3;
    r3 = r3 << 1;
    r3 = r3 + r2;
    r3 = r3 << 2;
    r1 = r1 - r3;
    goto L_f4c;

L_2e:
    r2 = rd32(r14 + 0x3cu);
    r1 = rd32(r14 + 0x1cu);
    r3 = r2;
    r2 = r2 << 1;
    r2 = r2 + r3;
    r2 = r2 << 2;
    r1 = r1 + r2;
    wr32(r14 + 0x1cu, r1);
    r3 = rd32(r14 + 0x3cu);
    r1 = rd32(r14 + 0x18u);
    r2 = r3;
    r3 = r3 << 1;
    r3 = r3 + r2;
    r3 = r3 << 2;
    r1 = r1 - r3;

L_f4c:
    r3 = r1;
    r4 = 0xffffffe0u;
    r3 = r3 + 0xffffffe0u;
    wr32(r14 + 0x18u, r3);
    r2 = rd32(r14 + 0x1cu);
    r2 = r2 + 0x1fu;
    r2 = r2 & r4;
    wr32(r14 + 0x1cu, r2);
    r0 = rd32(r14 + 0x10u);
    r5 = r0;
    if (r0 == 5u) goto L_f6c;
    r0 = r5;
    if (r0 != 7u) goto L_8002;
L_f6c:
    r3 = rd32(r14 + 0x50u);
    if (r3 != 0u) goto L_8002;
    r0 = rd32(r14);
    r0 = rd32(r0 + 4u);
    if (r0 != 2u) goto L_f9a;
    r5 = rd32(r14);
    r2 = 0x8c067c64u;
    r7 = rd32(r5 + 0x68u);
    r6 = rd32(r5);
    r3 = r7 << 11;
    r6 = r6 - r3;
    r1 = r6;
    r0 = r7;
    ret = call_shc(0x8c067c64u, r4, r5, r6, r7, r0, r1, r2, r3);
    r0 = ret;
    goto L_fac;
L_f9a:
    r6 = rd32(r14);
    r2 = rd32(r6 + 4u);
    r3 = rd32(r6 + 0x68u);
    mac = r2 * r3;
    r3 = 0x8c067c64u;
    r0 = mac;
    r1 = rd32(r6);
    ret = call_shc(0x8c067c64u, r4, r5, r6, r7, r0, r1, r2, r3);
    r0 = ret;

L_fac:
    r5 = r0;
    r0 = 0x98u;
    r6 = rd32(r14);
    r5 = r5 << 3;
    r3 = rd32(r6 + 0x98u);
    r0 = 0x94u;
    r2 = rd32(r6 + 0x94u);
    mac = r2 * r3;
    r3 = mac << 1;
    if (r3 >= r5) goto L_fe4;
    r0 = 0x98u;
    r5 = rd32(r14);
    r3 = rd32(r5 + 0x98u);
    r0 = 0x94u;
    r2 = rd32(r5 + 0x94u);
    r0 = 0x50u;
    mac = r2 * r3;
    r3 = mac << 1;
    wr32(r14 + 0x50u, r3);
    goto L_fe8;
L_fe4:
    wr32(r14 + 0x50u, r5);
L_fe8:
    r3 = rd32(r14 + 0xcu);
    r2 = rd32(r14 + 0x50u);
    if ((s32)r2 <= (s32)r3) goto L_8002;
    r3 = rd32(r14 + 0xcu);
    r2 = 0u;
    r1 = 0xfffff800u;
    t = ((s32)r2 > (s32)r3) ? 1u : 0u;
    r3 = r3 + t;
    r3 = (u32)(((s32)r3) >> 1);
    r3 = r3 + r1;
    wr32(r14 + 0x50u, r3);

L_8002:
    r0 = 0x50u;
    r3 = 0x7ffu;
    r1 = rd32(r14 + 0x50u);
    r2 = rd32(r14 + 0x18u);
    r1 = r1 + r3;
    r1 = r1 >> 11;
    r1 = r1 << 11;
    r4 = r4 & r2;
    r4 = r4 - r1;
    r1 = 0xfffff800u;
    r4 = r4 + r1;
    wr32(r14 + 0x14u, r4);
    r2 = rd32(sp + 4u);
    if (r2 != 0u) goto L_dc;

    /* 8c09802a */
    r2 = rd32(sp);
    r4 = rd32(r14 + 0x38u);
    r2 = rd32(r2 + 4u);
    r5 = r10;
    if ((s32)r2 <= 0) goto L_805c;
L_8036:
    mac = r5 * r12;
    r2 = 0xd0u;
    r3 = rd32(sp);
    r5 = r5 + 1u;
    r1 = r2;
    r6 = mac;
    r3 = r3 + r2;
    r3 = r3 + r6;
    wr32(r3 + 0x4cu, r11);
    r3 = rd32(sp);
    r1 = r1 + r3;
    r6 = r6 + r1;
    wr32(r6 + 0x64u, r11);
    r3 = rd32(sp);
    r1 = rd32(r3 + 4u);
    if ((s32)r5 < (s32)r1) goto L_8036;

L_805c:
    r0 = rd32(r14 + 0x10u);
    r5 = r0;
    if (r0 == 5u) goto L_806c;
    r0 = r5;
    if (r0 != 7u) goto L_80aa;
L_806c:
    r0 = 0x44u;
    r2 = rd32(r14 + 0x44u);
    if (r2 == 0u) goto L_8096;
    r3 = rd32(r14 + 0x44u);
    r5 = r10;
    if ((s32)r3 <= 0) goto L_82a0;
L_8080:
    r5 = r5 + 1u;
    wr8(r4 + 9u, (u8)(rd8(r4 + 9u) & 0xfcu));
    r3 = rd32(r14 + 0x44u);
    r4 = r4 + 0xcu;
    if ((s32)r5 < (s32)r3) goto L_8080;
    goto L_82a0;

L_8096:
    r0 = 0x1a8u;
    r6 = rd32(r14 + 0x1a8u);
    r3 = r6;
    r6 = r6 << 1;
    r6 = r6 + r3;
    r6 = r6 << 2;
    r5 = 0u;
    (void)call_r4(0x8c08ed9a, r4, r5, r6, r7);
    goto L_82a0;

L_80aa:
    r2 = rd32(r14 + 0x44u);
    r5 = r10;
    if ((s32)r2 <= 0) goto L_82a0;
    goto L_8080;

L_dc:
    r2 = 0xd0u;
    r5 = 0u;
    r13 = rd32(sp);
    r6 = 0x80u;
    r4 = 0x90u;
    r13 = r13 + r2;
    r4 = r4 + sp;
    (void)call_r4(0x8c08ed9a, r4, r5, r6, r7);
    r6 = 0x80u;
    r4 = sp;
    r5 = 0u;
    r4 = r4 + 0x10u;
    (void)call_r4(0x8c08ed9a, r4, r5, r6, r7);
    r3 = rd32(sp);
    r4 = 0u;
    r5 = rd32(sp + 4u);
    r2 = rd32(r3 + 4u);
    r5 = r5 - 1u;
    if ((s32)r2 <= 0) goto L_1a2;
L_104:
    mac = r4 * r12;
    r6 = mac + r13;
    wr32(r6 + 0x4cu, r11);
    wr32(r6 + 0x64u, r5);
    r0 = rd32(r6);
    if (r0 != 1u) goto L_198;
    r2 = rd32(sp);
    r6 = r4;
    r6 = r6 << 2;
    r0 = 0xb8u;
    r3 = 0x90u;
    r1 = rd32(r2 + 0xb8u);
    r3 = r3 + sp;
    r6 = r6 + r3;
    if ((s32)r1 <= -1) goto L_166;

    /* 8c09812c: type-1 element with index >= 0 */
    mac = r4 * r12;
    r0 = 0xb8u;
    r7 = rd32(sp);
    r2 = rd32(sp + 4u);
    r1 = mac;
    r7 = rd32(r7 + 0xb8u);
    r0 = 0x58u;
    fpul = r2;
    mac = r7 * r12;
    r1 = r1 + r13;
    r2 = rd32(r1 + 8u);
    fr3 = (f32)(s32)fpul;
    fpul = r2;
    r7 = mac;
    fr2 = (f32)(s32)fpul;
    r7 = r7 + r13;
    r2 = rd32(r7 + 0x58u);
    r0 = 0x54u;
    fpul = r2;
    fr3 = fr3 * fr2;
    r2 = rd32(r7 + 0x54u);
    fr2 = (f32)(s32)fpul;
    fpul = r2;
    fr3 = fr3 * fr2;
    fr2 = (f32)(s32)fpul;
    fr3 = fr3 / fr2;
    fpul = (u32)sh4_ftrc(fr3);
    r2 = fpul;
    goto L_168;
L_166:
    r2 = rd32(sp + 4u);
L_168:
    mac = r4 * r12;
    r1 = 0x2cu;
    wr32(r6, r2);
    r0 = mac + r13;
    r0 = (u32)rd16(r0 + r1);
    if (r0 == 1u) goto L_198;

    /* 8c09817a */
    mac = r4 * r12;
    r2 = 0x90u;
    r3 = r4;
    r1 = 0x3eu;
    r3 = r3 << 2;
    r0 = mac;
    r2 = r2 + sp;
    r3 = r3 + r2;
    r2 = 0x8c067c64u;
    r0 = r0 + r13;
    r0 = (u32)rd16(r0 + r1);
    r1 = rd32(r3);
    ret = call_shc(0x8c067c64u, r4, r5, r6, r7, r0, r1, r2, r3);
    wr32(r3, ret);

L_198:
    r3 = rd32(sp);
    r4 = r4 + 1u;
    r2 = rd32(r3 + 4u);
    if ((s32)r4 < (s32)r2) goto L_104;

L_1a2:
    r4 = rd32(r14 + 0x38u);
    r5 = r10;

L_244:
    r0 = 0x44u;
    r2 = rd32(r14 + 0x44u);
    if ((s32)r5 < (s32)r2) goto L_1a8;
    goto L_24c;

    /* 8c0981a8: per-element loop over the array at r14+0x38 */
L_1a8:
    wr8(r4 + 9u, (u8)(rd8(r4 + 9u) & 0xf8u));
    r0 = rd8(r4 + 8u);
    r6 = (u32)(u8)r0;
    mac = r6 * r12;
    r7 = mac + r13;
    r0 = rd32(r7 + 0x4cu);
    if (r0 != 0xffffffffu) goto L_240;
    r0 = rd32(r7);
    r8 = r6 << 2;
    if (r0 != 1u) goto L_224;

    /* 8c0981ca: type 1 */
    r2 = 0x90u;
    r3 = sp + 0x10u;
    r2 = r2 + sp;
    r2 = r2 + r8;
    r3 = r3 + r8;
    r2 = rd32(r2);
    r3 = rd32(r3);
    if ((s32)r3 >= (s32)r2) goto L_240;

    /* 8c0981de */
    r6 = sp;
    r1 = rd32(r4 + 4u);
    r2 = 0x8c067d18u;
    r6 = r6 + 0x10u;
    r0 = 0x50u;
    r6 = r6 + r8;
    r0 = rd32(r7 + 0x50u);
    ret = call_shc(0x8c067d18u, r4, r5, r6, r7, r0, r1, r2, r3);
    r0 = ret;
    r3 = rd32(r6);
    r3 = r3 + r0;
    wr32(r6, r3);
    r3 = 0x90u;
    r3 = r3 + sp;
    r2 = rd32(r6);
    r3 = r3 + r8;
    r3 = rd32(r3);
    if ((s32)r2 < (s32)r3) goto L_20c;

    /* 8c098202 */
    r2 = r5;
    r2 = r2 - 1u;
    wr32(r7 + 0x4cu, r2);
    goto L_240;

L_20c:
    wr8(r4 + 9u, (u8)(rd8(r4 + 9u) | 3u));
    goto L_240;

L_224:
    /* 8c098224: type other than 1 */
    r3 = 0x90u;
    r3 = r3 + sp;
    r3 = r3 + r8;
    wr8(r4 + 9u, (u8)(rd8(r4 + 9u) | 3u));
    r2 = rd32(r3);
    r2 = r2 + 1u;
    wr32(r3, r2);
    r3 = rd32(sp + 4u);
    if ((s32)r2 < (s32)r3) goto L_240;
    wr32(r7 + 0x4cu, r5);

L_240:
    r4 = r4 + 0xcu;
    r5 = r5 + 1u;
    goto L_244;

L_24c:
    r1 = rd32(r14 + 0x44u);
    wr32(sp + 4u, r1);
    wr32(sp + 8u, r11);
    r3 = rd32(sp);
    r2 = rd32(r3 + 4u);
    r4 = r10;
    if ((s32)r2 <= 0) goto L_82a0;

L_25c:
    mac = r4 * r12;
    r1 = mac + r13;
    r3 = rd32(r1 + 0x4cu);
    if ((s32)r3 <= -1) goto L_294;

    /* 8c09826a */
    mac = r4 * r12;
    r5 = mac + r13;
    wr32(sp + 0xcu, r5);
    r3 = rd32(sp + 4u);
    r5 = rd32(r5 + 0x4cu);
    if ((s32)r3 >= (s32)r5) goto L_280;
    r1 = rd32(sp + 4u);
    goto L_282;
L_280:
    r1 = r5;
L_282:
    wr32(sp + 4u, r1);
    r2 = rd32(sp + 8u);
    if ((s32)r2 > (s32)r5) goto L_28a;
    r3 = r5;
    goto L_290;
L_28a:
    r3 = rd32(sp + 8u);
L_290:
    wr32(sp + 8u, r3);
    goto L_296;
L_294:
    wr32(sp + 4u, r10);
L_296:
    r3 = rd32(sp);
    r4 = r4 + 1u;
    r2 = rd32(r3 + 4u);
    if ((s32)r4 < (s32)r2) goto L_25c;

L_82a0:
    r0 = 0x174u;
    r6 = 0u;
    wr32(r14 + 0x174u, r10);
    r5 = rd32(sp + 4u);
    (void)call_r4(0x8c097d14, r14, r5, r6, r7);
    (void)call_r4(0x8c0990f6, r14, r5, r6, r7);
    if (r9 == 0xfffffffdu) return;
    if (r9 == 0xffffffffu) goto L_82ca;
    if (r9 == 0xfffffffeu) goto L_82e0;
    goto L_82e6;

L_82ca:
    r9 = rd32(r14 + 0x14u);
    r3 = r9;
    r9 = r9 << 1;
    r9 = r9 + r3;
    r9 = r9 >> 2;
    goto L_82e6;

L_82e0:
    r9 = rd32(r14 + 0x14u);
    r3 = 0xfffff800u;
    r9 = r9 + r3;

L_82e6:
    r9 = (u32)(((s32)r9) >> 11);
    r13 = r9;
    r13 = r13 << 11;
    if (r13 == 0u) goto L_831e;

    /* 8c0982f6 */
    r5 = r13;
    (void)call_r4(0x8c098388, r14, r5, r6, r7);
    r0 = rd32(r14 + 0x10u);
    r4 = r0;
    if (r0 == 6u) goto L_830c;
    r0 = r4;
    if (r0 != 7u) goto L_8318;
L_830c:
    r5 = 1u;
    r4 = rd32(r14);
    r0 = 0x6cu;
    r4 = rd32(r4 + 0x6cu);
    (void)call_r4(0x8c097114, r4, r5, r6, r7);
L_8318:
    r5 = 0u;
    (void)call_r4(0x8c098388, r14, r5, r6, r7);

L_831e:
    r5 = 0x12cu;
    (void)call_r4(0x8c097cf0, r14, r5, r6, r7);
    r2 = rd32(sp + 8u);
    if ((s32)r2 <= 0) return;
    r1 = rd32(sp + 4u);
    if ((s32)r1 >= 0) goto L_8332;
    wr32(sp + 4u, r10);

L_8332:
    r5 = rd32(sp + 4u);
    r4 = rd32(sp + 4u);
    r3 = r5;
    r5 = r5 * 3u;
    r2 = rd32(r14 + 0x38u);
    r3 = rd32(sp + 8u);
    r5 = r5 << 2;
    r5 = r5 + r2;
    if ((s32)r4 > (s32)r3) return;

L_8348:
    r0 = (u32)(u8)rd8(r5 + 8u);
    r3 = 0x70u;
    r2 = 0xd0u;
    r1 = rd32(sp);
    mac = (r0 & 0xffu) * (r3 & 0xffffu);
    r2 = r2 + r1;
    r1 = 0x4cu;
    r0 = mac + r2;
    r1 = rd32(r0 + r1);
    t = ((s32)r4 > (s32)r1) ? 1u : 0u;
    r4 = r4 + 1u;
    if (t != 0u) goto L_836a;
    wr8(r5 + 9u, (u8)(rd8(r5 + 9u) | 3u));

L_836a:
    r3 = rd32(sp + 8u);
    r5 = r5 + 0xcu;
    if ((s32)r4 <= (s32)r3) goto L_8348;
    return;

}
