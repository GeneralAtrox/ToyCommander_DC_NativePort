#include "tc_rt.h"

static u32 call_plain(u32 target, u32 r4v, u32 r5v)
{
    TcArgs a = {{r4v, r5v, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    return tc_call(target, &a);
}

static u32 call_none(u32 target)
{
    return call_plain(target, 0u, 0u);
}

static u32 call_shc(u32 target, u32 r0v, u32 r1v)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {r0v, r1v, 0u, 0u}};
    return tc_call(target, &a);
}

static f32 call_fret_r4(u32 target, u32 r4v)
{
    TcArgs a = {{r4v, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    return tc_callf(target, &a);
}

static f32 call_f4(u32 target, f32 a4, f32 a5, f32 a6, f32 a7)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {a4, a5, a6, a7, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    return tc_callf(target, &a);
}

/* ldm/stm-style pair copy: each pair is read (lo, hi) then written (lo, hi), as the original does */
static void copy_pairs(u32 dst, u32 src)
{
    u32 o;
    for (o = 0u; o < 0x30u; o += 8u) {
        u32 lo = rd32(src + o);
        u32 hi = rd32(src + o + 4u);
        wr32(dst + o, lo);
        wr32(dst + o + 4u, hi);
    }
}

u32 fn_8c06419c(u32 param_1, u32 param_2, s32 param_3, s32 param_4, s32 param_5, u32 param_s2)
{
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u, r15 = 0u;
    u32 fpul = 0u;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    f32 fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    f32 f12 = sh4_fr(12), f13 = sh4_fr(13), f14 = sh4_fr(14);

    /* prologue: callee-saved pushes are not modelled; r15 = frame base after add #-0x5c */
    r15 = 0x8cffdf88u;
    r10 = param_1;
    wr32(r15 + 0x10u, param_2);
    wr32(r15 + 0x8u, (u32)param_3);
    r13 = param_s2;
    if (r10 == 0u) {
        goto L_64270;
    }
    r2 = 0x8c0a84b4u;
    r8 = 0u;
    r3 = 0x8c0fd670u;
    r0 = 0x48u;
    wr32(r15 + r0, r8);
    r5 = rd32(r2);
    r9 = rd32(r3);
    r4 = r8;
    if ((s32)r5 <= 0) {
        goto L_641dc;
    }
L_641ce:
    r3 = rd32(r9);
    if (r3 == 0u) {
        goto L_641dc;
    }
    r4 = r4 + 1u;
    r9 = r9 + 0x60u;
    if ((s32)r4 < (s32)r5) {
        goto L_641ce;
    }
L_641dc:
    if ((s32)r4 >= (s32)r5) {
        goto L_64270;
    }
    r0 = rd32(r10);
    if ((r0 & 4u) == 0u) {
        goto L_641f2;
    }
    r3 = 0x8c0550c8u;
    r4 = r9 + 0xcu;
    r0 = call_plain(r3, r4, r5);
    goto L_64334;

L_641f2:
    r0 = rd32(r10);
    r12 = 0x40000u;
    if ((r0 & 1u) == 0u) {
        goto L_64264;
    }
    r0 = 0x70u;
    r2 = rd32(r10 + r0);
    if (r2 == 0u) {
        goto L_64270;
    }
    r0 = rd32(r10);
    if ((r0 & 8u) == 0u) {
        goto L_64228;
    }
    r0 = 0x70u;
    r3 = 0x8c0552c0u;
    r5 = rd32(r10 + r0);
    r4 = r9 + 0xcu;
    r0 = call_plain(r3, r4, r5);
    r2 = rd32(r10);
    if ((r2 & r12) == 0u) {
        goto L_64234;
    }
    r1 = r9 + 0x17u;
    wr8(r1, (u8)((rd8(r1) & 0xe3u) | 4u));
    goto L_64234;

L_64228:
    r0 = 0x70u;
    r3 = 0x8c055176u;
    r5 = rd32(r10 + r0);
    r4 = r9 + 0xcu;
    r0 = call_plain(r3, r4, r5);

L_64234:
    r2 = rd32(r10);
    r3 = 0x04000000u;
    if ((r2 & r3) == 0u) {
        goto L_64244;
    }
    r0 = rd16(r9 + 0x16u);
    r2 = 0xfffffff7u;
    r0 = r0 & r2;
    goto L_64248;

L_64244:
    r0 = rd16(r9 + 0x16u);
    r0 = r0 | 8u;

L_64248:
    r3 = r9 + 0x13u;
    wr16(r9 + 0x16u, (u16)r0);
    r2 = r9 + 0xcu;
    r0 = (rd8(r3) & 0xe7u) | 8u;
    wr8(r3, (u8)r0);
    r0 = (rd8(r2) & 0xcfu) | 0x10u;
    wr8(r2, (u8)r0);
    goto L_64334;

L_64264:
    if ((r0 & 2u) == 0u) {
        goto L_64294;
    }
    r0 = 0x70u;
    r3 = rd32(r10 + r0);
    if (r3 != 0u) {
        goto L_64334;
    }

L_64270:
    r0 = 0u;
    goto L_64bd0;

L_64294:
    r2 = rd32(r10);
    r3 = 0x20000000u;
    if ((r2 & r3) == 0u) {
        goto L_64334;
    }
    r0 = 0x70u;
    r0 = rd32(r10 + r0);
    if (r0 == 0u) {
        goto L_642ee;
    }
    r0 = rd32(r10);
    if ((r0 & 8u) == 0u) {
        goto L_642ca;
    }
    r0 = 0x70u;
    r2 = 0x8c0552c0u;
    r5 = rd32(r10 + r0);
    r4 = r9 + 0xcu;
    r0 = call_plain(r2, r4, r5);
    r3 = rd32(r10);
    if ((r3 & r12) == 0u) {
        goto L_642d6;
    }
    r1 = r9 + 0x17u;
    wr8(r1, (u8)((rd8(r1) & 0xe3u) | 4u));
    goto L_642d6;

L_642ca:
    r0 = 0x70u;
    r2 = 0x8c055176u;
    r5 = rd32(r10 + r0);
    r4 = r9 + 0xcu;
    r0 = call_plain(r2, r4, r5);

L_642d6:
    r2 = rd32(r10);
    r3 = 0x04000000u;
    if ((r2 & r3) == 0u) {
        goto L_642e6;
    }
    r0 = rd16(r9 + 0x16u);
    r2 = 0xfffffff7u;
    r0 = r0 & r2;
    goto L_642ea;

L_642e6:
    r0 = rd16(r9 + 0x16u);
    r0 = r0 | 8u;

L_642ea:
    wr16(r9 + 0x16u, (u16)r0);
    goto L_64318;

L_642ee:
    r0 = rd32(r10);
    if ((r0 & 8u) == 0u) {
        goto L_64310;
    }
    r1 = 0x8c05523cu;
    r4 = r9 + 0xcu;
    r0 = call_plain(r1, r4, r5);
    r3 = rd32(r10);
    if ((r3 & r12) == 0u) {
        goto L_64318;
    }
    r1 = r9 + 0x17u;
    wr8(r1, (u8)((rd8(r1) & 0xe3u) | 4u));
    goto L_64318;

L_64310:
    r2 = 0x8c055104u;
    r4 = r9 + 0xcu;
    r0 = call_plain(r2, r4, r5);

L_64318:
    r3 = r9 + 0x13u;
    r0 = (rd8(r3) & 0xe7u) | 8u;
    wr8(r3, (u8)r0);
    r2 = r9 + 0xcu;
    r0 = (rd8(r2) & 0xcfu) | 0x10u;
    wr8(r2, (u8)r0);
    r0 = 0x48u;
    wr32(r15 + r0, r9);

L_64334:
    r2 = 0x8c0a76c4u;
    r1 = r9 + 0x20u;
    r3 = rd32(r2);
    wr32(r9 + 0x8u, r3);
    wr32(r9 + 0x1cu, r10);
    r3 = rd32(r15 + 0x10u);
    copy_pairs(r1, r3);
    r3 = rd32(r15 + 0x8u);
    r1 = r9 + 0x50u;
    wr32(r1, r3);
    r2 = (u32)param_4;
    wr32(r9 + 0x54u, r2);
    r3 = (u32)param_5;
    r2 = 1u;
    wr32(r9 + 0x58u, r3);
    wr32(r15 + 0x10u, r2);
    wr32(r9 + 0x5cu, r13);
    if (r13 == 0u) {
        goto L_643c2;
    }
    r2 = rd32(r10);
    r3 = 0x00400000u;
    if ((r2 & r3) == 0u) {
        goto L_643a4;
    }
    r2 = 3u;
    wr32(r15 + 0x10u, r2);
    goto L_643c2;

L_643a4:
    r1 = rd32(r10);
    r2 = 0x00800000u;
    if ((r1 & r2) == 0u) {
        goto L_643b4;
    }
    r1 = 5u;
    wr32(r15 + 0x10u, r1);
    goto L_643c2;

L_643b4:
    r5 = r9 + 0x50u;
    r4 = r9 + 0x20u;
    r0 = call_plain(r13, r4, r5);
    wr32(r9 + 0x5cu, r8);

L_643c2:
    r2 = rd32(r10);
    r3 = 0x40000000u;
    if ((r2 & r3) == 0u) {
        goto L_643d0;
    }
    r0 = rd32(r15 + 0x10u);
    r0 = r0 | 0x40u;
    wr32(r15 + 0x10u, r0);

L_643d0:
    r2 = 0x8c0fd674u;
    r0 = 0x40u;
    r1 = 0x8c0a84b8u;
    r3 = rd32(r2);
    wr32(r15 + 0x8u, r3);
    wr32(r15 + 0xcu, r8);
    r3 = rd32(r1);
    wr32(r15 + r0, r3);
    goto L_64bb4;

L_643e4:
    r2 = rd32(r15 + 0x8u);
    r3 = rd32(r2);
    if (r3 == 0u) {
        goto L_643f0;
    }
    goto L_64ba4;

L_643f0:
    r3 = rd32(r15 + 0xcu);
    if (r3 != 0u) {
        goto L_6442c;
    }
    r3 = rd32(r15 + 0x8u);
    wr32(r9 + 0x4u, r3);
    goto L_64430;

L_6442c:
    r1 = rd32(r15 + 0x8u);
    wr32(r4 + 0x4u, r1);

L_64430:
    r2 = r10 + 0x40u;
    r3 = rd32(r15 + 0x8u);
    r0 = rd32(r2 + 0x4u);
    r3 = r3 + 0x40u;
    r1 = rd32(r2);
    fr2 = 0.0f;
    wr32(r3, r1);
    wr32(r3 + 0x4u, r0);
    r0 = 0x4cu;
    r1 = rd32(r2 + 0x8u);
    wr32(r3 + 0x8u, r1);
    fr3 = rdf32(r10 + r0);
    if (fr3 == fr2) {
        goto L_644d4;
    }
    fr3 = rdf32(r10 + r0);
    r0 = 0x18u;
    fr1 = 1.0f;
    wrf32(r15 + r0, fr3);
    fr3 = rdf32(0x8c0646c8u);
    r0 = 0x18u;
    fr2 = rdf32(r15 + r0);
    r0 = 0x2cu;
    r13 = rd32(r15 + 0x8u);
    fr2 = fr2 * fr3;
    r3 = 0x8c068220u;
    r13 = r13 + 0x40u;
    fr1 = fr1 - fr2;
    wrf32(r15 + r0, fr1);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x18u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x2cu;
    fr3 = (f32)(s32)fpul;
    r3 = 0x8c068220u;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r0 = 4u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x1cu;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x30u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    r0 = 8u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    r3 = 0x8c068220u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x1cu;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x30u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_644d4:
    r2 = r10 + 0x50u;
    r3 = rd32(r15 + 0x8u);
    r0 = rd32(r2 + 0x4u);
    r3 = r3 + 0x4cu;
    r1 = rd32(r2);
    fr2 = 0.0f;
    wr32(r3, r1);
    wr32(r3 + 0x4u, r0);
    r0 = 0x5cu;
    r1 = rd32(r2 + 0x8u);
    wr32(r3 + 0x8u, r1);
    fr3 = rdf32(r10 + r0);
    if (fr3 == fr2) {
        goto L_64578;
    }
    fr3 = rdf32(r10 + r0);
    r0 = 0x14u;
    fr1 = 1.0f;
    wrf32(r15 + r0, fr3);
    fr3 = rdf32(0x8c0646c8u);
    r0 = 0x14u;
    fr2 = rdf32(r15 + r0);
    r0 = 0x28u;
    r13 = rd32(r15 + 0x8u);
    fr2 = fr2 * fr3;
    r3 = 0x8c068220u;
    r13 = r13 + 0x4cu;
    fr1 = fr1 - fr2;
    wrf32(r15 + r0, fr1);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x14u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x28u;
    fr3 = (f32)(s32)fpul;
    r3 = 0x8c068220u;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r0 = 4u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x18u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x2cu;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    r0 = 8u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    r3 = 0x8c068220u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x18u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c0646d0u);
    r0 = 0x2cu;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_64578:
    r2 = rd32(r10);
    r3 = 0x20000000u;
    if ((r2 & r3) == 0u) {
        goto L_645ba;
    }
    r1 = 0x8c0a76c4u;
    r4 = rd32(r15 + 0x8u);
    r2 = rd32(r1);
    wr32(r4 + 0x20u, r2);
    r0 = rd32(r4 + 0x20u);
    r2 = rd32(r10 + 0x10u);
    r0 = r0 + r2;
    r2 = r9 + 0x50u;
    wr32(r4 + 0x24u, r0);
    r0 = rd32(r2);
    r2 = rd32(r0);
    r3 = rd32(r0 + 0x4u);
    wr32(r4 + 0x8u, r2);
    wr32(r4 + 0xcu, r3);
    r2 = rd32(r0 + 0x8u);
    r0 = 0x54u;
    wr32(r4 + 0x10u, r2);
    r3 = rd32(r9 + r0);
    r2 = rd32(r3);
    r1 = rd32(r3 + 0x4u);
    wr32(r4 + 0x14u, r2);
    wr32(r4 + 0x18u, r1);
    r2 = rd32(r3 + 0x8u);
    wr32(r4 + 0x1cu, r2);
    r0 = rd32(r15 + 0x10u);
    r0 = r0 | 8u;
    wr32(r15 + 0x10u, r0);
    goto L_64b8c;

L_645ba:
    r0 = 0x4u;
    fr3 = 0.0f;
    fr2 = rdf32(r10 + r0);
    if (!(fr2 > fr3)) {
        goto L_64634;
    }
    r1 = rd32(r10);
    r4 = 0x10000000u;
    if ((r1 & r4) == 0u) {
        goto L_645e4;
    }
    r0 = call_none(0x8c068220u);
    fpul = r0;
    r0 = 0x4u;
    fr2 = rdf32(r10 + r0);
    r0 = 0x8c0646d0u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r0);
    fr2 = fr2 * fr3;
    goto L_645e6;

L_645e4:
    fr2 = rdf32(r10 + 0x4u);

L_645e6:
    r3 = r15 + 0x3cu;
    r2 = r15 + 0x38u;
    wrf32(r15 + 0x44u, fr2);
    wr32(r15, r3);
    r3 = 0x8c068220u;
    wr32(r15 + 0x4u, r2);
    r0 = call_none(r3);
    r2 = 0x8c068220u;
    r0 = r0 << 15u;
    wr32(r15 - 4u, r0);
    r15 = r15 - 4u;
    r0 = call_none(r2);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    r1 = r1 | r0;
    r0 = call_shc(0x8c067dc0u, 0xffffu, r1);
    fpul = r0;
    r0 = 0x3cu;
    r2 = rd32(r15 + 0x4u);
    f13 = 0.0f;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r2, fr0);
    r1 = rd32(r15);
    wrf32(r1, fr1);
    fr3 = rdf32(r15 + r0);
    r0 = 0x44u;
    f14 = rdf32(r15 + r0);
    r0 = 0x38u;
    fr2 = rdf32(r15 + r0);
    r0 = 0x44u;
    f14 = f14 * fr3;
    f12 = rdf32(r15 + r0);
    f12 = f12 * fr2;
    goto L_6463a;

