#include "tc_rt.h"

static f32 u2f(u32 v)
{
    union {
        u32 u;
        f32 f;
    } x;
    x.u = v;
    return x.f;
}

static u32 f2u(f32 v)
{
    union {
        u32 u;
        f32 f;
    } x;
    x.f = v;
    return x.u;
}

/* Zeroes the register and float arguments and loads the stack words at sp. */
static void init_args(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        a->r[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c02cb48(void)
{
    TcArgs a;
    u32 sp;
    u32 i;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 fpul;
    f32 fr[16];

    /* r15 = 0x8cffe000 - 7 saved registers (28) - 140 */
    sp = 0x8cffdf58u;

    /* 8c02cb56..cb78: copy 16 bytes from 0x8c09f9cc to sp+0x7c */
    r3 = 0x8c09f9ccu;
    r2 = sp + 0x7cu;
    r10 = sp;
    r1 = rd32(r3);
    r11 = sp;
    r0 = rd32(r3 + 4);
    r11 = sp + 0x7cu;
    wr32(r2, r1);
    r10 = sp + 0x6cu;
    wr32(r2 + 4, r0);
    r1 = rd32(r3 + 8);
    r0 = rd32(r3 + 12);
    wr32(r2 + 8, r1);
    r1 = sp;
    wr32(r2 + 12, r0);

    /* 8c02cb7a..cb8e: copy 16 bytes from 0x8c09f9dc to sp+0x6c */
    r1 = sp + 0x6cu;
    r2 = 0x8c09f9dcu;
    r0 = rd32(r2);
    r3 = rd32(r2 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r3);
    r0 = rd32(r2 + 8);
    r3 = rd32(r2 + 12);
    wr32(r1 + 8, r0);
    wr32(r1 + 12, r3);

    /* 8c02cb8c..cba4: float constants into frame slots */
    fr[3] = rdf32(0x8c02cc98u);
    wrf32(sp + 0x20u, fr[3]);
    fr[3] = rdf32(0x8c02cc9cu);
    r3 = 0x8c09f9ecu;
    wrf32(sp + 0x1cu, fr[3]);
    fr[3] = rdf32(0x8c02cca0u);
    r1 = sp + 0x64u;
    wrf32(sp + 4u, fr[3]);

    /* 8c02cbac..cbb8: copy 8 bytes from 0x8c09f9ec to sp+0x64 */
    r4 = sp + 0x64u;
    r0 = rd32(r3);
    r2 = rd32(r3 + 4);
    wr32(r1, r0);
    wr32(r1 + 4, r2);

    /* 8c02cbba..cbc8: float args, then call 0x8c0292b0 */
    fr[5] = rdf32(0x8c02ccb4u);
    fr[4] = rdf32(0x8c02ccb8u);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = 0xffb9bcdcu;
    a.r[2] = 0xff1031c9u;
    a.r[3] = 0xff04192eu;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    (void)tc_call(0x8c0292b0u, &a);

    /* 8c02cbca..cbce: call 0x8c028556 */
    r13 = 0xff000000u;
    init_args(&a, sp);
    (void)tc_call(0x8c028556u, &a);

    /* 8c02cbd2..cbe6: call 0x8c0511a2 with r4 = r13, fr4 = 0 */
    fr[8] = rdf32(0x8c02ccc8u);
    fr[7] = rdf32(0x8c02cccc);
    fr[6] = rdf32(0x8c02ccd0u);
    fr[5] = rdf32(0x8c02ccd4u);
    fr[4] = 0.0f;
    init_args(&a, sp);
    a.r[0] = r13;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c0511a2u, &a);

    /* 8c02cbea..cc00: call 0x8c0511a2 with r4 = r13, fr5 = 0 */
    fr[8] = rdf32(0x8c02ccc8u);
    fr[7] = rdf32(0x8c02ccdcu);
    fr[6] = rdf32(0x8c02cce0u);
    fr[5] = 0.0f;
    fr[4] = rdf32(0x8c02cce4u);
    init_args(&a, sp);
    a.r[0] = r13;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c0511a2u, &a);

    /* 8c02cc02..cc10: copy 8 bytes from 0x8c0cabc0 to sp+0x5c */
    r13 = 0x8c0cabc0u;
    r0 = 0x5cu;
    r4 = 0x2aaau;
    r2 = rd32(r13);
    wr32(sp + 0x5cu, r2);
    r3 = rd32(r13 + 4);
    wr32(sp + 0x60u, r3);

    /* 8c02cc12: call 0x8c028e94 */
    init_args(&a, sp);
    a.r[0] = r4;
    (void)tc_call(0x8c028e94u, &a);

    /* 8c02cc18..cc48: loop counter and frame pointers */
    r2 = 0;
    r4 = 0x8c0d35dcu;
    wr32(sp + 0x14u, 0);
    r2 = 0x7acu + r4;
    r1 = 0x660u + r4;
    r3 = 0x6a0u + r4;
    r8 = 0xffffe700u;
    r9 = 0x8c0a6048u;
    wr32(sp + 0x38u, r3);
    r3 = r4;
    wr32(sp + 0x40u, r2);
    wr32(sp + 0x48u, r1);
    r2 = 0x668u + r4;
    r1 = 0x664u;
    wr32(sp + 0x44u, r3);
    r4 = r4 + r1;
    wr32(sp + 0x3cu, r2);
    wr32(sp + 0x34u, r4);

L_8c02cc4a:
    /* 8c02cc4a..cc5c: if (*(0x8c0a72d4) != 0x8c0d5904 + i * 620) skip */
    i = rd32(sp + 0x14u);
    r3 = i * 0x26cu;
    r1 = 0x8c0d5904u;
    r2 = rd32(0x8c0a72d4u);
    r3 = r3 + r1;
    if (r2 != r3) {
        goto L_8c02cd42;
    }

    /* 8c02cc5e..cc66: if ((*(0x8c0a76c4) & 0x200) == 0) skip */
    r1 = 0x8c0a76c4u;
    r3 = 0x200u;
    r2 = rd32(r1);
    if ((r2 & r3) == 0) {
        goto L_8c02cd42;
    }

    /* 8c02cc68..cc78: push 1 and 0xff11429e, then go to the call block */
    r2 = 0xff11429eu;
    r3 = 1;
    sp = sp - 4;
    wr32(sp, r3);
    r6 = r3;
    r5 = 0;
    sp = sp - 4;
    wr32(sp, r2);
    r7 = r8;
    goto L_8c02cd08;

L_8c02cd08:
    /* 8c02cd08..cd3e: fr4 = 0.7, fr5/fr6 from table, call 0x8c02872c */
    r1 = 0x3f7fbe76u;
    r12 = rd32(sp + 0x1cu);
    fpul = r1;
    r12 = r12 << 2;
    fr[7] = u2f(fpul);
    r0 = r12;
    r1 = 0xc1700000u;
    fr[3] = rdf32(r10 + r0);
    fpul = r1;
    r1 = 0x42f00000u;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    fpul = r1;
    r1 = sp + 0x40u;
    fr[2] = rdf32(r11 + r0);
    r4 = rd32(r1);
    fr[1] = u2f(fpul);
    fr[2] = fr[2] + fr[1];
    r1 = 0x3f333333u;
    r4 = rd32(r4);
    fpul = r1;
    fr[5] = fr[2];
    fr[6] = fr[3];
    fr[4] = u2f(fpul);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);
    sp = sp + 8;

