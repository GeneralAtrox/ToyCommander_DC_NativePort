#include "tc_rt.h"

void fn_8c053fd8(u32 param_r4, u32 param_r5, u32 param_r6)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 p = param_r4;
    u32 node = 0;
    u32 flags = 0;
    u32 q = 0;
    /* Frame slots of the original (r15+0, +4, +0x10, +0x14) and float temporaries. */
    f32 s0 = 0.0f;
    f32 s4 = 0.0f;
    f32 s14 = 0.0f;
    f32 s16 = 0.0f;
    f32 fa = 0.0f;
    f32 fb = 0.0f;
    f32 fz = 0.0f;
    f32 fw = 0.0f;
    f32 fq = 0.0f;
    f32 fr = 0.0f;
    f32 fm = 0.0f;
    f32 fu = 0.0f;
    f32 fp = 0.0f;
    f32 fx = 0.0f;
    f32 vv = 0.0f;
    f32 n34 = 0.0f;
    f32 n38 = 0.0f;
    f32 n3c = 0.0f;
    f32 pc = 0.0f;
    f32 p10 = 0.0f;
    f32 p14 = 0.0f;

    /* Prologue: zero six floats at p. */
    wrf32(p, 0.0f);
    wrf32(p + 0x8, 0.0f);
    wrf32(p + 0x4, 0.0f);
    wrf32(p + 0xc, 0.0f);
    wrf32(p + 0x14, 0.0f);
    wrf32(p + 0x10, 0.0f);

    node = rd32(0x8c0fc3d4u);
    while (node != 0) {
        flags = rd32(node + 0x30);
        if ((flags & 0x80000000u) == 0) {
            goto next;
        }
        if ((flags & 1u) != 0) {
            /* LAB_8c054030 */
            args.r[0] = node + 0x64;
            tc_call(0x8c063588u, &args);
            args.r[0] = param_r6;
            s4 = tc_callf(0x8c061270u, &args);
            if (rd32(0x8c0fc3c0u) == 0) {
                s4 = -s4;
            }
            if (!(s4 > rdf32(0x8c054064u))) {
                goto next;
            }
            s16 = 1.0f;
            goto l18e;
        }

        /* LAB_8c0540a0 */
        args.r[0] = param_r5;
        tc_call(0x8c063588u, &args);
        args.r[0] = node + 0x58;
        tc_call(0x8c063606u, &args);
        s14 = tc_callf(0x8c061208u, &args);
        if (!(rdf32(node + 0x50) > s14)) {
            goto next;
        }
        s16 = sh4_fsrra(s14);
        args.r[0] = param_r6;
        s4 = tc_callf(0x8c061270u, &args);
        if (rd32(0x8c0fc3c0u) == 0) {
            s4 = -s4;
        }
        if (!(s4 > rdf32(0x8c0542b0u))) {
            goto next;
        }
        if ((flags & 8u) == 0) {
            goto l152;
        }
        args.r[0] = node + 0x64;
        s0 = tc_callf(0x8c061270u, &args);
        if (!(s0 > rdf32(0x8c0542b0u))) {
            goto next;
        }

        /* LAB_8c05410a */
        args.r[0] = node + 0x64;
        args.fr[0] = s0;
        fw = tc_callf(0x8c0612b0u, &args);
        vv = s0 * s0;
        s0 = vv;
        fq = rdf32(node + 0x44);
        fq = fq * vv;
        fq = fq - fw;
        if (!(fq > rdf32(0x8c0542b0u))) {
            goto next;
        }
        fa = rdf32(node + 0x40);
        fa = fa * vv;
        if (!(fw > fa)) {
            goto l152;
        }
        fa = rdf32(node + 0x48);
        fa = fa * vv;
        fb = fq / fa;
        fa = s16 * fb;
        s16 = fa;

l152:
        if (!(s14 > rdf32(node + 0x4c))) {
            goto l178;
        }
        fa = rdf32(node + 0x50);
        fa = fa - s14;
        fb = rdf32(node + 0x54);
        fb = fa * fb;
        fa = s16 * fb;
        s16 = fa;

l178:
        s4 = s4 * s16;
        if (!(s4 > rdf32(0x8c0542b0u))) {
            goto l1b2;
        }

l18e:
        fa = rdf32(p);
        fb = rdf32(p + 0x4);
        fz = rdf32(p + 0x8);
        n34 = rdf32(node + 0x34);
        n38 = rdf32(node + 0x38);
        n3c = rdf32(node + 0x3c);
        fa = fa + s4 * n34;
        fb = fb + s4 * n38;
        fz = fz + s4 * n3c;
        wrf32(p + 0x8, fz);
        wrf32(p + 0x4, fb);
        wrf32(p, fa);

l1b2:
        q = rd32(0x8c0fc398u);
        if ((rd32(q) & 4u) == 0) {
            goto next;
        }
        /* LAB_8c0541be */
        args.r[0] = param_r6;
        args.r[1] = 0x8c0fc3d8u;
        fz = tc_callf(0x8c0612ccu, &args);
        args.r[0] = param_r6;
        fa = tc_callf(0x8c061270u, &args);
        fx = fz * fa;
        fx = fx * 2.0f;
        args.r[0] = 0x8c0fc3d8u;
        fb = tc_callf(0x8c061270u, &args);
        fx = fx - fb;
        fq = s16 * fx;
        if (!(fq > rdf32(0x8c0542b0u))) {
            goto next;
        }

        /* LAB_8c0541ee */
        q = rd32(0x8c0fc398u);
        fr = fq;
        fu = rdf32(q + 0x28);
        fp = fu * fr;
        fx = fu - fp;
        n34 = rdf32(node + 0x34);
        pc = rdf32(p + 0xc);
        fx = fx + fr;
        n38 = rdf32(node + 0x38);
        p10 = rdf32(p + 0x10);
        p14 = rdf32(p + 0x14);
        n3c = rdf32(node + 0x3c);
        fm = fr / fx;
        p14 = p14 + fm * n3c;
        p10 = p10 + fm * n38;
        pc = pc + fm * n34;
        wrf32(p + 0x14, p14);
        wrf32(p + 0x10, p10);
        wrf32(p + 0xc, pc);

next:
        node = rd32(node + 0x70);
    }
}