L_64634:
    f14 = fr3;
    f13 = fr3;
    f12 = fr3;

L_6463a:
    r2 = rd32(r15 + 0x10u);
    r4 = 6u;
    if ((r2 & r4) != 0u) {
        goto L_64662;
    }
    r3 = r9 + 0x44u;
    r2 = rd32(r3);
    r4 = r9 + 0x20u;
    r1 = rd32(r15 + 0x8u);
    r0 = rd32(r3 + 0x4u);
    wr32(r1 + 0x14u, r2);
    wr32(r1 + 0x18u, r0);
    r2 = rd32(r3 + 0x8u);
    wr32(r1 + 0x1cu, r2);
    (void)call_fret_r4(0x8c0613ccu, r4);
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    (void)call_none(0x8c061bc0u);
    f12 = sh4_fr(12);
    f13 = sh4_fr(13);
    f14 = sh4_fr(14);

L_64662:
    r4 = rd32(r15 + 0x8u);
    r13 = 0x8c0635b8u;
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    r4 = r4 + 0x8u;
    (void)call_plain(r13, r4, r5);
    f12 = sh4_fr(12);
    f13 = sh4_fr(13);
    f14 = sh4_fr(14);
    fr3 = rdf32(0x8c0646f4u);
    fr2 = rdf32(r10 + 0x34u);
    if (!(fr3 > fr2)) {
        goto L_64680;
    }
    fr2 = rdf32(r10 + 0x30u);
    wrf32(r15 + 0x24u, fr2);
    goto L_646b0;

