#include "tc_rt.h"

void fn_8c08fc00(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    /* Frame: r15 at entry 0x8cffe000; 5 pushes (0x14) then add #-0x44. */
    u32 sp = 0x8cffdfa8u;
    u32 p = param_r4;
    f32 a = param_fr4;
    f32 b = param_fr5;
    f32 c = param_fr6;
    f32 d = param_fr7;
    TcArgs args;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 t;
    f32 m;
    f32 x;
    f32 y;
    f32 z;
    f32 g;
    f32 w;
    f32 v;
    f32 u;

    /* Prologue: save r13, r12, r11, r10 (sts.l PR not modelled: no PR access). */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));

    /* Spill the parameters into the frame. */
    wrf32(sp + 0x08u, b);
    wrf32(sp + 0x30u, c);
    wrf32(sp + 0x2cu, d);

    /* Block 1. */
    k1 = rdf32(0x8c08fd48u);
    t = c - a;
    m = k1 * t;
    x = a + m;
    wrf32(sp + 0x00u, x);
    t = d - b;
    m = k1 * t;
    y = b + m;
    wrf32(sp + 0x04u, y);
    g = rdf32(0x8c0a77a0u);
    wrf32(sp + 0x10u, g);
    k2 = rdf32(0x8c08fd50u);
    z = a + k2;
    wrf32(sp + 0x1cu, z);
    wrf32(sp + 0x34u, 0.0f);
    wrf32(sp + 0x38u, z);
    wrf32(sp + 0x3cu, y);
    wrf32(sp + 0x40u, g);
    args.r[0] = sp + 0x34u;
    args.r[1] = p;
    args.r[2] = 0xe0000000u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    (void)tc_call(0x8c058360u, &args);

    /* Block 2. */
    g = rdf32(0x8c0a77a0u);
    wrf32(sp + 0x24u, g);
    k2 = rdf32(0x8c08fd50u);
    w = b + k2;
    wrf32(sp + 0x28u, w);
    wrf32(sp + 0x34u, 0.0f);
    wrf32(sp + 0x38u, x);
    wrf32(sp + 0x3cu, w);
    wrf32(sp + 0x40u, g);
    args.r[0] = sp + 0x34u;
    args.r[1] = p;
    args.r[2] = 0xe0000000u;
    args.r[3] = 0u;
    (void)tc_call(0x8c058360u, &args);

    /* Block 3. */
    g = rdf32(0x8c0a77a0u);
    wrf32(sp + 0x20u, g);
    k3 = rdf32(0x8c08fd5cu);
    v = d + k3;
    wrf32(sp + 0x14u, v);
    wrf32(sp + 0x34u, 0.0f);
    wrf32(sp + 0x38u, x);
    wrf32(sp + 0x3cu, v);
    wrf32(sp + 0x40u, g);
    args.r[0] = sp + 0x34u;
    args.r[1] = p;
    args.r[2] = 0xe0000000u;
    args.r[3] = 0u;
    (void)tc_call(0x8c058360u, &args);

    /* Block 4. */
    g = rdf32(0x8c0a77a0u);
    wrf32(sp + 0x0cu, g);
    k3 = rdf32(0x8c08fd5cu);
    u = c + k3;
    wrf32(sp + 0x18u, u);
    wrf32(sp + 0x34u, 0.0f);
    wrf32(sp + 0x38u, u);
    wrf32(sp + 0x3cu, y);
    wrf32(sp + 0x40u, g);
    args.r[0] = sp + 0x34u;
    args.r[1] = p;
    args.r[2] = 0xf0000000u;
    args.r[3] = 0u;
    (void)tc_call(0x8c058360u, &args);
}
