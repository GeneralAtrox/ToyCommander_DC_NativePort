#include "tc_rt.h"

/* Reference (positive control): transform `count` xyz vertices by XMTRX and write
   (x', a.v * 1/x', b.v * 1/x', 1/x' or -1) records of 16 bytes. Advances both cursors. */
u32 fn_8c062174(u32 param_1, u32 param_2, s32 param_3)
{
    u32 count = (u32)param_3;
    u32 dst;
    u32 src;
    f32 v[4];
    f32 a[4];
    f32 b[4];
    f32 clip;
    f32 inv;
    f32 p;
    f32 q;
    int near_ok;

    if (count == 0) {
        return 1;
    }
    dst = rd32(param_1) + 0xc;
    src = rd32(param_2);
    clip = rdf32(0x8c0fd5fc);
    a[0] = rdf32(0x8c0fd5f0);
    a[1] = 0.0f;
    a[2] = -rdf32(0x8c0fd604);
    a[3] = 0.0f;
    b[0] = rdf32(0x8c0fd5f4);
    b[1] = -rdf32(0x8c0fd608);
    b[2] = 0.0f;
    b[3] = 0.0f;
    v[2] = rdf32(src);
    v[1] = rdf32(src + 4);
    v[0] = rdf32(src + 8);
    v[3] = 1.0f;
    src += 12;
    sh4_ftrv(v);
    for (;;) {
        inv = 1.0f / v[0];
        b[3] = 0.0f;
        a[3] = 0.0f;
        near_ok = v[0] > clip;
        p = sh4_fipr(v, b);
        q = sh4_fipr(v, a);
        b[3] = p;
        a[3] = q;
        if ((dst & 0x10) == 0) {
            wr32(dst, 0xfffffff4); /* movca.l r0,@r4 (r0 = -12) on every other record */
        }
        wrf32(dst - 12, v[0]);
        v[2] = rdf32(src);
        v[1] = rdf32(src + 4);
        v[0] = rdf32(src + 8);
        src += 12;
        wr32(dst, 0xffffffff);
        if (near_ok) {
            p = p * inv;
            wrf32(dst, inv);
            q = q * inv;
        }
        b[3] = p;
        a[3] = q;
        count -= 1;
        sh4_ftrv(v);
        if (count == 0) {
            break;
        }
        wrf32(dst - 4, p);
        wrf32(dst - 8, q);
        dst += 0x10;
    }
    wrf32(dst - 4, p);
    wrf32(dst - 8, q);
    wr32(param_2, src - 12);
    wr32(param_1, dst + 4);
    return param_1;
}