L_64680:
    r0 = call_none(0x8c068220u);
    fpul = r0;
    fr2 = rdf32(r10 + 0x34u);
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(0x8c0646d0u);
    fr1 = rdf32(0x8c0646c8u);
    fr0 = rdf32(r10 + 0x34u);
    fr2 = fr2 * fr3;
    fr3 = rdf32(r10 + 0x30u);
    fr0 = fr0 * fr1;
    fr2 = fr2 - fr0;
    fr0 = 1.0f;
    fr2 = fr2 + fr0;
    fr3 = fr3 * fr2;
    wrf32(r15 + 0x24u, fr3);

L_646b0:
    fr3 = rdf32(0x8c0646f4u);
    fr2 = rdf32(r10 + 0x2cu);
    if (!(fr3 > fr2)) {
        goto L_646f8;
    }
    r2 = rd32(r15 + 0x8u);
    fr2 = rdf32(r10 + 0x28u);
    wrf32(r2 + 0x28u, fr2);
    goto L_64730;

L_646f8:
    r2 = rd32(r15 + 0x8u);
    r3 = r2 + 0x28u;
    r15 = r15 - 4u;
    wr32(r15, r3);
    r3 = 0x8c06491cu;
    r0 = call_none(0x8c068220u);
    fpul = r0;
    fr2 = rdf32(r10 + 0x2cu);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(0x8c064920u);
    fr1 = rdf32(0x8c064924u);
    fr0 = rdf32(r10 + 0x2cu);
    fr2 = fr2 * fr3;
    fr3 = rdf32(r10 + 0x28u);
    fr0 = fr0 * fr1;
    fr2 = fr2 - fr0;
    fr0 = 1.0f;
    fr2 = fr2 + fr0;
    fr3 = fr3 * fr2;
    wrf32(r1, fr3);

