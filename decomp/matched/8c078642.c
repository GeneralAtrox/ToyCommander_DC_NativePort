#include "tc_rt.h"

static TcArgs targs(u32 r4, u32 r5, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, u32 s0)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = s0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    a.s[6] = 0;
    a.s[7] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    a.rlo[2] = 0;
    a.rlo[3] = 0;
    return a;
}

static u32 callu(u32 target, TcArgs a)
{
    return tc_call(target, &a);
}

static f32 callf(u32 target, TcArgs a)
{
    return tc_callf(target, &a);
}

u32 fn_8c078642(u32 param_r4, u32 param_r5)
{
    u32 r13;
    u32 r12;
    u32 r10;
    u32 flags;
    u32 r4v;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    /* prologue: saves (r13, r12, r11, r10 at E-4..E-16, r5 at E-24) */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff8, sh4_r(12));
    wr32(0x8cffdff4, sh4_r(11));
    wr32(0x8cffdff0, sh4_r(10));
    wr32(0x8cffdfe8, param_r5);

    r13 = param_r4;
    if (rdf32(r13) > rdf32(0x8c110e04)) {
        return 0;
    }
    if (rdf32(0x8c110dfc) > rdf32(r13 + 0x08)) {
        return 0;
    }
    if (rdf32(r13 + 0x04) > rdf32(0x8c110e08)) {
        return 0;
    }
    if (rdf32(0x8c110e00) > rdf32(r13 + 0x0c)) {
        return 0;
    }

    r10 = 0;
    r12 = 1;
    if (rd32(r13 + 0x10) != 8) {
        goto L716;
    }

    /* 8c0786b0 */
    if ((rd32(r13 + 0x14) & 0x800) == 0) {
        goto L86e8;
    }
    if ((rd32(rd32(r13 + 0x28)) & rd32(r13 + 0x2c)) != 0) {
        goto L86d4;
    }
    if ((rd32(r13 + 0x14) & r12) != 0) {
        goto L716;
    }
    (void)callu(0x8c077db6, targs(r13, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    wr32(r13 + 0x14, rd32(r13 + 0x14) | r12);
    goto L716;

L86d4:
    if ((rd32(r13 + 0x14) & r12) == 0) {
        goto L716;
    }
    (void)callu(0x8c077db6, targs(r13, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    wr32(r13 + 0x14, rd32(r13 + 0x14) & 0xfffffffeu);
    goto L716;

L86e8:
    if ((rd32(rd32(r13 + 0x28)) & rd32(r13 + 0x2c)) == 0) {
        goto L8704;
    }
    if ((rd32(r13 + 0x14) & r12) != 0) {
        goto L716;
    }
    (void)callu(0x8c077db6, targs(r13, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    wr32(r13 + 0x14, rd32(r13 + 0x14) | r12);
    goto L716;

L8704:
    if ((rd32(r13 + 0x14) & r12) == 0) {
        goto L716;
    }
    (void)callu(0x8c077db6, targs(r13, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    wr32(r13 + 0x14, rd32(r13 + 0x14) & 0xfffffffeu);

L716:
    if ((rd32(r13 + 0x14) & 0x1000) != 0) {
        goto L852;
    }

    /* 8c078724 */
    r10 = rd32(0x8cffdfe8);
    flags = rd32(r13 + 0x14);
    r10 = r10 | flags;
    if ((flags & 0x00100000) != 0) {
        r10 = r10 | r12;
    }
    if ((rd32(r13 + 0x14) & 0x00200000) != 0) {
        r10 = r10 ^ r12;
    }
    flags = rd32(r13 + 0x14);
    if ((flags & 0x04000000) == 0) {
        goto L8790;
    }

    /* 8c078744 */
    (void)callu(0x8c0553fc, targs(0x8c0fc51c, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    fr3 = 1.0f;
    fr7 = rdf32(r13 + 0x0c);
    fr6 = rdf32(r13 + 0x08);
    fr3 = -fr3;
    fr7 = fr7 + fr3;
    fr6 = fr6 + fr3;
    fr5 = rdf32(r13 + 0x04);
    fr3 = 1.0f;
    fr5 = fr5 + fr3;
    fr4 = rdf32(r13);
    fr4 = fr4 + fr3;
    (void)callu(0x8c09000a, targs(r10, rd32(r13 + 0x38), fr4, fr5, fr6, fr7, 0.0f, 0));
    goto L850;

L8790:
    if ((rd32(r13 + 0x14) & 0x10000000) == 0) {
        goto L8808;
    }
    (void)callu(0x8c0553fc, targs(0x8c0fc51c, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    fr3 = 1.0f;
    fr7 = rdf32(r13 + 0x0c);
    fr6 = rdf32(r13 + 0x08);
    fr3 = -fr3;
    fr7 = fr7 + fr3;
    fr6 = fr6 + fr3;
    fr5 = rdf32(r13 + 0x04);
    fr3 = 1.0f;
    fr5 = fr5 + fr3;
    fr4 = rdf32(r13);
    fr4 = fr4 + fr3;
    (void)callu(0x8c08f6b6, targs(r10, rd32(r13 + 0x38), fr4, fr5, fr6, fr7, 0.0f, 0));
    flags = rd32(r13 + 0x14);
    if ((flags & r12) == 0) {
        goto L850;
    }
    if ((flags & 0x40000000) == 0) {
        goto L850;
    }
    (void)callu(0x8c0553fc, targs(0x8c0fc51c, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    r4v = rd32(r13 + 0x44);
    fr3 = rdf32(0x8c0788bc);
    fr7 = rdf32(r13 + 0x0c);
    fr2 = rdf32(0x8c0788c0);
    fr6 = rdf32(r13 + 0x08);
    fr1 = rdf32(0x8c0788c4);
    fr5 = rdf32(r13 + 0x04);
    fr7 = fr7 + fr3;
    fr6 = fr6 + fr2;
    fr5 = fr5 + fr1;
    fr4 = rdf32(r13);
    fr3 = rdf32(0x8c0788c8);
    fr4 = fr4 + fr3;
    (void)callu(0x8c08fc00, targs(r4v, 0, fr4, fr5, fr6, fr7, 0.0f, 0));
    goto L850;

L8808:
    if ((r10 & 0x00080000) == 0) {
        (void)callu(0x8c0553fc, targs(0x8c0fc51c, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    }
    if ((r10 & 0x08000000) == 0) {
        goto L8834;
    }
    fr7 = rdf32(r13 + 0x0c);
    fr6 = rdf32(r13 + 0x08);
    fr5 = rdf32(r13 + 0x04);
    fr4 = rdf32(r13);
    (void)callu(0x8c08f664, targs(r10, rd32(r13 + 0x38), fr4, fr5, fr6, fr7, 0.0f, 0));
    goto L850;

L8834:
    wr32(0x8cffdfe8, r10);
    fr7 = rdf32(r13 + 0x0c);
    fr6 = rdf32(r13 + 0x08);
    fr4 = rdf32(r13);
    fr5 = rdf32(r13 + 0x04);
    (void)callu(0x8c08f1f2, targs(r10 & 0x00080001u, rd32(r13 + 0x38), fr4, fr5, fr6, fr7, 0.0f, r10));

L850:
    r10 = r12;

L852:
    if ((rd32(r13 + 0x14) & 0x2000) == 0) {
        goto L898;
    }
    /* 8c07885a */
    fr3 = rdf32(0x8c0ad6b4);
    r10 = 0x8c0a77a0;
    fr2 = rdf32(r10);
    fr0 = rdf32(0x8c0788e8);
    fr2 = fr2 + fr0 * fr3;
    wrf32(r10, fr2);
    (void)callu(0x8c0553fc, targs(0x8c0fc51c, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0));
    fr4 = rdf32(r13);
    fr7 = rdf32(r13 + 0x0c);
    fr6 = rdf32(r13 + 0x08);
    fr5 = rdf32(r13 + 0x04);
    fr8 = rdf32(0x8c0788f4);
    (void)callf(0x8c073e28, targs(0xff000000u, 0, fr4, fr5, fr6, fr7, fr8, 0));
    fr3 = rdf32(0x8c0788e8);
    fr2 = rdf32(0x8c0ad6b4);
    fr1 = rdf32(r10);
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(r10, fr1);
    r10 = r12;

L898:
    return r10;
}
