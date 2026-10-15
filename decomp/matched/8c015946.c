#include "tc_rt.h"

void fn_8c015946(u32 param_r4, u32 param_r5, u32 param_r6)
{
    /* sp = r15 after the prologue (fixed by the harness, not an input). */
    u32 sp = 0x8cffdfd8u;
    u32 g_flags = 0x8c0c6c3cu; /* r13 */
    u32 g_ptr = 0x8c0fd678u;   /* r12: holds a pointer */
    TcArgs a = { 0 };
    u32 ret;
    u32 sel;
    u32 p;
    f32 v;
    f32 d;
    f32 two;
    f32 c1;

    wr32(sp + 0xc, param_r4);
    wr32(sp, param_r5);
    wr32(sp + 0x8, param_r6);
    wr8(g_flags, (u8)((rd8(g_flags) & 0xcf) | 0x10));
    wr8(g_flags, (u8)(rd8(g_flags) | 0x08));
    wr32(g_flags + 0xc, rd32(sp));

    a.r[0] = rd32(sp);
    ret = tc_call(0x8c014e38u, &a);

    if (ret == 0) {
        wr8(g_flags + 0xa, (u8)(rd8(g_flags + 0xa) | 0x08));
        sel = 0x8c0a77a0u;
    } else {
        wr8(g_flags + 0xa, (u8)(rd8(g_flags + 0xa) & 0xf7));
        sel = 0x8c0a77a4u;
    }

    v = rdf32(sel);
    wrf32(sp + 4, v);
    c1 = rdf32(0x8c015a7cu);
    d = rdf32(sp + 4) - c1;
    wrf32(sp + 4, d);

    wrf32(rd32(g_ptr), 0.0f);
    wrf32(rd32(g_ptr) + 4, 0.0f);

    two = 1.0f + 1.0f;
    p = rd32(g_ptr);
    if ((rd8(g_flags + 0xa) & 0x4) == 0) {
        wrf32(p + 8, 1.0f);
    } else {
        wrf32(p + 8, two);
    }

    p = rd32(g_ptr);
    if ((rd8(g_flags + 0xa) & 0x2) == 0) {
        wrf32(p + 0xc, 1.0f);
    } else {
        wrf32(p + 0xc, two);
    }

    a.r[0] = rd32(sp + 0x8);
    a.r[1] = sp + 0x10;
    tc_call(0x8c055094u, &a);

    a.r[0] = g_flags;
    tc_call(0x8c0553fcu, &a);

    a.r[0] = rd32(sp + 0xc);
    a.r[1] = rd32(g_ptr);
    a.r[2] = sp + 0x10;
    a.fr[0] = rdf32(0x8c015a98u);
    a.fr[1] = 1.0f;
    a.fr[2] = rdf32(sp + 4);
    tc_call(0x8c066388u, &a);
}