L_64730:
    fr3 = 0.0f;
    fr2 = rdf32(r15 + 0x24u);
    if (fr3 != fr2) {
        goto L_6474c;
    }
    r2 = rd32(r15 + 0x8u);
    fr2 = rdf32(r2 + 0x28u);
    if (fr3 != fr2) {
        goto L_6474c;
    }
    r3 = rd32(r15 + 0x8u);
    r0 = rd32(r3);
    r0 = r0 | 8u;
    wr32(r3, r0);

L_6474c:
    r3 = rd32(r10 + 0x1cu);
    if (r3 != 0u) {
        goto L_64766;
    }
    r6 = rd32(r10 + 0x18u);
    r5 = r15 + 0x54u;
    fpul = r6;
    r4 = r5 + 0x4u;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r4, fr0);
    wrf32(r5, fr1);
    goto L_647a4;

L_64766:
    r0 = call_none(0x8c068220u);
    r0 = r0 << 15u;
    wr32(r15 - 4u, r0);
    r15 = r15 - 4u;
    r0 = call_none(0x8c068220u);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    r4 = rd32(r10 + 0x1cu);
    r3 = 0x8c067dc0u;
    r1 = r1 | r0;
    r0 = r4;
    r0 = call_shc(r3, r0, r1);
    r2 = rd32(r10 + 0x18u);
    r3 = r4;
    r5 = r15 + 0x54u;
    r0 = r0 + r2;
    r4 = r5;
    r2 = 0u;
    r6 = r0;
    r4 = r4 + 0x4u;
    r3 = r3 + r2 + ((s32)r2 > (s32)r3 ? 1u : 0u);
    r3 = (u32)((s32)r3 >> 1);
    r6 = r6 - r3;
    fpul = r6;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r4, fr0);
    wrf32(r5, fr1);

