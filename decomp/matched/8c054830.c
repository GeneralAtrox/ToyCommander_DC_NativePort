#include "tc_rt.h"

void fn_8c054830(u32 param_1, u32 param_2, u32 param_3)
{
    u32 sp = 0x8cffe000u;
    u32 f = sp - 0x5cu;
    u32 t = f + 0x8u;
    u32 u = f + 0x18u;
    u32 v = f + 0x28u;
    u32 w = f + 0x38u;
    u32 end = t + 0x40u;
    u32 cur;
    f32 ay;
    f32 by;
    f32 az;
    f32 bz;
    f32 dy;
    f32 dz;
    f32 g;
    f32 p4;
    f32 p6;
    f32 l;
    f32 zz;
    f32 rs;
    f32 s;

    /* saved registers: r13, r12, r11, r10 (PR at sp-0x14 is not available here) */
    wr32(sp - 0x4u, sh4_r(13));
    wr32(sp - 0x8u, sh4_r(12));
    wr32(sp - 0xcu, sh4_r(11));
    wr32(sp - 0x10u, sh4_r(10));

    /* copy param_1 block to t, param_2 block to u */
    wr32(t, rd32(param_1));
    wr32(t + 0x4u, rd32(param_1 + 0x4u));
    wr32(t + 0x8u, rd32(param_1 + 0x8u));
    wr32(t + 0xcu, rd32(param_1 + 0xcu));
    wr32(u, rd32(param_2));
    wr32(u + 0x4u, rd32(param_2 + 0x4u));
    wr32(u + 0x8u, rd32(param_2 + 0x8u));
    wr32(u + 0xcu, rd32(param_2 + 0xcu));

    /* copy t block to v, store v and w into frame slots, copy u block to w */
    wr32(f, v);
    wr32(v, rd32(t));
    wr32(v + 0x4u, rd32(t + 0x4u));
    wr32(v + 0x8u, rd32(t + 0x8u));
    wr32(v + 0xcu, rd32(t + 0xcu));
    wr32(f + 0x4u, w);
    wr32(w, rd32(u));
    wr32(w + 0x4u, rd32(u + 0x4u));
    wr32(w + 0x8u, rd32(u + 0x8u));
    wr32(w + 0xcu, rd32(u + 0xcu));

    ay = rdf32(t + 0x4u);
    by = rdf32(u + 0x4u);
    dy = by - ay;
    az = rdf32(t + 0x8u);
    bz = rdf32(u + 0x8u);
    dz = az - bz;
    g = rdf32(0x8c0a77f4u);

    if (dy == 0.0f && dz == 0.0f) {
        return;
    }

    if (dy == 0.0f) {
        p4 = g;
        p6 = 0.0f;
    } else if (dz == 0.0f) {
        p4 = 0.0f;
        p6 = g;
    } else {
        l = dy * dy;
        zz = dz * dz;
        l = zz + l;
        rs = sh4_fsrra(l);
        s = g * rs;
        p4 = dz * s;
        p6 = dy * s;
    }

    wrf32(t + 0x4u, ay - p4);
    wrf32(t + 0x8u, az - p6);
    wrf32(u + 0x4u, by - p4);
    wrf32(u + 0x8u, bz - p6);

    wrf32(v + 0x4u, rdf32(v + 0x4u) + p4);
    wrf32(v + 0x8u, rdf32(v + 0x8u) + p6);
    wrf32(w + 0x4u, rdf32(w + 0x4u) + p4);
    wrf32(w + 0x8u, rdf32(w + 0x8u) + p6);

    /* do { call(cur, param_3); call(cur + 0x10, param_3); cur += 0x20; } while (cur < end);
     * r14 is never written by this function; the callee advances it, so it is left alone. */
    cur = t;
    do {
        TcArgs a = {0};
        a.r[0] = cur;
        a.r[1] = param_3;
        tc_call(0x8c058382u, &a);
        a.r[0] = cur + 0x10u;
        tc_call(0x8c058382u, &a);
        cur += 0x20u;
    } while (cur < end);

    /* live r14 (advanced by the callees) minus 0x20 */
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);
}
