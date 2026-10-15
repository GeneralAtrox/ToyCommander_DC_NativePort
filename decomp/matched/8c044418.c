#include "tc_rt.h"

u32 fn_8c044418(u32 param_2, u32 param_3)
{
    /* Entry r15 is 0x8cffe000. The prologue saves r8-r13 and PR below it; those saved values are
       caller state this function cannot see, so they are not written. Locals live at sp. */
    u32 sp = 0x8cffe000u - 0x2cu;
    u32 r8 = 0;
    u32 r12 = 0;
    u32 mode;
    u32 r3;
    u32 g;
    u32 p;
    u32 x;
    u32 y;
    u32 z;
    u32 z2;
    u32 f;
    u32 t0;
    u32 t1;
    u32 r0v;
    int big;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    TcArgs a = { { 0 }, { 0 }, { 0 } };

    mode = rd32(param_3);
    if (mode != 1 && mode != 3 && mode != 5 && mode != 6) {
        return 0;
    }

    g = rd32(0x8c0c78a0u);
    p = rd32(g + 0xccu);
    r3 = 1;
    if ((s32)rd32(param_2) < (s32)rd32(p + 0x3cu) &&
        (s32)rd32(param_2 + 0x4u) < (s32)rd32(p + 0x40u) &&
        (s32)rd32(param_2 + 0x8u) < (s32)rd32(p + 0x44u) &&
        (s32)rd32(param_2 + 0xcu) <= (s32)rd32(p + 0x3cu) &&
        (s32)rd32(param_2 + 0x10u) <= (s32)rd32(p + 0x40u) &&
        (s32)rd32(param_2 + 0x14u) <= (s32)rd32(p + 0x44u)) {
        r3 = 0;
    }
    wr32(sp, r3);
    if (r3 == 0) {
        a.r[0] = param_2;
        if (tc_call(0x8c0432a8u, &a) == 0) {
            return 1;
        }
    }

    mode = rd32(param_3);
    if (mode != 1) {
        if (mode == 3) {
            x = rd32(param_3 + 0x4u);
            wr32(x + 0x64u, rd32(x + 0x64u) | 0x2u);
            return 0;
        }
        if (mode == 5) {
            a.r[0] = rd32(param_3 + 0x4u);
            tc_call(0x8c016dc0u, &a);
            return 0;
        }
        if (mode == 6) {
            a.r[0] = rd32(param_3 + 0x4u);
            tc_call(0x8c010f10u, &a);
            return 0;
        }
        return 1;
    }

    x = rd32(param_3 + 0x4u);
    y = rd32(x + 0x108u);
    z = rd32(x + 0x10cu);
    r3 = rd32(x + 0x100u);
    big = (s32)rd32(r3) >= 5;
    if (big) {
        f = rd32(y + 0x30u);
        if ((f & 0x1u) != 0) {
            wr32(y + 0x30u, f & 0xfffffffeu);
            r12 = 1;
        } else {
            r12 = r8;
        }
    }

    fr4 = rdf32(z);
    fr6 = rdf32(z + 0x8u);
    fr5 = rdf32(z + 0x4u);
    wrf32(y + 0x2cu, fr6);
    wrf32(y + 0x28u, fr5);
    wrf32(y + 0x24u, fr4);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.r[0] = y;
    a.r[1] = rd32(z + 0xcu);
    a.r[2] = rd32(z + 0x10u);
    a.r[3] = rd32(z + 0x14u);
    tc_call(0x8c0624b6u, &a);

    if (big && r12 != 0) {
        if (rd32(y + 0x34u) != 0 && (rd8(y + 0x30u) & 0x1u) != 0x1u) {
            a.r[0] = sp + 0x4u;
            a.r[1] = y;
            a.r[2] = rd32(y + 0x34u) + 0xcu;
            tc_call(0x8c062d38u, &a);
            fr7 = rdf32(y + 0x24u);
            fr8 = rdf32(sp + 0x4u);
            fr5 = rdf32(y + 0x28u);
            fr9 = rdf32(sp + 0x8u);
            fr7 = fr7 + fr8;
            fr6 = rdf32(y + 0x2cu);
            fr4 = rdf32(sp + 0xcu);
            fr5 = fr5 + fr9;
            fr6 = fr6 + fr4;
            wrf32(y + 0x2cu, fr6);
            wrf32(y + 0x28u, fr5);
            wrf32(y + 0x24u, fr7);
            wr32(y + 0x30u, rd32(y + 0x30u) | 0x1u);
        }
    }

    fr4 = rdf32(0x8c044638u);
    f = rd32(x + 0x64u);
    if ((f & 0x20u) != 0) {
        t0 = rd32(z + 0xccu);
        t1 = rd32(z + 0xc8u);
        wr32(z + 0xd8u, t1);
        wr32(z + 0xdcu, t0);
        t1 = rd32(z + 0xd0u);
        wr32(z + 0xe0u, t1);
        fr3 = rdf32(z + 0xd4u);
        fr3 = fr3 * fr4;
        wrf32(z + 0xe4u, fr3);
        wr32(z + 0xe8u, r8);
    }

    f = rd32(x + 0x64u);
    if ((f & 0x80u) != 0) {
        z2 = rd32(x + 0x10cu);
        t0 = rd32(z + 0xccu);
        t1 = rd32(z + 0xc8u);
        wr32(z2 + 0x1f8u, t1);
        wr32(z2 + 0x1fcu, t0);
        t1 = rd32(z + 0xd0u);
        wr32(z2 + 0x200u, t1);
        fr3 = rdf32(z + 0xd4u);
        fr3 = fr3 * fr4;
        wrf32(z2 + 0x204u, fr3);
        a.r[0] = x;
        tc_call(0x8c03a45cu, &a);
    }

    a.r[0] = x;
    a.r[1] = 0x40000005u;
    a.r[2] = y + 0x24u;
    tc_call(0x8c041cfeu, &a);

    wr32(sp - 0x4u, r8);
    wr32(sp - 0x8u, r8);
    wr32(sp - 0xcu, r8);
    a.r[0] = 0x40000001u;
    r0v = tc_call(0x8c040f5au, &a);

    a.r[0] = r0v;
    a.r[1] = 0;
    a.r[2] = y;
    a.r[3] = 0;
    a.s[0] = r8;
    a.s[1] = r8;
    a.s[2] = r8;
    tc_call(0x8c065df6u, &a);
    return 1;
}