L_8c02cd42:
    /* 8c02cd42..cd62: table entry at 40*i + base + 8 selects the case */
    r0 = rd32(sp + 0x14u);
    r2 = 0x8c0a76c4u;
    r3 = r0;
    r0 = r0 << 2;
    r0 = r0 + r3;
    r3 = 0x200u;
    r0 = r0 << 2;
    r0 = r0 << 1;
    wr32(sp + 8u, r0);
    r0 = rd32(sp + 8u);
    r4 = rd32(r2);
    r0 = r0 + r9;
    r12 = rd32(sp + 0x14u);
    r0 = rd32(r0 + 8u);
    r4 = r4 & r3;
    r12 = r12 << 2;
    if (r0 == 0) {
        goto L_8c02cd7e;
    }
    if (r0 == 1) {
        goto L_8c02ce48;
    }
    if (r0 == 2 || r0 == 3) {
        goto L_8c02ceb0;
    }
    goto L_8c02d314;

L_8c02cd7e:
    if (r4 == 0) {
        goto L_8c02d314;
    }
    /* 8c02cd86..cd90: if (*(base_i + 0x18) == 0) use the cdd6 path */
    r1 = rd32(sp + 8u) + r9;
    r2 = rd32(r1 + 0x18u);
    if (r2 == 0) {
        goto L_8c02cdd6;
    }
    r3 = 0x3f7d70a3u;
    r2 = 1;
    r1 = 0xff11429eu;
    r5 = 0;
    fpul = r3;
    r7 = r8;
    sp = sp - 4;
    wr32(sp, r2);
    r6 = r2;
    sp = sp - 4;
    wr32(sp, r1);
    fr[7] = u2f(fpul);
    r0 = r12;
    r3 = 0x42a00000u;
    fr[3] = rdf32(r10 + r0);
    fpul = r3;
    r3 = 0x42f00000u;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    fpul = r3;
    r3 = sp + 0x48u;
    fr[2] = rdf32(r11 + r0);
    r4 = rd32(r3);
    fr[1] = u2f(fpul);
    fr[2] = fr[2] + fr[1];
    r3 = 0x3f266666u;
    r4 = rd32(r4);
    fpul = r3;
    fr[5] = fr[2];
    fr[6] = fr[3];
    fr[4] = u2f(fpul);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);
    goto L_8c02ce18;

