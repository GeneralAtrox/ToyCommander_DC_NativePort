#include "tc_rt.h"

/* Copies one 12-byte vertex (three words) from src to dst. */
static void copy_vec(u32 dst, u32 src)
{
    wr32(dst, rd32(src));
    wr32(dst + 4, rd32(src + 4));
    wr32(dst + 8, rd32(src + 8));
}

/* jsr 0x8c061378 with r4 = a, r5 = b; returns fr0. */
static f32 call_pair(u32 a, u32 b)
{
    TcArgs args = {0};

    args.r[0] = a;
    args.r[1] = b;
    return tc_callf(0x8c061378u, &args);
}

/* One vertex v (r5) against the six running extremes kept in the frame at sp (r15). */
static void scan_vertex(u32 sp, u32 v)
{
    if (rdf32(sp + 0x54) > rdf32(v)) {
        copy_vec(sp + 0x54, v);
    }
    if (rdf32(v) > rdf32(sp + 0x48)) {
        copy_vec(sp + 0x48, v);
    }
    if (rdf32(sp + 0x40) > rdf32(v + 4)) {
        copy_vec(sp + 0x3c, v);
    }
    if (rdf32(v + 4) > rdf32(sp + 0x34)) {
        copy_vec(sp + 0x30, v);
    }
    if (rdf32(sp + 0x2c) > rdf32(v + 8)) {
        copy_vec(sp + 0x24, v);
    }
    if (rdf32(v + 8) > rdf32(sp + 0x20)) {
        copy_vec(sp + 0x18, v);
    }
}

void fn_8c0600a8(u32 param_1)
{
    /* r15 after the prologue: 0x8cffe000 - 0x14 (r10..r13, PR pushed) - 0x60 (frame). */
    u32 sp = 0x8cffe000u - 0x14u - 0x60u;
    u32 p = param_1;
    u32 q;
    u32 i;
    u32 qi;
    u32 p4;
    u32 p5;
    f32 g = rdf32(0x8c0a0ee4u);
    f32 ng = -g;
    f32 kk = rdf32(0x8c060574u);
    f32 r1;
    f32 r2;
    f32 r3;
    f32 a1;
    f32 a2;
    f32 rad;
    f32 d;
    f32 cur;
    f32 inv;
    f32 t;
    f32 h;
    f32 hh;
    f32 w;
    f32 ow;
    f32 px;
    f32 py;
    f32 pz;
    f32 qx;
    f32 qy;
    f32 qz;
    f32 sx;
    f32 sy;
    f32 sz;

    /* Frame init: min trackers (+g) at 0x24, 0x3c, 0x54; max trackers (-g) at 0x18, 0x30, 0x48. */
    wrf32(sp + 0x24, g);
    wrf32(sp + 0x28, g);
    wrf32(sp + 0x2c, g);
    copy_vec(sp + 0x3c, sp + 0x24);
    copy_vec(sp + 0x54, sp + 0x24);
    wrf32(sp + 0x18, ng);
    wrf32(sp + 0x20, ng);
    wrf32(sp + 0x1c, ng);
    copy_vec(sp + 0x30, sp + 0x18);
    copy_vec(sp + 0x48, sp + 0x18);

    /* Eight vertices at p+0x10 .. p+0x6c; four per pass, as in the original. */
    q = p + 0x10u;
    while (q < p + 0x70u) {
        scan_vertex(sp, q);
        q += 12u;
        scan_vertex(sp, q);
        q += 12u;
        scan_vertex(sp, q);
        q += 12u;
        scan_vertex(sp, q);
        q += 12u;
    }

    /* Distances between the extreme pairs: E-F (x), C-D (y), A-B (z). */
    r1 = call_pair(sp + 0x48, sp + 0x54);
    wrf32(sp + 8, r1);
    r2 = call_pair(sp + 0x30, sp + 0x3c);
    wrf32(sp + 4, r2);
    r3 = call_pair(sp + 0x18, sp + 0x24);

    /* Pick the pair with the largest distance. */
    a1 = rdf32(sp + 8);
    a2 = rdf32(sp + 4);
    if (a2 > a1) {
        p4 = sp + 0x30;
        p5 = sp + 0x3c;
        a1 = a2;
    } else {
        p4 = sp + 0x48;
        p5 = sp + 0x54;
    }
    if (r3 > a1) {
        p4 = sp + 0x18;
        p5 = sp + 0x24;
    }

    /* Centre = (p4 + p5) * 0.5, stored at p. */
    sx = rdf32(p5) + rdf32(p4);
    sy = rdf32(p5 + 4) + rdf32(p4 + 4);
    sz = rdf32(p5 + 8) + rdf32(p4 + 8);
    wrf32(p + 8, sz);
    wrf32(p + 4, sy);
    wrf32(p, sx);
    px = rdf32(p) * kk;
    py = rdf32(p + 4) * kk;
    pz = rdf32(p + 8) * kk;
    wrf32(p + 8, pz);
    wrf32(p + 4, py);
    wrf32(p, px);

    /* Radius = sqrt(distance from centre to p4). */
    d = call_pair(p4, p);
    wrf32(sp, d);
    rad = sh4_fsqrt_rm(d);
    wrf32(p + 0xc, rad);

    /* Grow the sphere for each vertex outside it. */
    for (i = 0; i < 8u; i++) {
        qi = p + 0x10u + 12u * i;
        d = call_pair(p, qi);
        cur = rdf32(sp);
        if (d > cur) {
            inv = sh4_fsrra(d);
            t = 1.0f / inv;
            h = (rdf32(p + 0xc) + t) * kk;
            wrf32(p + 0xc, h);
            hh = h * h;
            w = inv * h;
            wrf32(sp, hh);

            px = rdf32(p) * w;
            py = rdf32(p + 4) * w;
            pz = rdf32(p + 8) * w;
            wrf32(p + 8, pz);
            wrf32(p + 4, py);
            wrf32(p, px);

            ow = 1.0f - w;
            qx = rdf32(qi) * ow;
            qy = rdf32(qi + 4) * ow;
            qz = rdf32(qi + 8) * ow;
            wrf32(sp + 0x14, qz);
            wrf32(sp + 0x10, qy);
            wrf32(sp + 0xc, qx);

            sx = rdf32(p) + rdf32(sp + 0xc);
            sy = rdf32(p + 4) + rdf32(sp + 0x10);
            sz = rdf32(p + 8) + rdf32(sp + 0x14);
            wrf32(p + 8, sz);
            wrf32(p + 4, sy);
            wrf32(p, sx);
        }
    }
}
