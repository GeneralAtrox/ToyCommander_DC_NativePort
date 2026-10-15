#include "tc_rt.h"

/* "lds Rn,FPUL; float FPUL,FRn" for a signed int, with the cmp/pz fix-up:
 * a negative value gets 2^32 added (the 0x4f800000 literal) as a second f32 add. */
static f32 fpul_to_f32(s32 v)
{
    f32 f = (f32)v;

    if (v < 0) {
        f = f + 4294967296.0f;
    }
    return f;
}

static void make_args(TcArgs *a, u32 frame, u32 r4, u32 r5, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    u32 k;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = 0u;
    a->r[3] = 0u;
    a->fr[0] = fr4;
    a->fr[1] = fr5;
    a->fr[2] = fr6;
    a->fr[3] = fr7;
    a->fr[4] = 0.0f;
    a->fr[5] = 0.0f;
    a->fr[6] = 0.0f;
    a->fr[7] = 0.0f;
    for (k = 0u; k < 8u; k++) {
        a->s[k] = rd32(frame + 4u * k);
    }
}

static void call_gen(u32 frame, u32 target, u32 r4, u32 r5, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a;

    make_args(&a, frame, r4, r5, fr4, fr5, fr6, fr7);
    (void)tc_call(target, &a);
}

static f32 callf_gen(u32 frame, u32 target, u32 r4, u32 r5, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a;

    make_args(&a, frame, r4, r5, fr4, fr5, fr6, fr7);
    return tc_callf(target, &a);
}

/* One unrolled copy of the object loop (object index i at obj, stride 620).
 * o68/o64 are the frame slots used for the two converted fields; c_* are the
 * literal-pool float constants of this copy. Returns the updated r10. */