L_8c02cdd6:
    /* 8c02cdd6..ce14: same shape as above, with the other stack offset */
    r3 = 0x3f7d70a3u;
    r2 = 1;
    r1 = 0xff11429eu;
    r5 = 0;
    fpul = r3;
    r7 = r8;
    sp = sp - 4;
    wr32(sp, r2);
    r6 = r2;
    sp = sp - 4;
    wr32(sp, r1);
    fr[7] = u2f(fpul);
    r0 = r12;
    r3 = 0x42a00000u;
    fr[3] = rdf32(r10 + r0);
    fpul = r3;
    r3 = 0x42f00000u;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    fpul = r3;
    r3 = sp + 0x50u;
    fr[2] = rdf32(r11 + r0);
    r4 = rd32(r3);
    fr[1] = u2f(fpul);
    fr[2] = fr[2] + fr[1];
    r3 = 0x3f266666u;
    r4 = rd32(r4);
    fpul = r3;
    fr[5] = fr[2];
    fr[6] = fr[3];
    fr[4] = u2f(fpul);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);

L_8c02ce18:
    sp = sp + 8;
    goto L_8c02d314;

L_8c02ce48:
    /* 8c02ce48..ce4e */
    if (r4 != 0) {
        goto L_8c02ce50;
    }
    goto L_8c02d314;

L_8c02ce50:
    /* 8c02ce50..ce92: push 1 and 0xff11429e, call 0x8c02872c, pop 8 */
    r3 = 0x3f7d70a3u;
    r2 = 1;
    r1 = 0xff11429eu;
    r5 = 0;
    fpul = r3;
    r7 = r8;
    sp = sp - 4;
    wr32(sp, r2);
    r6 = r2;
    sp = sp - 4;
    wr32(sp, r1);
    fr[7] = u2f(fpul);
    r0 = r12;
    r3 = 0x42a00000u;
    fr[3] = rdf32(r10 + r0);
    fpul = r3;
    r3 = 0x42f00000u;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    fpul = r3;
    r3 = sp + 0x4cu;
    fr[2] = rdf32(r11 + r0);
    r4 = rd32(r3);
    fr[1] = u2f(fpul);
    fr[2] = fr[2] + fr[1];
    r3 = 0x3f266666u;
    r4 = rd32(r4);
    fpul = r3;
    fr[5] = fr[2];
    fr[6] = fr[3];
    fr[4] = u2f(fpul);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);
    sp = sp + 8;
    goto L_8c02d314;

