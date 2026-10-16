#include "tc_rt.h"

u32 fn_8c07f4b8(u32 param_1, f32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    /* r15 after the prologue: entry 0x8cffe000 minus 0x5c bytes of saved registers and locals */
    u32 sp = 0x8cffdfa4u;
    u32 r13 = (u32)param_3;
    u32 r12 = param_1;
    u32 r11 = (u32)param_4 + 12u * (u32)param_5;
    u32 r10 = sp + 0x18u;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 bits;
    u32 table;
    u32 w0;
    u32 w1;
    u32 w2;
    u8 b;
    s32 sb;
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    f32 r1;
    f32 r2;
    f32 ratio;
    f32 absr1;
    f32 p0;
    f32 v0;
    f32 p1v;
    f32 v1;
    f32 p2;
    f32 v2;
    f32 o0;
    f32 o1;
    f32 o2;

    /* mov.l r5,@(0x8,r15); the callee gets r5's bits in r4 */
    wrf32(sp + 8u, param_2);
    bits = rd32(sp + 8u);
    a.r[0] = bits;
    (void)tc_call(0x8c063588u, &a);

    a.r[0] = r12;
    (void)tc_call(0x8c063606u, &a);

    a.r[0] = r11;
    r1 = tc_callf(0x8c061270u, &a);
    wrf32(sp + 4u, r1);

    absr1 = r1;
    if (absr1 < 0.0f) {
        absr1 = -absr1;
    }
    if (0.0001f > absr1) {
        return 0u;
    }

    a.r[0] = sp + 0xcu;
    (void)tc_call(0x8c0635b8u, &a);

    /* table copy: 4 entries of 12 bytes, indexed by bytes from the global at 0x8c0ad6ec + 4*param_5 */
    r5 = r10;
    r7 = r10 + 0x30u;
    r6 = 0x8c0ad6ecu + ((u32)param_5 << 2);
    if (r5 < r7) {
        do {
            b = rd8(r6);
            r6 += 1u;
            sb = (s8)b;
            table = r13 + (u32)sb * 12u;
            w0 = rd32(table);
            w1 = rd32(table + 4u);
            wr32(r5, w0);
            wr32(r5 + 4u, w1);
            w2 = rd32(table + 8u);
            wr32(r5 + 8u, w2);
            r5 += 12u;

            b = rd8(r6);
            r6 += 1u;
            sb = (s8)b;
            table = r13 + (u32)sb * 12u;
            w0 = rd32(table);
            w1 = rd32(table + 4u);
            wr32(r5, w0);
            wr32(r5 + 4u, w1);
            w2 = rd32(table + 8u);
            wr32(r5 + 8u, w2);
            r5 += 12u;
        } while (r5 < r7);
    }

    a.r[0] = r10;
    (void)tc_call(0x8c063588u, &a);

    a.r[0] = r12;
    (void)tc_call(0x8c063606u, &a);

    a.r[0] = r11;
    r2 = tc_callf(0x8c061270u, &a);
    ratio = r2 / r1;
    wrf32(sp, ratio);

    if (0.0f > ratio) {
        return 0u;
    }
    if (ratio > 1.0f) {
        return 0u;
    }

    p0 = rdf32(r12);
    v0 = rdf32(sp + 0xcu);
    p1v = rdf32(r12 + 4u);
    v1 = rdf32(sp + 0x10u);
    p2 = rdf32(r12 + 8u);
    v2 = rdf32(sp + 0x14u);

    o2 = ratio * v2 + p2;
    o1 = ratio * v1 + p1v;
    o0 = ratio * v0 + p0;
    wrf32(sp + 0x14u, o2);
    wrf32(sp + 0x10u, o1);
    wrf32(sp + 0xcu, o0);

    a.r[0] = sp + 0xcu;
    a.r[1] = r10;
    a.r[2] = r11;
    return tc_call(0x8c07f2a8u, &a);
}