static s32 slot(u32 frame, u32 i, u32 obj, s32 r10, u32 o68, u32 o64,
                u32 c_cmp, u32 c_fr6, u32 c_fr4, u32 c_fr3, u32 c_fr2)
{
    u32 ptr;
    u32 q;
    u32 n;
    u32 r5v;
    s32 v;
    s32 s;
    f32 a;
    f32 b;
    f32 d;
    f32 f0;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 fa;
    f32 fb;
    f32 fc;

    if ((rd32(obj) & 0xbu) == 0u) {
        return r10;
    }
    if (rd32(0x8c0a5ac4u) != 0u && r10 < (s32)rd32(0x8c0a72f4u)) {
        call_gen(frame, rd32(0x8c0fc460u), 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    call_gen(frame, 0x8c04041au, i, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    wr32(0x8c0a72f8u, i);
    call_gen(frame, 0x8c03ec88u, i, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    call_gen(frame, 0x8c04630au, obj, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

    ptr = rd32(obj + 0x84u);
    if (ptr == 0u) {
        goto path_b;
    }
    if (rd32(0x8c0a5ac4u) != 0u && (rd32(ptr + 0x64u) & 2u) != 0u) {
        goto path_b;
    }
    call_gen(frame, 0x8c0192e0u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    if (rd32(obj + 0x94u) != 0u && rd32(obj + 0x98u) == 0u) {
        goto path_c;
    }
    wr32(frame, ptr);
    if ((rd32(ptr + 0x64u) & 0x4000u) == 0u) {
        goto path_d;
    }

    a = fpul_to_f32((s32)rd32(0x8c0a76c4u));
    b = fpul_to_f32((s32)rd32(ptr));
    b = b + rdf32(c_cmp);
    if (a > b) {
        goto path_d;
    }
    q = rd32(ptr + 0x10cu);
    if (rd32(q + 0x2b8u) != 0u && rd32(obj + 0x23cu) == 0u) {
        goto path_d;
    }
    call_gen(frame, 0x8c0553fcu, 0x8c0fc59cu, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    v = (s32)(rd32(0x8c0a76c4u) - rd32(ptr));
    d = fpul_to_f32(v);
    f6 = rdf32(c_fr6);
    f4 = rdf32(c_fr4);
    f0 = callf_gen(frame, 0x8c04f16cu, 0u, 0u, f4, 0.0f, f6, d);
    s = sh4_ftrc(f0);
    wr32(frame, (u32)s);
    n = 0x00ff0000u | ((u32)s << 24);
    fa = (f32)(s32)rd32(obj + 0x68u);
    wrf32(frame + o68, fa);
    fb = (f32)(s32)rd32(obj + 0x70u);
    fc = (f32)(s32)rd32(obj + 0x64u);
    f7 = fa + fb;
    wrf32(frame + o64, fc);
    fb = (f32)(s32)rd32(obj + 0x6cu);
    f6 = fc + fb;
    f5 = rdf32(frame + o68);
    call_gen(frame, 0x8c0512d0u, n, 0u, fc, f5, f6, f7);

path_d:
    call_gen(frame, 0x8c03eef8u, i, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    call_gen(frame, 0x8c03fdbeu, i, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

path_c:
    if (rd32(0x8c0a72fcu) == 2u) {
        n = rd32(0x8c0a76c4u) * 40u;
        f0 = callf_gen(frame, 0x8c0611c8u, n, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        f3 = rdf32(c_fr3);
        f2 = rdf32(c_fr2);
        f0 = f0 * f3;
        f4 = rdf32(obj + 0x7cu);
        f4 = f4 + f2;
        f5 = rdf32(obj + 0x80u);
        s = sh4_ftrc(f0);
        n = 0x80u + (u32)s;
        r5v = 0x00ffffffu | ((u32)(u8)n << 24);
        f5 = f5 + f2;
        call_gen(frame, 0x8c015df6u, 0x40000009u, r5v, f4, f5, 0.0f, 0.0f);
    }

path_a:
    if (rd32(0x8c0a5ac4u) != 0u) {
        r10 = (s32)((u32)r10 - 1u);
        if (r10 > 0) {
            call_gen(frame, 0x8c057a86u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
    return r10;

path_b:
    if (rd32(0x8c0a5ac4u) == 0u) {
        return r10;
    }
    call_gen(frame, 0x8c02f48cu, i, 0u, 0.0f, 0.0f, 0.0f, 0.0f);
    goto path_a;
}

void fn_8c01937c(void)
{
    const u32 frame = 0x8cffdfc0u;
    s32 r10;

    wr32(0x8c0c78a0u, 0x8c0c73d8u);
    wr32(0x8c0fc3c8u, rd32(0x8c0c73d8u));
    wr32(0x8c0fc3ccu, rd32(0x8c0c73dcu));
    wr32(0x8c0fc3d0u, rd32(0x8c0c73e0u));
    wrf32(0x8c0a77a0u, rdf32(0x8c01949cu));
    wrf32(0x8c0a77a4u, rdf32(0x8c01949cu));
    r10 = (s32)rd32(0x8c0a72f4u);
    call_gen(frame, 0x8c048658u, 0u, 0u, 0.0f, 0.0f, 0.0f, 0.0f);

    r10 = slot(frame, 0u, 0x8c0d5904u, r10, 0xcu, 0x10u,
               0x8c0194d4u, 0x8c0195c0u, 0x8c0195c4u, 0x8c0195e4u, 0x8c0195ecu);
    r10 = slot(frame, 1u, 0x8c0d5b70u, r10, 0x18u, 0x1cu,
               0x8c019724u, 0x8c019804u, 0x8c019808u, 0x8c019828u, 0x8c019830u);
    r10 = slot(frame, 2u, 0x8c0d5ddcu, r10, 0x4u, 0x8u,
               0x8c019968u, 0x8c019a48u, 0x8c019a4cu, 0x8c019a6cu, 0x8c019a74u);
    (void)slot(frame, 3u, 0x8c0d6048u, r10, 0x14u, 0x20u,
               0x8c019bacu, 0x8c019cd0u, 0x8c019cd4u, 0x8c019cf4u, 0x8c019cfcu);
}