L_8c02ceb0:
    /* 8c02ceb0..ceea: slot pointer = base + 0x4c * word1 + 0x8c0cd418 */
    r4 = rd32(sp + 8u);
    r2 = 0x4cu;
    r0 = 0x8c0cd418u;
    r4 = r4 + r9;
    r1 = rd32(r4 + 4u);
    r1 = r1 * r2;
    r2 = r1 + r0;
    wr32(sp, r2);
    r0 = r12;
    fr[3] = rdf32(r11 + r0);
    r3 = 0xc1a00000u;
    fpul = r3;
    r3 = sp + 0x10u;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    wrf32(r3, fr[3]);
    r3 = 0x43390000u;
    fr[1] = rdf32(r10 + r0);
    fpul = r3;
    r3 = sp + 0xcu;
    fr[0] = u2f(fpul);
    fr[1] = fr[1] + fr[0];
    wrf32(r3, fr[1]);
    r0 = rd32(r4 + 8u);
    if (r0 != 2) {
        goto L_8c02cf16;
    }

    /* 8c02ceec..cf14: call 0x8c029308 */
    fr[8] = rdf32(0x8c02d028u);
    r4 = 0x8c0cd33cu;
    fr[7] = rdf32(sp + 0xcu);
    fr[3] = rdf32(sp + 0x10u);
    fr[6] = rdf32(sp + 4u);
    fr[2] = rdf32(sp + 4u);
    r6 = 0xffffffffu;
    fr[5] = fr[7];
    fr[6] = fr[6] + fr[3];
    fr[5] = fr[5] - fr[2];
    r3 = 0x8c0cd34cu;
    r7 = 0x3fffu;
    fr[4] = fr[3];
    r5 = rd32(r3);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c029308u, &a);

L_8c02cf16:
    /* 8c02cf16..cf38: sp+0x10 += sp+4, sp+0xc -= 0x8c02d038 */
    r0 = 4u;
    fr[3] = rdf32(sp + 4u);
    r0 = 0x10u;
    fr[2] = rdf32(sp + 0x10u);
    fr[2] = fr[2] + fr[3];
    wrf32(sp + 0x10u, fr[2]);
    fr[1] = rdf32(0x8c02d038u);
    fr[0] = rdf32(sp + 0xcu);
    fr[0] = fr[0] - fr[1];
    wrf32(sp + 0xcu, fr[0]);
    r0 = rd32(sp + 8u) + r9;
    r0 = rd32(r0 + 8u);
    if (r0 != 2) {
        goto L_8c02cf66;
    }

    /* 8c02cf3c..cf64: call 0x8c029308 with r7 = 0xffffc001 */
    fr[8] = rdf32(0x8c02d028u);
    r4 = 0x8c0cd33cu;
    fr[7] = rdf32(sp + 0xcu);
    fr[3] = rdf32(sp + 0x10u);
    fr[6] = rdf32(sp + 4u);
    fr[2] = rdf32(sp + 4u);
    r6 = 0xffffffffu;
    fr[5] = fr[7];
    fr[6] = fr[6] + fr[3];
    fr[5] = fr[5] - fr[2];
    r3 = 0x8c0cd34cu;
    r7 = 0xffffc001u;
    fr[4] = fr[3];
    r5 = rd32(r3);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c029308u, &a);

