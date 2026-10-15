#include "tc_rt.h"

/* Call a callee with integer args r4..r7; float args and stack args are not used by these callees. */
static u32 call_a(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs ta;
    u32 i;
    ta.r[0] = a0;
    ta.r[1] = a1;
    ta.r[2] = a2;
    ta.r[3] = a3;
    for (i = 0; i < 8u; i++) {
        ta.fr[i] = 0.0f;
        ta.s[i] = 0u;
    }
    for (i = 0; i < 4u; i++) {
        ta.rlo[i] = 0u;
    }
    return tc_call(target, &ta);
}

void fn_8c08f6b6(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    const u32 E = 0x8cffe000u;     /* r15 at entry */
    const u32 F = 0x8cffdf30u;     /* r15 after 7 pushes (28 bytes) and the 180-byte frame */
    const u32 CALLEE = 0x8c058360u;
    const u32 E0 = 0xe0000000u;
    const u32 F0 = 0xf0000000u;
    const u32 GLOB = 0x8c0a77a0u;
    const u32 A = param_r4;
    const u32 B = param_r5;
    f32 a4 = param_fr4;
    f32 a5 = param_fr5;
    f32 a6 = param_fr6;
    f32 a7 = param_fr7;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r10b;
    u32 r5b;
    u32 q;
    u32 r9v;
    u32 r10v;
    u32 r9s;
    u32 r10s;
    u32 a1;
    f32 p1;
    f32 p2;
    f32 t5;
    f32 t8;
    f32 k1;
    f32 k2;
    f32 kc;
    f32 g;

    /* prologue: save r13, r12, r11, r10, r9, r8 and PR */
    wr32(E - 4u, sh4_r(13));
    wr32(E - 8u, sh4_r(12));
    wr32(E - 12u, sh4_r(11));
    wr32(E - 16u, sh4_r(10));
    wr32(E - 20u, sh4_r(9));
    wr32(E - 24u, sh4_r(8));
    wr32(E - 28u, 0u);

    wrf32(F + 0x10u, a4);
    wrf32(F + 0x0cu, a5);
    wrf32(F + 0x24u, a6);
    wrf32(F + 0x1cu, a7);
    wr32(F + 0x20u, A);

    r10 = (B >> 16) & 0xffu;
    r11 = (B >> 8) & 0xffu;
    r12 = B & 0xffu;

    /* byte slots 0x94, 0x98, 0xa0: 255 when the component is >= 225, else component + 30 */
    if (r10 >= 225u) {
        wr8(F + 0x94u, (u8)0xffu);
    } else {
        wr8(F + 0x94u, (u8)((B >> 16) + 30u));
    }
    if (r11 >= 225u) {
        wr8(F + 0x98u, (u8)0xffu);
    } else {
        wr8(F + 0x98u, (u8)((B >> 8) + 30u));
    }
    if (r12 >= 225u) {
        wr8(F + 0xa0u, (u8)0xffu);
    } else {
        wr8(F + 0xa0u, (u8)(B + 30u));
    }

    /* r10 = component + 206 when > 50, else 0 */
    if (r10 > 50u) {
        r10b = (B >> 16) + 206u;
    } else {
        r10b = 0u;
    }
    if (r11 > 50u) {
        wr8(F + 0x9cu, (u8)((B >> 8) + 206u));
        r5b = (B >> 8) + 206u;
    } else {
        wr8(F + 0x9cu, (u8)0u);
        r5b = B >> 8;
    }
    if (r12 > 50u) {
        wr8(F + 0x90u, (u8)(B + 206u));
    } else {
        wr8(F + 0x90u, (u8)0u);
    }

    /* lerp 1: C*(a6-a4)+a4 -> F+0 ; lerp 2: C*(a7-a5)+a5 -> F+4 */
    kc = rdf32(0x8c08f7bcu);
    p1 = kc * (a6 - a4) + a4;
    wrf32(F + 0u, p1);
    p2 = kc * (a7 - a5) + a5;
    wrf32(F + 4u, p2);

    /* bit 0x80000 of A selects an extra call */
    if ((A & 0x80000u) == 0u) {
        q = B;
    } else {
        (void)call_a(0x8c0553fcu, 0x8c0fc52cu, r5b, B >> 16, 0u);
        q = 0xff000000u;
    }
    wr32(F + 0x8cu, q);

    /* call 1 */
    g = rdf32(GLOB);
    wrf32(F + 0x88u, g);
    k1 = rdf32(0x8c08f980u);
    wrf32(F + 0x84u, a4 + k1);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, a4 + k1);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, B, E0, 0u);

    /* call 2 */
    g = rdf32(GLOB);
    wrf32(F + 0x80u, g);
    k1 = rdf32(0x8c08f980u);
    wrf32(F + 0x68u, a5 + k1);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a5 + k1);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, B, E0, 0u);

    /* call 3 */
    g = rdf32(GLOB);
    wrf32(F + 0x7cu, g);
    k2 = rdf32(0x8c08f98cu);
    wrf32(F + 0x08u, a7 + k2);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a7 + k2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, q, E0, 0u);

    /* call 4 */
    g = rdf32(GLOB);
    wrf32(F + 0x78u, g);
    k2 = rdf32(0x8c08f98cu);
    wrf32(F + 0x14u, a6 + k2);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, a6 + k2);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, q, F0, 0u);

    /* fold the flag bit and the saved bytes into two words */
    a1 = A & 1u;
    wr32(F + 0x20u, a1);
    r9s = 0xff000000u | ((u32)rd8(F + 0x94u) << 16) | ((u32)rd8(F + 0x98u) << 8) | (u32)rd8(F + 0xa0u);
    r10s = ((r10b & 0xffu) << 16) | ((u32)rd8(F + 0x9cu) << 8) | (u32)rd8(F + 0x90u) | 0xff000000u;
    if (a1 != 0u) {
        r9v = r10s;
        r10v = r9s;
    } else {
        r9v = r9s;
        r10v = r10s;
    }

    /* call 5 */
    wrf32(F + 0x10u, a4 + 1.0f);
    wrf32(F + 0x0cu, a5 + 1.0f);
    g = rdf32(GLOB);
    wrf32(F + 0x54u, g);
    wrf32(F + 0x50u, a5 + 1.0f);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a5 + 1.0f);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, E0, 0u);

    t5 = (a5 + 1.0f) + 2.0f;

    /* call 6 */
    g = rdf32(GLOB);
    wrf32(F + 0x44u, g);
    wrf32(F + 0x18u, t5);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, t5);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, E0, 0u);

    /* call 7 */
    g = rdf32(GLOB);
    wrf32(F + 0x74u, g);
    wrf32(F + 0x70u, a4 + 1.0f);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, a4 + 1.0f);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, E0, 0u);

    /* call 8 */
    g = rdf32(GLOB);
    wrf32(F + 0x6cu, g);
    t8 = (a4 + 1.0f) + 2.0f;
    wrf32(F + 0x34u, t8);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, t8);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, E0, 0u);

    /* call 9 */
    g = rdf32(GLOB);
    wrf32(F + 0x48u, g);
    wrf32(F + 0x4cu, a7);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a7);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, E0, 0u);

    /* call 10 */
    g = rdf32(GLOB);
    wrf32(F + 0x64u, g);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a7 + k2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r9v, F0, 0u);

    /* call 11 */
    g = rdf32(GLOB);
    wrf32(F + 0x5cu, g);
    wrf32(F + 0x58u, a7);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a7);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, E0, 0u);

    /* call 12 */
    g = rdf32(GLOB);
    wrf32(F + 0x38u, g);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a7 + k2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, E0, 0u);

    /* call 13 */
    g = rdf32(GLOB);
    wrf32(F + 0x3cu, g);
    wrf32(F + 0x40u, a6);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, a6);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, E0, 0u);

    /* call 14 */
    g = rdf32(GLOB);
    wrf32(F + 0x2cu, g);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, a6 + k2);
    wrf32(F + 0xacu, p2);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, E0, 0u);

    /* call 15 */
    g = rdf32(GLOB);
    wrf32(F + 0x28u, g);
    wrf32(F + 0x30u, a5 + 1.0f);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, a5 + 1.0f);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, E0, 0u);

    /* call 16 */
    g = rdf32(GLOB);
    wrf32(F + 0x60u, g);
    wrf32(F + 0xa4u, 0.0f);
    wrf32(F + 0xa8u, p1);
    wrf32(F + 0xacu, t5);
    wrf32(F + 0xb0u, g);
    (void)call_a(CALLEE, F + 0xa4u, r10v, F0, 0u);
}