L_647a4:
    fr3 = rdf32(r15 + 0x24u);
    fr2 = rdf32(r15 + 0x54u);
    fr2 = fr2 * fr3;
    wrf32(r15 + 0x54u, fr2);
    fr3 = rdf32(r15 + 0x24u);
    fr2 = rdf32(r15 + 0x58u);
    r3 = rd32(r15 + 0x8u);
    fr2 = fr2 * fr3;
    wrf32(r3 + 0x34u, fr2);
    r3 = rd32(r10 + 0x24u);
    if (r3 != 0u) {
        goto L_647dc;
    }
    r6 = rd32(r10 + 0x20u);
    r5 = r15 + 0x4cu;
    fpul = r6;
    r4 = r5 + 0x4u;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r4, fr0);
    wrf32(r5, fr1);
    goto L_6481a;

L_647dc:
    r0 = call_none(0x8c068220u);
    r0 = r0 << 15u;
    wr32(r15 - 4u, r0);
    r15 = r15 - 4u;
    r0 = call_none(0x8c068220u);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    r4 = rd32(r10 + 0x24u);
    r3 = 0x8c067dc0u;
    r1 = r1 | r0;
    r0 = r4;
    r0 = call_shc(r3, r0, r1);
    r2 = rd32(r10 + 0x20u);
    r3 = r4;
    r5 = r15 + 0x4cu;
    r0 = r0 + r2;
    r4 = r5;
    r2 = 0u;
    r6 = r0;
    r4 = r4 + 0x4u;
    r3 = r3 + r2 + ((s32)r2 > (s32)r3 ? 1u : 0u);
    r3 = (u32)((s32)r3 >> 1);
    r6 = r6 - r3;
    fpul = r6;
    sh4_fsca(fpul, &fr0, &fr1);
    wrf32(r4, fr0);
    wrf32(r5, fr1);