L_8c02cf66:
    /* 8c02cf66..cf9a: fr[sp+0x10] += 4000.0 ; ftrc into r4/r5, call 0x8c0299a4 */
    fr[3] = rdf32(0x8c02d03cu);
    r3 = 0xfa0u;
    fr[2] = rdf32(sp + 0x10u);
    fr[2] = fr[2] + fr[3];
    wrf32(sp + 0x10u, fr[2]);
    fr[1] = rdf32(0x8c02d040u);
    fr[0] = rdf32(sp + 0xcu);
    fr[0] = fr[0] - fr[1];
    fpul = (u32)sh4_ftrc(fr[0]);
    wrf32(sp + 0xcu, fr[0]);
    sp = sp - 4;
    wr32(sp, r3);
    fr[3] = rdf32(sp + 0x14u);
    r5 = fpul;
    fpul = (u32)sh4_ftrc(fr[3]);
    r4 = fpul;
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0x64u;
    a.r[3] = 0x5au;
    (void)tc_call(0x8c0299a4u, &a);
    sp = sp + 4;

    /* 8c02cfa2..cfda: call 0x8c062ca0, call 0x8c028528, call 0x8c061180, call 0x8c028f6a */
    r1 = 0x8c0a76c4u;
    r2 = rd32(r1);
    r5 = r2 * 0x32u;
    r4 = rd32(sp);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    (void)tc_call(0x8c062ca0u, &a);

    r4 = rd32(sp);
    fr[4] = 0.0f;
    init_args(&a, sp);
    a.r[0] = r4 + 0x24u;
    a.fr[0] = fr[4];
    (void)tc_call(0x8c028528u, &a);

    r5 = 0xfa0u;
    r4 = rd32(sp);
    r7 = 0;
    r6 = r7;
    fr[4] = rdf32(0x8c02d054u);
    init_args(&a, sp);
    a.r[0] = rd32(sp) + 0x24u;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    (void)tc_call(0x8c061180u, &a);

    r5 = 0;
    init_args(&a, sp);
    a.r[0] = rd32(sp);
    a.r[1] = r5;
    (void)tc_call(0x8c028f6au, &a);

    r0 = rd32(sp + 8u) + r9;
    r0 = rd32(r0 + 8u);
    if (r0 != 2) {
        goto L_8c02d232;
    }

    /* 8c02cfde..d00e: slots at r13 from 0x8c0a76c4 path, call 0x8c028e94 */
    fr[3] = rdf32(r11 + r12);
    fpul = (u32)sh4_ftrc(fr[3]);
    r4 = 0x5555u;
    r3 = fpul;
    r3 = r3 + 0x3cu;
    wr32(r13, r3);
    fr[3] = rdf32(r10 + r12);
    fpul = (u32)sh4_ftrc(fr[3]);
    r3 = fpul;
    r3 = r3 + 0x6eu;
    wr32(r13 + 4u, r3);
    init_args(&a, sp);
    a.r[0] = r4;
    (void)tc_call(0x8c028e94u, &a);

    /* 8c02d00c..d00e region: call 0x8c0299a4 with s0 = 5000 */
    r3 = 0x1388u;
    r6 = 0x64u;
    r7 = 0x5au;
    sp = sp - 4;
    wr32(sp, r3);
    r5 = rd32(r13 + 4u);
    r4 = rd32(r13);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    (void)tc_call(0x8c0299a4u, &a);

    /* 8c02d064..d070 */
    sp = sp + 4;
    r3 = rd32(r13 + 0xcu);
    r2 = r3;
    wr32(sp, r3);
    if (r2 != 0) {
        goto L_8c02d074;
    }
    goto L_8c02d330;

