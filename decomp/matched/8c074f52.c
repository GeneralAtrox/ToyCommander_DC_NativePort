#include "tc_rt.h"

void fn_8c074f52(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    /* r15 at entry is 0x8cffe000; prologue pushes 16 bytes and does add #-0x20 */
    u32 sp = 0x8cffdfd0u;
    u32 g1 = 0x8c0fc398u;
    u32 g2 = 0x8c0fc3c8u;
    u32 flags;
    u32 p;
    u32 ret;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr11;

    /* push r12 (= param_r4) at sp+0x28 */
    wr32(sp + 0x28u, param_r4);

    /* r13 = **(0x8c0fc398) : flags word */
    flags = rd32(rd32(g1));

    /* jsr @r3 with r4 = sp+8, r5 = param_r5, r6 = param_r6 */
    a.r[0] = sp + 8u;
    a.r[1] = param_r5;
    a.r[2] = param_r6;
    a.r[3] = 0u;
    ret = tc_call(0x8c053fd8u, &a);
    (void)ret;

    if ((flags & 1u) != 0u) {
        /* LAB_8c074f72 */
        p = rd32(g1);
        fr7 = rdf32(p + 4u);
        fr8 = rdf32(g2);
        fr6 = rdf32(p + 8u);
        fr9 = rdf32(g2 + 4u);
        fr8 = fr8 * fr7;
        fr4 = rdf32(p + 12u);
        fr5 = rdf32(g2 + 8u);
        fr9 = fr9 * fr6;
        fr5 = fr5 * fr4;
        wrf32(param_r4 + 8u, fr5);
        wrf32(param_r4 + 4u, fr9);
        wrf32(param_r4, fr8);
    } else {
        /* LAB_8c074f98 */
        fr4 = 0.0f;
        wrf32(param_r4, fr4);
        wrf32(param_r4 + 8u, fr4);
        wrf32(param_r4 + 4u, fr4);
    }

    /* LAB_8c074fa6 */
    if ((flags & 2u) != 0u) {
        /* LAB_8c074fae */
        p = rd32(g1);
        fr3 = rdf32(sp + 8u);
        fr8 = rdf32(param_r4);
        fr9 = rdf32(param_r4 + 4u);
        fr10 = rdf32(param_r4 + 8u);
        wrf32(sp + 4u, fr3);
        fr7 = rdf32(p + 0x10u);
        fr11 = rdf32(sp + 0x0cu);
        fr5 = rdf32(p + 0x14u);
        fr8 = fr8 + fr7 * fr3;
        fr4 = rdf32(p + 0x18u);
        fr9 = fr9 + fr5 * fr11;
        fr6 = rdf32(sp + 0x10u);
        fr10 = fr10 + fr4 * fr6;
        wrf32(param_r4 + 8u, fr10);
        wrf32(param_r4 + 4u, fr9);
        wrf32(param_r4, fr8);
    }

    /* LAB_8c074fe2 */
    if ((flags & 4u) != 0u) {
        /* LAB_8c074fe6 */
        p = rd32(g1);
        fr11 = rdf32(sp + 0x14u);
        fr10 = rdf32(param_r4);
        fr3 = rdf32(sp + 0x18u);
        fr8 = rdf32(param_r4 + 4u);
        fr9 = rdf32(param_r4 + 8u);
        wrf32(sp, fr3);
        fr5 = rdf32(p + 0x1cu);
        fr7 = rdf32(sp + 0x1cu);
        fr10 = fr10 + fr5 * fr11;
        fr6 = rdf32(p + 0x20u);
        fr4 = rdf32(p + 0x24u);
        fr8 = fr8 + fr6 * fr3;
        fr9 = fr9 + fr4 * fr7;
        wrf32(param_r4 + 8u, fr9);
        wrf32(param_r4 + 4u, fr8);
        wrf32(param_r4, fr10);
    }
}
