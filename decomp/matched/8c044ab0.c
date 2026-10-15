#include "tc_rt.h"

/* SH-4 fabs: clears the sign bit, so -0.0f becomes +0.0f. */
static f32 sh_fabs(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

void fn_8c044ab0(void)
{
    /* Stack frame at r15: fs[n] is the word at r15 + 4n. The struct pointer P
     * (r15+0) and the G4 pointers (r15+0x40, 0x44, 0x48) are kept as plain
     * values below, since they are never read as floats. */
    f32 fs[40];
    u32 frame;
    u32 gx;
    u32 p;
    u32 g2;
    u32 g3;
    u32 g4;
    s32 i;
    s32 j;
    s32 k;
    f32 f0;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    frame = 0x8cffdf44u;
    g2 = 0x8c0fd58cu;
    g3 = 0x8c0fd62cu;
    g4 = 0x8c0fd65cu;

    /* 8c044ab0..8c044ad8: bump the counter at the struct, then call 8c038c2c. */
    gx = rd32(0x8c0c78a0u);
    p = rd32(gx + 204u);
    wr32(p, rd32(p) + 1u);
    gx = rd32(0x8c0c78a0u);
    p = rd32(gx + 204u);
    (void)tc_call(0x8c038c2cu, &a);

    /* 8c044adc..8c044b04: fs[34..36] = P[0x24..0x2c] * K, then fs[37..39]. */
    f7 = rdf32(0x8c044c74u);
    f5 = rdf32(p + 0x24u);
    f6 = rdf32(p + 0x28u);
    f4 = rdf32(p + 0x2cu);
    f5 = f5 * f7;
    f6 = f6 * f7;
    f4 = f4 * f7;
    fs[34] = f5;
    fs[35] = f6;
    fs[36] = f4;

    f9 = rdf32(p + 0x0cu);
    f7 = fs[34];
    f8 = rdf32(p + 0x10u);
    f6 = fs[35];
    f5 = rdf32(p + 0x14u);
    f4 = fs[36];
    f9 = f9 + f7;
    f5 = f5 + f4;
    f8 = f8 + f6;
    fs[39] = f5;
    fs[38] = f8;
    fs[37] = f9;

    /* Call A: 8c0612cc(frame+0x94, G2+0x18), then fs[15] = fr0 + |...| terms. */
    a.r[0] = frame + 0x94u;
    a.r[1] = g2 + 0x18u;
    f0 = tc_callf(0x8c0612ccu, &a);

    f3 = rdf32(g2 + 0x18u);
    f2 = fs[34];
    f2 = f2 * f3;
    f3 = rdf32(g2 + 0x1cu);
    f2 = sh_fabs(f2);
    f0 = f0 + f2;
    f2 = fs[35];
    f2 = f2 * f3;
    f3 = rdf32(g2 + 0x20u);
    f2 = sh_fabs(f2);
    f0 = f0 + f2;
    f2 = fs[36];
    f2 = f2 * f3;
    f2 = sh_fabs(f2);
    f0 = f0 + f2;
    fs[15] = f0;

    /* Call B: 8c0612cc(frame+0x94, G3), then fs[14]. */
    a.r[0] = frame + 0x94u;
    a.r[1] = g3;
    f0 = tc_callf(0x8c0612ccu, &a);

    f3 = rdf32(g3);
    f2 = fs[34];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 4u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[35];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 8u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[36];
    f2 = f2 * f3;
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    fs[14] = f0;

    /* Call C: 8c0612cc(frame+0x94, G3+0xc), then fs[13]. */
    a.r[0] = frame + 0x94u;
    a.r[1] = g3 + 0xcu;
    f0 = tc_callf(0x8c0612ccu, &a);

    f3 = rdf32(g3 + 0xcu);
    f2 = fs[34];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x10u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[35];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x14u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[36];
    f2 = f2 * f3;
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    fs[13] = f0;

    /* Call D: 8c0612cc(frame+0x94, G3+0x18), then fs[12]. */
    a.r[0] = frame + 0x94u;
    a.r[1] = g3 + 0x18u;
    f0 = tc_callf(0x8c0612ccu, &a);

    f3 = rdf32(g3 + 0x18u);
    f2 = fs[34];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x1cu);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[35];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x20u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[36];
    f2 = f2 * f3;
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    fs[12] = f0;

    /* Call E: 8c0612cc(frame+0x94, G3+0x24), then fs[11]. */
    a.r[0] = frame + 0x94u;
    a.r[1] = g3 + 0x24u;
    f0 = tc_callf(0x8c0612ccu, &a);

    f3 = rdf32(g3 + 0x24u);
    f2 = fs[34];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x28u);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[35];
    f2 = f2 * f3;
    f3 = rdf32(g3 + 0x2cu);
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    f2 = fs[36];
    f2 = f2 * f3;
    f2 = sh_fabs(f2);
    f0 = f0 - f2;
    fs[11] = f0;

    /* 8c044c84..8c044d52: products of the G2/G3 rows with P[0x24], P[0x28], P[0x2c]. */
    fs[22] = rdf32(g3) * rdf32(p + 0x24u);
    fs[23] = rdf32(g3 + 0x4u) * rdf32(p + 0x28u);
    fs[24] = rdf32(g3 + 0x8u) * rdf32(p + 0x2cu);
    fs[25] = rdf32(g3 + 0xcu) * rdf32(p + 0x24u);
    fs[26] = rdf32(g3 + 0x10u) * rdf32(p + 0x28u);
    fs[27] = rdf32(g3 + 0x14u) * rdf32(p + 0x2cu);
    fs[28] = rdf32(g3 + 0x18u) * rdf32(p + 0x24u);
    fs[29] = rdf32(g3 + 0x1cu) * rdf32(p + 0x28u);
    fs[30] = rdf32(g3 + 0x20u) * rdf32(p + 0x2cu);
    fs[31] = rdf32(g3 + 0x24u) * rdf32(p + 0x24u);
    fs[32] = rdf32(g3 + 0x28u) * rdf32(p + 0x28u);
    fs[33] = rdf32(g3 + 0x2cu) * rdf32(p + 0x2cu);
    fs[19] = rdf32(g2 + 0x18u) * rdf32(p + 0x24u);
    fs[20] = rdf32(g2 + 0x1cu) * rdf32(p + 0x28u);
    fs[21] = rdf32(g2 + 0x20u) * rdf32(p + 0x2cu);

    /* 8c044d2a..8c044d52: loop counters start at 0, guard on P[0x44]. */
    k = 0;
    if ((s32)rd32(p + 0x44u) > 0) {
        do {
            /* 8c044d5c..8c044d8e: fs[9..6] = fs[15..11]. */
            fs[9] = fs[15];
            fs[10] = fs[14];
            fs[8] = fs[13];
            fs[7] = fs[12];
            fs[6] = fs[11];
            j = 0;
            if ((s32)rd32(p + 0x40u) > 0) {
                do {
                    /* 8c044d94..8c044dbe: fs[1..5] = fs[9..6]. */
                    fs[1] = fs[9];
                    fs[3] = fs[10];
                    fs[2] = fs[8];
                    fs[4] = fs[7];
                    fs[5] = fs[6];
                    i = 0;
                    if ((s32)rd32(p + 0x3cu) > 0) {
                        do {
                            /* 8c044dc6..8c044e04: all five compares must hold to call. */
                            if (fs[1] > rdf32(g4) && rdf32(g4 + 0x4u) > fs[3] &&
                                rdf32(g4 + 0x8u) > fs[2] && rdf32(g4 + 0xcu) > fs[4] &&
                                rdf32(g4 + 0x10u) > fs[5]) {
                                a.r[0] = (u32)i;
                                a.r[1] = (u32)j;
                                a.r[2] = (u32)k;
                                (void)tc_call(0x8c0449d2u, &a);
                            }
                            /* 8c044e0c..8c044e5c */
                            fs[1] = fs[1] + fs[19];
                            fs[3] = fs[3] + fs[22];
                            fs[2] = fs[2] + fs[25];
                            fs[4] = fs[4] + fs[28];
                            fs[5] = fs[5] + fs[31];
                            i++;
                        } while (i < (s32)rd32(p + 0x3cu));
                    }
                    /* 8c044e5e..8c044eba */
                    fs[9] = fs[9] + fs[20];
                    fs[10] = fs[10] + fs[23];
                    fs[8] = fs[8] + fs[26];
                    fs[7] = fs[7] + fs[29];
                    fs[6] = fs[6] + fs[32];
                    j++;
                } while (j < (s32)rd32(p + 0x40u));
            }
            /* 8c044ebe..8c044f1a */
            fs[15] = fs[15] + fs[21];
            fs[14] = fs[14] + fs[24];
            fs[13] = fs[13] + fs[27];
            fs[12] = fs[12] + fs[30];
            fs[11] = fs[11] + fs[33];
            k++;
        } while (k < (s32)rd32(p + 0x44u));
    }
}