L_8c02d074:
    /* 8c02d074..d0ac: call 0x8c028528, store fr3 at ptr+0x24, call 0x8c061180, store, call 0x8c05078c */
    init_args(&a, sp);
    a.r[0] = rd32(sp) + 0x24u;
    a.fr[0] = 0.0f;
    (void)tc_call(0x8c028528u, &a);

    fr[3] = rdf32(0x8c02d1e8u);
    r2 = rd32(sp);
    wrf32(r2 + 0x24u, fr[3]);
    r5 = 0x2710u;
    r7 = 0;
    fr[4] = rdf32(0x8c02d1ecu);
    r6 = 0x7fffu;
    init_args(&a, sp);
    a.r[0] = rd32(sp) + 0x24u;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    (void)tc_call(0x8c061180u, &a);

    fr[3] = rdf32(0x8c02d1f4u);
    r2 = rd32(sp);
    r3 = 0x8c0a76c4u;
    wrf32(r2 + 0x24u, fr[3]);
    r5 = rd32(r3);
    init_args(&a, sp);
    a.r[0] = rd32(sp);
    a.r[1] = r5;
    (void)tc_call(0x8c05078cu, &a);

    /* 8c02d0ae..d0b8: call 0x8c028f6a(ptr, *(r13 + 0x994) + 8) */
    r5 = rd32(r13 + 0x994u) + 8u;
    init_args(&a, sp);
    a.r[0] = rd32(sp);
    a.r[1] = r5;
    (void)tc_call(0x8c028f6au, &a);

    /* 8c02d0ba..d0ea: push 1 and 0xff11429e, call 0x8c02872c */
    r3 = 0xff11429eu;
    r2 = 1;
    sp = sp - 4;
    wr32(sp, r2);
    sp = sp - 4;
    wr32(sp, r3);
    r6 = 0;
    r1 = rd32(r13 + 4u);
    r5 = r6;
    r4 = rd32(sp + 0x44u);
    r7 = r8;
    r1 = r1 + 0x32u;
    fr[7] = rdf32(0x8c02d208u);
    fpul = r1;
    r1 = rd32(r13);
    r4 = rd32(r4);
    fr[3] = (f32)(s32)fpul;
    r1 = r1 + 0x46u;
    fpul = r1;
    fr[2] = (f32)(s32)fpul;
    fr[6] = fr[3];
    fr[5] = fr[2];
    fr[4] = rdf32(0x8c02d20cu);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);

    /* 8c02d0ee..d10c: store two ftrc'd values at r13, call 0x8c0299a4 */
    r0 = r12;
    fr[3] = rdf32(r11 + r0);
    r6 = 0x64u;
    r2 = 0x1388u;
    r7 = 0x5au;
    fpul = (u32)sh4_ftrc(fr[3]);
    r3 = fpul;
    r3 = r3 + 0x64u;
    wr32(r13, r3);
    fr[3] = rdf32(r10 + r0);
    fpul = (u32)sh4_ftrc(fr[3]);
    r3 = fpul;
    r3 = r3 + 0x46u;
    wr32(r13 + 4u, r3);
    sp = sp - 4;
    wr32(sp, r2);
    r5 = rd32(r13 + 4u);
    r4 = rd32(r13);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    (void)tc_call(0x8c0299a4u, &a);
    sp = sp + 12;

    /* 8c02d118..d124 */
    r2 = rd32(r13 + 8u);
    r3 = r2;
    wr32(sp, r2);
    if (r3 != 0) {
        goto L_8c02d126;
    }
    goto L_8c02d330;

