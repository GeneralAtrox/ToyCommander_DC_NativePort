#include "tc_rt.h"

/* fabs for a float: only used to compare, so the sign of zero does not matter here. */
static f32 fabs_f(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* Builds the argument block for a call. base is r15 at the call (the words at base+0..28 are s[0..7]). */
static TcArgs make_args(u32 base, u32 a4, u32 a5, u32 a6, u32 a7, f32 f4, f32 f5)
{
    TcArgs a;
    u32 i;

    a.r[0] = a4;
    a.r[1] = a5;
    a.r[2] = a6;
    a.r[3] = a7;
    a.fr[0] = f4;
    a.fr[1] = f5;
    for (i = 2; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(base + 4u * i);
    }
    for (i = 0; i < 4; i++) {
        a.rlo[i] = 0;
    }
    return a;
}

u32 fn_8c0805a0(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, f32 param_fr4, f32 param_fr5)
{
    u32 sp;
    u32 rv = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 k = 1.0e-3f; /* float literal at 8c08072c (not annotated in asm.txt): candidate value */
    int t = 0;
    TcArgs ta;

    /* r15 after the prologue (entry r15 0x8cffe000, minus 4 for PR, minus 196). */
    sp = 0x8cffdf38u;

    /* 8c0805a2..8c0805cc: store the incoming arguments into the frame. */
    wr32(sp + 0xc0u, param_r4);
    wr32(sp + 0xbcu, param_r5);
    wr32(sp + 0xb8u, param_r6);
    wr32(sp + 0xb4u, param_r7);
    wrf32(sp + 0xb0u, param_fr4);
    wrf32(sp + 0xacu, param_fr5);

    /* 8c0805d0..8c0805da: call 8c07f1fc. */
    fr4 = rdf32(sp + 0xb0u);
    ta = make_args(sp, rd32(sp + 0xc0u), rd32(sp + 0xb8u), rd32(sp + 0xb4u), param_r7, fr4, param_fr5);
    rv = tc_call(0x8c07f1fcu, &ta);
    if (rv != 0u) {
        return 1u;
    }

    /* 8c0805e6..8c080602: call 8c07f1fc again. */
    fr5 = rdf32(sp + 0xacu);
    fr4 = rdf32(sp + 0xb0u);
    ta = make_args(sp, rd32(sp + 0xbcu), rd32(sp + 0xb8u), rd32(sp + 0xb4u), param_r7, fr4, fr5);
    rv = tc_call(0x8c07f1fcu, &ta);
    if (rv != 0u) {
        return 1u;
    }

    /* 8c080606..8c08061a: call 8c07f6c4(sp+0x70, r7, r6) then 8c0612e4(sp+0x70). */
    ta = make_args(sp, sp + 0x70u, rd32(sp + 0xb4u), rd32(sp + 0xb8u), param_r7, 0.0f, 0.0f);
    tc_call(0x8c07f6c4u, &ta);
    ta = make_args(sp, sp + 0x70u, 0u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612e4u, &ta);

    /* 8c08061c..8c080630: store, fsrra, call 8c07f68a. */
    wrf32(sp + 0x30u, fr0);
    fr0 = sh4_fsrra(fr0);
    wrf32(sp + 0x2cu, fr0);
    fr4 = fr0;
    ta = make_args(sp, sp + 0x58u, sp + 0x70u, 0u, param_r7, fr4, param_fr5);
    tc_call(0x8c07f68au, &ta);

    /* 8c080632..8c08064a: [30] = [30] * [2c], call 8c062310(sp+0x88, sp+0x58). */
    fr3 = rdf32(sp + 0x2cu);
    fr2 = rdf32(sp + 0x30u);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x30u, fr2);
    ta = make_args(sp, sp + 0x88u, sp + 0x58u, 0u, param_r7, 0.0f, 0.0f);
    tc_call(0x8c062310u, &ta);

    /* 8c08064c..8c08066e: call 8c07f6c4(sp+0x7c, r4, r6) and 8c07f6c4(sp+0x64, r5, r4). */
    ta = make_args(sp, sp + 0x7cu, rd32(sp + 0xc0u), rd32(sp + 0xb8u), param_r7, 0.0f, 0.0f);
    tc_call(0x8c07f6c4u, &ta);
    ta = make_args(sp, sp + 0x64u, rd32(sp + 0xbcu), rd32(sp + 0xc0u), param_r7, 0.0f, 0.0f);
    tc_call(0x8c07f6c4u, &ta);

    /* 8c080672: r = call 8c0612cc(sp+0x64, sp+0x58). */
    ta = make_args(sp, sp + 0x64u, sp + 0x58u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612ccu, &ta);

    /* 8c080674..8c080680: [28] = r; if |r| <= k goto 8c08076e. */
    wrf32(sp + 0x28u, fr0);
    fr3 = k;
    if (!(fabs_f(fr0) > fr3)) {
        goto L76e;
    }

    /* 8c080682..8c0806a8: inv = 1.0 / r stored at [0c]; ret = call 8c0612cc; A = -(ret * inv) stored at [10]. */
    fr3 = rdf32(sp + 0x28u);
    fr2 = 1.0f;
    fr2 = fr2 / fr3;
    wrf32(sp + 0x0cu, fr2);
    ta = make_args(sp, sp + 0x7cu, sp + 0x58u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612ccu, &ta);

    fr2 = 0.0f;
    fr3 = rdf32(sp + 0x0cu);
    fr0 = fr0 * fr3;
    fr0 = -fr0;
    t = (fr2 > fr0);
    wrf32(sp + 0x10u, fr0);
    if (t) {
        goto L6dc;
    }

    /* 8c0806ac..8c0806b4: if A > 1.0 goto 8c0806dc. */
    fr2 = 1.0f;
    fr1 = rdf32(sp + 0x10u);
    if (fr1 > fr2) {
        goto L6dc;
    }

    /* 8c0806b6..8c0806d8: call 8c07f6e4(A, sp, sp+0x7c, sp+0x64), c = call 8c0612e4(sp); if P4f^2 > c return 1. */
    fr4 = rdf32(sp + 0x10u);
    ta = make_args(sp, sp, sp + 0x7cu, sp + 0x64u, param_r7, fr4, param_fr5);
    tc_call(0x8c07f6e4u, &ta);
    ta = make_args(sp, sp, 0u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612e4u, &ta);
    fr3 = rdf32(sp + 0xb0u);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    t = (fr2 > fr0);
    if (t) {
        return 1u;
    }

L6dc:
    /* 8c0806dc..8c080708: push sp+0x58, call 8c07f6c4(sp+0x4c, [sp+b4], [sp+c0]), pop, call 8c0612cc(ret, sp+0x58). */
    wr32(sp - 4u, sp + 0x58u);
    ta = make_args(sp - 4u, sp + 0x4cu, rd32(sp + 0xb4u), rd32(sp + 0xc0u), param_r7, 0.0f, 0.0f);
    rv = tc_call(0x8c07f6c4u, &ta);
    ta = make_args(sp, rv, rd32(sp - 4u), 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612ccu, &ta);

    /* B = ret * inv stored at [10]; if 0.0 > B goto 8c08076e. */
    fr2 = 0.0f;
    fr3 = rdf32(sp + 0x0cu);
    fr0 = fr0 * fr3;
    t = (fr2 > fr0);
    wrf32(sp + 0x10u, fr0);
    if (t) {
        goto L76e;
    }

    /* 8c080738..8c080740: if B > 1.0 goto 8c08076e. */
    fr2 = 1.0f;
    fr1 = rdf32(sp + 0x10u);
    if (fr1 > fr2) {
        goto L76e;
    }

    /* 8c080742..8c08076a: call 8c07f6e4(B, sp, [c0], sp+0x64), c = call 8c061378(sp, [b4]); if P5f^2 > c return 1. */
    fr4 = rdf32(sp + 0x10u);
    ta = make_args(sp, sp, rd32(sp + 0xc0u), sp + 0x64u, param_r7, fr4, param_fr5);
    tc_call(0x8c07f6e4u, &ta);
    ta = make_args(sp, sp, rd32(sp + 0xb4u), 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c061378u, &ta);
    fr3 = rdf32(sp + 0xacu);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    t = (fr2 > fr0);
    if (t) {
        return 1u;
    }

L76e:
    /* 8c08076e..8c080790: call 8c0613cc(sp+0x88), 8c061bc8(sp+0x40, sp+0x7c), 8c061bc8(sp+0x34, sp+0x64). */
    ta = make_args(sp, sp + 0x88u, 0u, 0u, param_r7, 0.0f, 0.0f);
    tc_call(0x8c0613ccu, &ta);
    ta = make_args(sp, sp + 0x40u, sp + 0x7cu, 0u, param_r7, 0.0f, 0.0f);
    tc_call(0x8c061bc8u, &ta);
    ta = make_args(sp, sp + 0x34u, sp + 0x64u, 0u, param_r7, 0.0f, 0.0f);
    tc_call(0x8c061bc8u, &ta);

    /* 8c08078e..8c0807a4: [24] = (P5f - P4f) * [2c]. */
    fr3 = rdf32(sp + 0xb0u);
    fr2 = rdf32(sp + 0xacu);
    fr1 = rdf32(sp + 0x2cu);
    fr2 = fr2 - fr3;
    fr2 = fr2 * fr1;
    wrf32(sp + 0x24u, fr2);

    /* 8c0807a2..8c0807b2: [48] = C1 * [48] + P4f. */
    fr0 = fr2;
    fr3 = rdf32(sp + 0xb0u);
    fr2 = rdf32(sp + 0x48u);
    fr3 = fr0 * fr2 + fr3;
    wrf32(sp + 0x48u, fr3);

    /* 8c0807b2..8c0807be: [3c] = [3c] * C1. */
    fr3 = rdf32(sp + 0x24u);
    fr2 = rdf32(sp + 0x3cu);
    fr2 = fr2 * fr3;
    wrf32(sp + 0x3cu, fr2);

    /* 8c0807c0..8c0807de: [20] = ([34]*[34] + [38]*[38]) - D1*D1. */
    fr0 = rdf32(sp + 0x38u);
    fr2 = fr0;
    fr2 = fr2 * fr0;
    fr0 = rdf32(sp + 0x34u);
    fr1 = fr0;
    fr2 = fr0 * fr1 + fr2;
    fr3 = rdf32(sp + 0x3cu);
    fr1 = fr2;
    fr2 = fr3;
    fr2 = fr2 * fr3;
    fr1 = fr1 - fr2;
    wrf32(sp + 0x20u, fr1);

    /* 8c0807e0..8c080804: [1c] = ([44]*[38] + [34]*[40]) - [48]*D1. */
    fr0 = rdf32(sp + 0x38u);
    fr3 = rdf32(sp + 0x44u);
    fr3 = fr3 * fr0;
    fr0 = rdf32(sp + 0x34u);
    fr2 = rdf32(sp + 0x40u);
    fr1 = rdf32(sp + 0x3cu);
    fr3 = fr0 * fr2 + fr3;
    fr2 = fr3;
    fr3 = rdf32(sp + 0x48u);
    fr3 = fr3 * fr1;
    fr2 = fr2 - fr3;
    wrf32(sp + 0x1cu, fr2);

    /* 8c080806..8c080824: [18] = ([40]*[40] + [44]*[44]) - [48]*[48]. */
    fr0 = rdf32(sp + 0x44u);
    fr3 = fr0;
    fr3 = fr3 * fr0;
    fr0 = rdf32(sp + 0x40u);
    fr2 = rdf32(sp + 0x48u);
    fr1 = fr0;
    fr3 = fr0 * fr1 + fr3;
    fr1 = fr3;
    fr3 = fr2;
    fr3 = fr3 * fr2;
    fr1 = fr1 - fr3;
    wrf32(sp + 0x18u, fr1);

    /* 8c080826..8c080838: [14] = [1c]*[1c] - [20]*fr1. */
    fr3 = rdf32(sp + 0x1cu);
    fr0 = rdf32(sp + 0x20u);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    fr0 = fr0 * fr1;
    fr2 = fr2 - fr0;
    wrf32(sp + 0x14u, fr2);

    /* 8c08083a..8c080842: if [14] > 0.0 continue, else return 0. */
    fr1 = rdf32(sp + 0x14u);
    fr2 = 0.0f;
    if (!(fr1 > fr2)) {
        return 0u;
    }

    /* 8c080844..8c08086e: [20] = 1.0 / [20]; [14] = sqrt([14]); [10] = ([14] - [1c]) * [20]. */
    fr3 = rdf32(sp + 0x20u);
    fr2 = 1.0f;
    fr2 = fr2 / fr3;
    wrf32(sp + 0x20u, fr2);
    fr3 = rdf32(sp + 0x14u);
    fr3 = sh4_fsqrt_rm(fr3);
    wrf32(sp + 0x14u, fr3);
    fr1 = rdf32(sp + 0x1cu);
    fr3 = fr3 - fr1;
    fr3 = fr3 * fr2;
    wrf32(sp + 0x10u, fr3);
    fr2 = rdf32(sp + 0x10u);
    fr3 = 0.0f;
    t = (fr3 > fr2);
    if (t) {
        goto L8c6;
    }

    /* 8c080870..8c080874: if [10] > 1.0 goto 8c0808c6. */
    fr1 = 1.0f;
    if (fr2 > fr1) {
        goto L8c6;
    }

    /* 8c080876..8c080894: r2 = call 8c0612cc(sp+0x7c, sp+0x58); [10] = [10] * [28] + r2 (stored); if > 0 check. */
    ta = make_args(sp, sp + 0x7cu, sp + 0x58u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612ccu, &ta);
    fr3 = fr0;
    fr0 = rdf32(sp + 0x10u);
    fr2 = rdf32(sp + 0x28u);
    fr3 = fr0 * fr2 + fr3;
    fr2 = 0.0f;
    t = (fr3 > fr2);
    wrf32(sp + 0x10u, fr3);
    if (!t) {
        goto L8c6;
    }

    /* 8c080898..8c0808c4: if [30] > [10] return 1. */
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp + 0x10u);
    if (fr3 > fr2) {
        return 1u;
    }