L_6481a:
    r4 = rd32(r15 + 0x8u);
    fr3 = rdf32(r15 + 0x54u);
    fr2 = rdf32(r15 + 0x50u);
    r2 = 0x8c0a76c4u;
    fr2 = fr2 * fr3;
    wrf32(r4 + 0x30u, fr2);
    fr3 = rdf32(r15 + 0x54u);
    fr2 = rdf32(r15 + 0x4cu);
    fr2 = fr2 * fr3;
    wrf32(r4 + 0x38u, fr2);
    r3 = rd32(r2);
    wr32(r4 + 0x20u, r3);
    r1 = rd32(r10 + 0xcu);
    if (r1 == 0u) {
        goto L_648b6;
    }
    r3 = rd32(r10);
    r4 = 0x02000000u;
    if ((r3 & r4) == 0u) {
        goto L_64878;
    }
    r0 = rd32(r15 + 0x8u);
    r2 = 0x20u;
    r3 = 0x8c068220u;
    r2 = r0 + r2;
    r15 = r15 - 4u;
    wr32(r15, r2);
    r0 = call_none(r3);
    r2 = 0x8c068220u;
    r3 = 0xfu;
    r0 = r0 << 15u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r2);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    r3 = 0x8c081b74u;
    r1 = r1 | r0;
    r0 = rd32(r10 + 0xcu);
    r0 = call_shc(r3, r0, r1);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    r1 = rd32(r3);
    r1 = r1 + r0;
    wr32(r3, r1);
    goto L_648b6;

L_64878:
    r1 = rd32(r15 + 0x8u);
    r2 = 0x20u;
    r13 = 0x8c04f154u;
    r2 = r1 + r2;
    r15 = r15 - 4u;
    wr32(r15, r2);
    r3 = rd32(r15 + 0x10u);
    fpul = r3;
    r3 = rd32(r10 + 0x8u);
    fr3 = (f32)(s32)fpul;
    fpul = r3;
    r3 = rd32(r10 + 0xcu);
    fr2 = (f32)(s32)fpul;
    fpul = r3;
    fr7 = fr3;
    fr6 = fr2;
    fr1 = (f32)(s32)fpul;
    if ((s32)r3 >= 0) {
        goto L_648a4;
    }
    fpul = 0x4f800000u;
    fr0 = 4294967296.0f;
    fr1 = fr1 + fr0;

L_648a4:
    fr5 = fr1;
    fr0 = call_f4(r13, 0.0f, fr5, fr6, fr7);
    fpul = (u32)sh4_ftrc(fr0);
    r0 = rd32(r15);
    r15 = r15 + 4u;
    r1 = rd32(r0);
    r3 = fpul;
    r1 = r1 + r3;
    wr32(r0, r1);

L_648b6:
    r0 = 0x14u;
    fr2 = 0.0f;
    fr3 = rdf32(r10 + r0);
    if (fr3 == fr2) {
        goto L_64944;
    }
    r2 = rd32(r15 + 0x8u);
    r1 = 0x24u + r2;
    r15 = r15 - 4u;
    wr32(r15, r1);
    r3 = rd32(r15 + 0xcu);
    r1 = rd32(r3 + 0x20u);
    r3 = 0x8c068220u;
    r15 = r15 - 4u;
    wr32(r15, r1);
    r1 = rd32(r10 + 0x10u);
    fpul = r1;
    fr3 = (f32)(s32)fpul;
    r15 = r15 - 4u;
    wrf32(r15, fr3);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x14u;
    fr2 = rdf32(r10 + r0);
    r2 = 0x4f000000u;
    fr3 = (f32)(s32)fpul;
    fpul = r2;
    fr2 = fr2 * fr3;
    fr3 = rdf32(0x8c064920u);
    fr1 = rdf32(0x8c064924u);
    r0 = 0x14u;
    fr0 = rdf32(r10 + r0);
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15);
    r15 = r15 + 4u;
    fr0 = fr0 * fr1;
    fr2 = fr2 - fr0;
    fr0 = 1.0f;
    fr2 = fr2 + fr0;
    fr3 = fr3 * fr2;
    fr2 = 2147483648.0f;
    if (fr2 > fr3) {
        goto L_6490c;
    }
    fr2 = fr2 + fr2;
    fr3 = fr3 - fr2;