L_8c02d126:
    /* 8c02d126..d1da: call 0x8c028528, call 0x8c05078c, call 0x8c028f6a, call 0x8c02872c */
    init_args(&a, sp);
    a.r[0] = rd32(sp) + 0x24u;
    a.fr[0] = 0.0f;
    (void)tc_call(0x8c028528u, &a);

    fr[3] = 1.0f;
    fr[3] = fr[3] + fr[3];
    r2 = rd32(sp);
    r3 = 0x8c0a76c4u;
    wrf32(r2 + 0x24u, fr[3]);
    r5 = rd32(r3);
    init_args(&a, sp);
    a.r[0] = rd32(sp);
    a.r[1] = r5;
    (void)tc_call(0x8c05078cu, &a);

    r5 = rd32(r13 + 0x5cu) + 8u;
    init_args(&a, sp);
    a.r[0] = rd32(sp);
    a.r[1] = r5;
    (void)tc_call(0x8c028f6au, &a);

    r3 = 0xff11429eu;
    r2 = 1;
    sp = sp - 4;
    wr32(sp, r2);
    sp = sp - 4;
    wr32(sp, r3);
    r6 = 0;
    r1 = rd32(r13 + 4u);
    r5 = r6;
    r4 = rd32(sp + 0x3cu);
    r7 = r8;
    r1 = r1 + 0x32u;
    fr[7] = rdf32(0x8c02d208u);
    r4 = rd32(r4);
    fpul = r1;
    r1 = rd32(r13);
    fr[3] = (f32)(s32)fpul;
    r1 = r1 + 0x1eu;
    fpul = r1;
    fr[2] = (f32)(s32)fpul;
    fr[6] = fr[3];
    fr[5] = fr[2];
    fr[4] = rdf32(0x8c02d20cu);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    (void)tc_call(0x8c02872cu, &a);
    sp = sp + 8;
    r0 = rd32(sp + 8u) + r9;
    r0 = rd32(r0 + 8u);
    if (r0 != 2) {
        goto L_8c02d232;
    }

    /* 8c02d18e..d1d8 */
    r3 = 0x3f7d70a3u;
    r6 = 0xffffffffu;
    r7 = 0;
    fpul = r3;
    fr[8] = u2f(fpul);
    r0 = r12;
    r3 = 0x425c0000u;
    fr[3] = rdf32(r10 + r0);
    fpul = r3;
    r3 = sp + 0x4cu;
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    wrf32(r3, fr[3]);
    r3 = sp;
    fr[1] = rdf32(r11 + r0);
    r3 = sp + 0x50u;
    fr[7] = fr[3];
    wrf32(r3, fr[1]);
    r3 = sp + 4u;
    fr[0] = rdf32(r3);
    r3 = 0xc1a00000u;
    fr[1] = fr[1] + fr[0];
    fpul = r3;
    r3 = sp + 4u;
    fr[0] = u2f(fpul);
    fr[1] = fr[1] + fr[0];
    fr[0] = rdf32(r3);
    r3 = 0xc1a00000u;
    fr[3] = fr[3] - fr[0];
    fpul = r3;
    fr[6] = fr[1];
    fr[0] = u2f(fpul);
    fr[5] = fr[3];
    goto L_8c02d220;

L_8c02d220:
    /* 8c02d220..d22e: call 0x8c029308 */
    r3 = sp + 0x50u;
    fr[4] = rdf32(r3);
    r3 = 0x8c0cd34cu;
    r4 = 0x8c0cd33cu;
    r5 = rd32(r3);
    r3 = 0x8c029308u;
    fr[4] = fr[4] + fr[0];
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c029308u, &a);

L_8c02d232:
    /* 8c02d232..d23c: counter = 0, ptr = base + 8, go to loop test */
    wr32(sp, 0);
    r3 = rd32(sp + 8u) + r9;
    wr32(sp + 0x18u, r3);
    goto L_8c02d2c0;

L_8c02d23e:
    /* 8c02d23e..d24a: if (counter == *ptr) use r6 = -1 */
    r1 = rd32(sp + 0x18u);
    r2 = rd32(sp);
    r3 = rd32(r1);
    if (r2 != r3) {
        goto L_8c02d24c;
    }
    r6 = 0xffffffffu;
    goto L_8c02d258;

L_8c02d24c:
    /* 8c02d24c..d256: if (signed *(ptr + 8) > 2) skip; else r6 = 0xff808080 */
    r2 = rd32(sp + 0x18u);
    r3 = 2;
    r1 = rd32(r2 + 8u);
    if ((s32)r1 > (s32)r3) {
        goto L_8c02d2ba;
    }
    r6 = 0xff808080u;