L8c6:
    /* 8c0808c6..8c0808e0: R1 = (-[1c] - [14]) * [20]; [10] = R1; if 0.0 > R1 return 0. */
    fr3 = rdf32(sp + 0x1cu);
    fr2 = rdf32(sp + 0x14u);
    fr3 = -fr3;
    fr3 = fr3 - fr2;
    fr1 = rdf32(sp + 0x20u);
    fr2 = 0.0f;
    fr3 = fr3 * fr1;
    t = (fr2 > fr3);
    wrf32(sp + 0x10u, fr3);
    if (t) {
        return 0u;
    }

    /* 8c0808e2..8c0808ea: if [10] > 1.0 return 0. */
    fr3 = 1.0f;
    fr2 = rdf32(sp + 0x10u);
    if (fr2 > fr3) {
        return 0u;
    }

    /* 8c0808ec..8c08090a: r3 = call 8c0612cc(sp+0x7c, sp+0x58); [10] = [10]*[28] + r3; if !(> 0) return 0. */
    ta = make_args(sp, sp + 0x7cu, sp + 0x58u, 0u, param_r7, 0.0f, 0.0f);
    fr0 = tc_callf(0x8c0612ccu, &ta);
    fr3 = fr0;
    fr0 = rdf32(sp + 0x10u);
    fr2 = rdf32(sp + 0x28u);
    fr3 = fr0 * fr2 + fr3;
    fr2 = 0.0f;
    t = (fr3 > fr2);
    wrf32(sp + 0x10u, fr3);
    if (!t) {
        return 0u;
    }

    /* 8c08090e..8c080918: return [30] > [10] ? 1 : 0. */
    fr3 = rdf32(sp + 0x30u);
    fr2 = rdf32(sp + 0x10u);
    if (fr3 > fr2) {
        return 1u;
    }
    return 0u;
}