L_6490c:
    fpul = (u32)sh4_ftrc(fr3);
    r2 = rd32(r15);
    r15 = r15 + 4u;
    r0 = rd32(r15);
    r15 = r15 + 4u;
    r3 = fpul;
    r3 = r3 + r2;
    wr32(r0, r3);
    goto L_64950;

L_64944:
    r1 = rd32(r15 + 0x8u);
    r2 = rd32(r10 + 0x10u);
    r3 = r1;
    r3 = rd32(r3 + 0x20u);
    r3 = r3 + r2;
    wr32(r1 + 0x24u, r3);

L_64950:
    r3 = r10 + 0x40u;
    r2 = rd32(r15 + 0x8u);
    r0 = rd32(r3 + 0x4u);
    r2 = r2 + 0x40u;
    r1 = rd32(r3);
    fr2 = 0.0f;
    wr32(r2, r1);
    wr32(r2 + 0x4u, r0);
    r0 = 0x4cu;
    r1 = rd32(r3 + 0x8u);
    wr32(r2 + 0x8u, r1);
    fr3 = rdf32(r10 + r0);
    if (fr3 == fr2) {
        goto L_649f4;
    }
    fr3 = rdf32(r10 + r0);
    r0 = 0x1cu;
    fr1 = 1.0f;
    wrf32(r15 + r0, fr3);
    fr3 = rdf32(0x8c064ad8u);
    r0 = 0x1cu;
    fr2 = rdf32(r15 + r0);
    r0 = 0x30u;
    r13 = rd32(r15 + 0x8u);
    fr2 = fr2 * fr3;
    r3 = 0x8c068220u;
    r13 = r13 + 0x40u;
    fr1 = fr1 - fr2;
    wrf32(r15 + r0, fr1);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x1cu;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x30u;
    fr3 = (f32)(s32)fpul;
    r3 = 0x8c068220u;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r0 = 4u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x20u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x34u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    r0 = 8u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    r3 = 0x8c068220u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x20u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x34u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_649f4:
    r2 = r10 + 0x50u;
    r3 = rd32(r15 + 0x8u);
    r0 = rd32(r2 + 0x4u);
    r3 = r3 + 0x4cu;
    r1 = rd32(r2);
    fr2 = 0.0f;
    wr32(r3, r1);
    wr32(r3 + 0x4u, r0);
    r0 = 0x5cu;
    r1 = rd32(r2 + 0x8u);
    wr32(r3 + 0x8u, r1);
    fr3 = rdf32(r10 + r0);
    if (fr3 == fr2) {
        goto L_64a98;
    }
    fr3 = rdf32(r10 + r0);
    r0 = 0x20u;
    fr1 = 1.0f;
    wrf32(r15 + r0, fr3);
    fr3 = rdf32(0x8c064ad8u);
    r0 = 0x20u;
    fr2 = rdf32(r15 + r0);
    r0 = 0x34u;
    r13 = rd32(r15 + 0x8u);
    fr2 = fr2 * fr3;
    r3 = 0x8c068220u;
    r13 = r13 + 0x4cu;
    fr1 = fr1 - fr2;
    wrf32(r15 + r0, fr1);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x20u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x34u;
    fr3 = (f32)(s32)fpul;
    r3 = 0x8c068220u;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r0 = 4u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r13);
    fr2 = fr2 * fr3;
    wrf32(r13, fr2);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x24u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x38u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    r0 = 8u + r13;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);
    r3 = 0x8c068220u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x24u;
    fr2 = rdf32(r15 + r0);
    fr0 = rdf32(0x8c064ae0u);
    r0 = 0x38u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r15 + r0);
    r3 = rd32(r15);
    r15 = r15 + 4u;
    fr3 = fr3 + (fr0 * fr2);
    fr2 = rdf32(r3);
    fr2 = fr2 * fr3;
    wrf32(r3, fr2);