L_8c02d258:
    /* 8c02d258..d2b8: call 0x8c029308 with table entry, then accumulate */
    fpul = 0x3f7d70a3u;
    r7 = 0;
    fr[8] = u2f(fpul);
    r0 = r12;
    r3 = sp + 0x28u;
    fr[3] = rdf32(r10 + r0);
    wrf32(r3, fr[3]);
    r3 = sp + 0x1cu;
    fr[7] = fr[3];
    fr[2] = rdf32(r3);
    r3 = r0 + r11;
    fr[5] = fr[3];
    wr32(sp + 0x30u, r3);
    fr[7] = fr[7] + fr[2];
    fr[1] = rdf32(r3);
    r3 = sp + 0x2cu;
    wrf32(r3, fr[1]);
    r3 = sp + 0x20u;
    r5 = rd32(sp);
    fr[0] = rdf32(r3);
    r3 = sp + 0x2cu;
    fr[4] = rdf32(r3);
    fr[1] = fr[1] + fr[0];
    r3 = r5;
    r5 = r5 << 2;
    r5 = r5 + r3;
    r3 = 0x8c0cd364u;
    r5 = r5 << 2;
    r5 = r5 + r3;
    fr[6] = fr[1];
    r3 = 0x8c029308u;
    wr32(sp + 0x24u, r5);
    r4 = rd32(sp + 0x24u);
    r5 = rd32(r5 + 0x10u);
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c029308u, &a);
    r2 = rd32(sp + 0x30u);
    fr[3] = rdf32(0x8c02d360u);
    fr[2] = rdf32(r2);
    fr[2] = fr[2] + fr[3];
    wrf32(r2, fr[2]);

L_8c02d2ba:
    /* 8c02d2ba..d2be: counter += 1 */
    r3 = rd32(sp) + 1u;
    wr32(sp, r3);

L_8c02d2c0:
    /* 8c02d2c0..d2c6: while (counter < 4) */
    r1 = rd32(sp);
    if ((s32)r1 < 4) {
        goto L_8c02d23e;
    }

    /* 8c02d2c8..d2d0 */
    r0 = rd32(sp + 8u) + r9;
    r0 = rd32(r0 + 8u);
    if (r0 != 2) {
        goto L_8c02d314;
    }

    /* 8c02d2d2..d310: call 0x8c029308 with r6 = -1, r7 = 0 */
    fpul = 0x3f7d70a3u;
    r6 = 0xffffffffu;
    r7 = 0;
    fr[8] = u2f(fpul);
    r0 = r12;
    fpul = 0x425c0000u;
    fr[3] = rdf32(r10 + r0);
    fr[2] = u2f(fpul);
    fr[3] = fr[3] + fr[2];
    wrf32(sp + 0x54u, fr[3]);
    fr[1] = rdf32(r11 + r0);
    fr[7] = fr[3];
    wrf32(sp + 0x58u, fr[1]);
    fr[0] = rdf32(sp + 4u);
    fr[4] = fr[1];
    fr[3] = fr[3] - fr[0];
    fr[6] = fr[1];
    r4 = 0x8c0cd33cu;
    r5 = rd32(0x8c0cd34cu);
    fr[5] = fr[3];
    fr[4] = fr[4] + fr[0];
    init_args(&a, sp);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr[4];
    a.fr[1] = fr[5];
    a.fr[2] = fr[6];
    a.fr[3] = fr[7];
    a.fr[4] = fr[8];
    (void)tc_call(0x8c029308u, &a);

L_8c02d314:
    /* 8c02d314..d322: counter += 1; while (counter < 4) */
    r2 = rd32(sp + 0x14u) + 1u;
    wr32(sp + 0x14u, r2);
    if ((s32)r2 < 4) {
        goto L_8c02cc4a;
    }

    /* 8c02d324..d32e: copy 2 words to r13 */
    r2 = rd32(sp + 0x5cu);
    wr32(r13, r2);
    r3 = rd32(sp + 0x60u);
    wr32(r13 + 4u, r3);

L_8c02d330:
    /* 8c02d330..d342: epilogue, sp += 140 */
    sp = sp + 140u;
}