L_64a98:
    r3 = rd32(r10);
    r4 = 0x80u;
    if ((r3 & r4) == 0u) {
        goto L_64b5c;
    }
    fr3 = rdf32(0x8c064ae4u);
    r0 = 0x6cu;
    fr2 = rdf32(r10 + r0);
    if (!(fr2 > fr3)) {
        goto L_64afe;
    }
    r2 = rd32(r15 + 0x8u);
    r3 = r2 + 0x3cu;
    r15 = r15 - 4u;
    wr32(r15, r3);
    r3 = 0x8c068220u;
    r0 = call_none(r3);
    fpul = r0;
    r0 = 0x6cu;
    fr2 = rdf32(r10 + r0);
    r0 = 0x8c064ae0u;
    fr3 = (f32)(s32)fpul;
    fr2 = fr2 * fr3;
    fr3 = rdf32(r0);
    r0 = 0x8c064ad8u;
    fr1 = rdf32(r0);
    r0 = 0x6cu;
    fr2 = fr2 * fr3;
    fr0 = rdf32(r10 + r0);
    r0 = 0x68u;
    fr3 = rdf32(r10 + r0);
    fr0 = fr0 * fr1;
    r1 = rd32(r15);
    r15 = r15 + 4u;
    fr2 = fr2 - fr0;
    fr0 = 1.0f;
    fr2 = fr2 + fr0;
    fr3 = fr3 * fr2;
    wrf32(r1, fr3);
    goto L_64b08;

L_64afe:
    r0 = 0x68u;
    r2 = rd32(r15 + 0x8u);
    fr2 = rdf32(r10 + r0);
    r0 = 0x3cu;
    wrf32(r2 + r0, fr2);

L_64b08:
    r3 = rd32(r15 + 0x8u);
    r0 = 0x3cu;
    fr3 = 0.0f;
    fr2 = rdf32(r3 + r0);
    if (!(fr2 > fr3)) {
        goto L_64b5c;
    }
    r3 = rd32(r15 + 0x8u);
    r4 = 0x10u;
    r2 = rd32(r3);
    r2 = r2 | r4;
    wr32(r3, r2);
    r4 = 0x100000u;
    r3 = rd32(r10);
    r13 = 0x20u;
    if ((r3 & r4) == 0u) {
        goto L_64b4c;
    }
    r3 = 0x8c068220u;
    r11 = 0x32u;
    r12 = 0x64u;
    r1 = call_none(r3);
    r0 = r12;
    r2 = 0x8c067dc0u;
    r0 = call_shc(r2, r0, r1);
    if (!((s32)r0 >= (s32)r11)) {
        goto L_64b5c;
    }
    r3 = rd32(r15 + 0x8u);
    r2 = rd32(r3);
    r2 = r2 | r13;
    wr32(r3, r2);
    goto L_64b5c;

L_64b4c:
    r2 = rd32(r10);
    r4 = 0x80000u;
    if ((r2 & r4) == 0u) {
        goto L_64b5c;
    }
    r3 = rd32(r15 + 0x8u);
    r2 = rd32(r3);
    r2 = r2 | r13;
    wr32(r3, r2);

L_64b5c:
    r3 = rd32(r10);
    r4 = 0x01000000u;
    if ((r3 & r4) == 0u) {
        goto L_64b8c;
    }
    r3 = rd32(r15 + 0x8u);
    r2 = 0x2cu + r3;
    r13 = 0xffffu;
    r15 = r15 - 4u;
    wr32(r15, r2);
    r2 = 0x8c068220u;
    r0 = call_none(r2);
    r2 = 0x8c068220u;
    r3 = 0xfu;
    r0 = r0 << 15u;
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = call_none(r2);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    r3 = 0x8c067dc0u;
    r1 = r1 | r0;
    r0 = r13;
    r0 = call_shc(r3, r0, r1);
    r1 = rd32(r15);
    r15 = r15 + 4u;
    wr32(r1, r0);

L_64b8c:
    r3 = rd32(r15 + 0x8u);
    r2 = rd32(r15 + 0x10u);
    r1 = rd32(r3);
    r1 = r1 | r2;
    wr32(r3, r1);
    r3 = rd32(r15 + 0xcu);
    r3 = r3 + 1u;
    wr32(r15 + 0xcu, r3);
    r2 = rd32(r10 + 0x8u);
    r4 = rd32(r15 + 0x8u);
    if (r3 == r2) {
        goto L_64bc0;
    }

L_64ba4:
    r3 = rd32(r15 + 0x40u);
    r3 = r3 - 1u;
    wr32(r15 + 0x40u, r3);
    r2 = rd32(r15 + 0x8u);
    r2 = r2 + 0x5cu;
    wr32(r15 + 0x8u, r2);

L_64bb4:
    r0 = 0x40u;
    r3 = rd32(r15 + r0);
    if (!((s32)r3 > 0)) {
        goto L_64bc0;
    }
    goto L_643e4;

L_64bc0:
    r1 = rd32(r15 + 0xcu);
    if (!((s32)r1 > 0)) {
        goto L_64bc8;
    }
    wr32(r4 + 0x4u, r8);

L_64bc8:
    r0 = 0x48u;
    r2 = rd32(r15 + 0xcu);
    wr32(r9, r2);
    r0 = rd32(r15 + r0);

L_64bd0:
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    return r0;
}
