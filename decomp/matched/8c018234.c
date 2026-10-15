#include "tc_rt.h"

/* r[0..3] = r4..r7; s[i] = the word at @(4i,r15) at the call, with r15 = sp. */
static void set_args(TcArgs *a, u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

/* 8c018504..8c018528 and 8c018664..8c018688: the 8c040f5a / 8c065df6 pair. */
static void call_040f5a_065df6(u32 r4, u32 frame)
{
    TcArgs args = {{0}, {0}, {0}};
    u32 ret;

    wr32(frame - 4u, 0u);
    wr32(frame - 8u, 0u);
    wr32(frame - 12u, 0u);
    wr32(frame - 16u, 0u);
    wr32(frame - 20u, frame + 0x24u);
    wr32(frame - 24u, 0u);
    set_args(&args, r4, 0u, 0u, 0u, frame - 24u);
    ret = tc_call(0x8c040f5au, &args);
    set_args(&args, ret, rd32(frame - 24u), rd32(frame - 20u), rd32(frame - 16u), frame - 12u);
    tc_call(0x8c065df6u, &args);
}

void fn_8c018234(s32 param_3)
{
    TcArgs args = {{0}, {0}, {0}};
    /* r15 after the prologue: entry 0x8cffe000, minus 7 saved registers (28) and add #-140 */
    u32 frame = 0x8cffdf58u;
    u32 r8 = 1u;
    u32 r9 = (u32)param_3;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 x = 0u;
    u32 t = 0u;
    f32 fr0 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;

    /* 8c01824e..8c01825a: bump the counter at [[0x8c0c78a0] + 0xcc] */
    x = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(x, rd32(x) + 1u);

    wr32(frame + 0x54u, r9);
    wr32(frame + 0x58u, rd32(r9 + 0x38u));
    wr32(frame + 0x5cu, rd32(r9 + 0x3cu));
    wr32(frame + 0x60u, rd32(r9 + 0x40u));

    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    fr0 = tc_callf(0x8c039698u, &args);
    wrf32(frame + 0x70u, fr0);
    wrf32(frame + 0x74u, fr0);

    wr32(frame + 0x84u, 0u);
    wr32(frame + 0x88u, 0u);

    fr5 = rdf32(r9 + 0x34u);
    fr6 = rdf32(r9 + 0x28u);
    fr4 = rdf32(r9 + 0x1cu);
    wrf32(frame + 0x6cu, fr5);
    wrf32(frame + 0x68u, fr6);
    wrf32(frame + 0x64u, fr4);

    /* 8c0182ac..8c0182b8: second bump of the same counter, then r12 = its struct pointer */
    x = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(x, rd32(x) + 1u);
    r12 = rd32(rd32(0x8c0c78a0u) + 0xccu);

    /* 8c0182be..8c0182fa: push r13, r5, r3 and copy the argument block to the stack */
    r13 = frame + 0x54u;
    wr32(frame - 4u, r13);
    wr32(frame - 8u, 0x8c017f18u);
    wr32(frame - 12u, rd32(r12 + 0x44u));
    wr32(frame - 24u, rd32(r13 + 0x10u));
    wr32(frame - 20u, rd32(r13 + 0x14u));
    wr32(frame - 16u, rd32(r13 + 0x18u));
    wr32(frame - 36u, rd32(r13 + 0x4u));
    wr32(frame - 32u, rd32(r13 + 0x8u));
    wr32(frame - 28u, rd32(r13 + 0xcu));
    fr4 = rdf32(r13 + 0x1cu);
    set_args(&args, r12 + 0xcu, r12 + 0x30u, rd32(r12 + 0x3cu), rd32(r12 + 0x40u), frame - 36u);
    args.fr[0] = fr4;
    tc_call(0x8c060808u, &args);

    /* 8c018300..8c018308: tst r2,r2 / bf/s on [frame+0x84] */
    if (rd32(frame + 0x84u) == 0u) {
        goto L_85d0;
    }

    /* 8c01830c..8c018566: the [frame+0x84] != 0 branch */
    r10 = rd32(frame + 0x84u);
    wr32(rd32(r10 + 0x10cu) + 0xbcu, rd32(r9 + 0x4u));
    if ((rd32(r10 + 0x64u) & 0x20u) == 0u) {
        goto L_846a;
    }
    r11 = rd32(r10 + 0x108u);
    r12 = rd32(r10 + 0x10cu);
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    r13 = tc_call(0x8c0394fcu, &args);
    if (r13 == 0u) {
        goto L_83b6;
    }
    if ((rd32(r10 + 0x64u) & 0x200u) != 0u) {
        goto L_83b6;
    }
    set_args(&args, r10, rd32(r9 + 0x4u), 0u, 0u, frame);
    tc_call(0x8c040482u, &args);
    if (rd32(0x8c0a5ac4u) == 0u) {
        t = rd32(r12 + 0x100u) - rd32(r13);
    } else {
        t = rd32(r12 + 0x100u) - 3u * rd32(r13);
    }
    wr32(r12 + 0x100u, t);
    set_args(&args, r10, rd32(r13), 0u, 0u, frame);
    tc_call(0x8c049704u, &args);
    wr32(r10 + 0x64u, rd32(r10 + 0x64u) | 0x4000u);
    wr32(r10, rd32(0x8c0a76c4u));

L_83b6:
    if ((rd32(r11 + 0x114u) & 6u) != 0u) {
        goto L_846a;
    }
    if ((rd32(r11 + 0x114u) & r8) != 0u) {
        wr32(r10 + 0x68u, rd32(r10 + 0x68u) | r8);
    }
    wr32(r11 + 0x114u, rd32(r11 + 0x114u) & 0xfffffffeu);

    /* 8c0183d8: mova + fmov.s. The literal at 0x8c018434 is not annotated in asm.txt. */
    fr4 = rdf32(0x8c018434u);
    if ((rd32(r10 + 0x64u) & 0x80u) == 0u) {
        goto L_843c;
    }
    x = rd32(r10 + 0x10cu);
    if (rd32(x + 0x144u) != 0u) {
        goto L_846a;
    }

    /* 8c0183f0..8c01841e */
    fr6 = rdf32(frame + 0x64u);
    fr7 = fr4;
    fr5 = rdf32(frame + 0x68u);
    fr6 = fr6 * fr7;
    fr4 = rdf32(frame + 0x6cu);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(frame + 0x20u, fr4);
    wrf32(frame + 0x1cu, fr5);
    wrf32(frame + 0x18u, fr6);
    set_args(&args, r11, frame + 0x78u, frame + 0x18u, 0u, frame);
    tc_call(0x8c05a90au, &args);
    goto L_846a;

    /* 8c01843c..8c018468 */
L_843c:
    fr5 = rdf32(frame + 0x64u);
    fr7 = fr4;
    fr6 = rdf32(frame + 0x68u);
    fr5 = fr5 * fr7;
    fr4 = rdf32(frame + 0x6cu);
    fr6 = fr6 * fr7;
    fr4 = fr4 * fr7;
    wrf32(frame + 0x20u, fr4);
    wrf32(frame + 0x1cu, fr6);
    wrf32(frame + 0x18u, fr5);
    set_args(&args, r11, frame + 0x78u, frame + 0x18u, 0u, frame);
    tc_call(0x8c05a90au, &args);

    /* 8c01846a..8c0184d2 */
L_846a:
    wr32(r9 + 0x44u, rd32(r9 + 0x38u));
    wr32(r9 + 0x48u, rd32(r9 + 0x3cu));
    wr32(r9 + 0x4cu, rd32(r9 + 0x40u));
    wr32(r9 + 0x50u, rd32(frame + 0x78u));
    wr32(r9 + 0x54u, rd32(frame + 0x7cu));
    wr32(r9 + 0x58u, rd32(frame + 0x80u));
    fr7 = rdf32(frame + 0x64u);
    fr5 = rdf32(frame + 0x68u);
    fr6 = rdf32(frame + 0x6cu);
    fr7 = -fr7;
    fr5 = -fr5;
    fr4 = fr6;
    fr4 = -fr4;
    wrf32(frame + 0x20u, fr4);
    wrf32(frame + 0x1cu, fr5);
    wrf32(frame + 0x18u, fr7);
    wrf32(frame + 0x14u, 0.0f);
    wrf32(frame + 0x10u, 1.0f);
    wrf32(frame + 0xcu, 0.0f);
    set_args(&args, frame + 0x24u, frame + 0x18u, frame + 0xcu, 0u, frame);
    tc_call(0x8c0623bcu, &args);
    set_args(&args, frame + 0x24u, frame + 0x24u, 0u, 0u, frame);
    tc_call(0x8c062e1eu, &args);
    wr32(frame + 0x48u, rd32(frame + 0x78u));
    wr32(frame + 0x4cu, rd32(frame + 0x7cu));
    wr32(frame + 0x50u, rd32(frame + 0x80u));
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    r13 = tc_call(0x8c0394a6u, &args);
    if (r13 == 0u) {
        goto L_852a;
    }
    call_040f5a_065df6(r13, frame);

L_852a:
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    r13 = tc_call(0x8c0395b0u, &args);
    if (r13 == 0u) {
        goto L_8566;
    }
    wr32(frame, r9 + 0x50u);
    if (rd32(0x8c0a7304u) != 0u) {
        goto L_8566;
    }
    wrf32(frame + 0x4u, 0.0f);
    set_args(&args, r13, 0u, 0u, 0u, frame);
    x = tc_call(0x8c040ff2u, &args);
    wr32(frame - 4u, r8);
    fr4 = rdf32(frame + 0x4u);
    set_args(&args, x, rd32(frame), 0u, 0u, frame - 4u);
    args.fr[0] = fr4;
    tc_call(0x8c04ba3au, &args);

L_8566:
    if ((rd32(r10 + 0x64u) & 0x80u) == 0u) {
        return;
    }
    if ((rd32(r10 + 0x64u) & r8) == 0u) {
        return;
    }
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    x = tc_call(0x8c039608u, &args);
    if (x == 0u) {
        return;
    }
    set_args(&args, r10, x, r9 + 0x50u, 0u, frame);
    tc_call(0x8c041d58u, &args);
    return;

    /* 8c0185d0: the [frame+0x84] == 0 branch */
L_85d0:
    r13 = rd32(frame + 0x88u);
    if (r13 == 0u) {
        goto L_85ee;
    }
    set_args(&args, r13, 0u, frame + 0x78u, 0u, frame);
    tc_call(0x8c016e8eu, &args);
    set_args(&args, r13, 0u, 0u, 0u, frame);
    tc_call(0x8c016dc0u, &args);
    return;

    /* 8c0185ee..8c0186c4 */
L_85ee:
    wr32(r9 + 0x44u, rd32(r9 + 0x38u));
    wr32(r9 + 0x48u, rd32(r9 + 0x3cu));
    wr32(r9 + 0x4cu, rd32(r9 + 0x40u));
    fr4 = 1.0f;
    set_args(&args, frame + 0x24u, 0u, 0u, 0u, frame);
    args.fr[0] = fr4;
    tc_call(0x8c0622f6u, &args);
    fr6 = rdf32(frame + 0x64u);
    fr7 = rdf32(frame + 0x70u);
    fr5 = rdf32(frame + 0x68u);
    fr6 = fr6 * fr7;
    fr4 = rdf32(frame + 0x6cu);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(frame + 0x50u, fr4);
    wrf32(frame + 0x4cu, fr5);
    wrf32(frame + 0x48u, fr6);
    fr9 = rdf32(r9 + 0x44u);
    fr7 = rdf32(frame + 0x48u);
    fr8 = rdf32(r9 + 0x48u);
    fr6 = rdf32(frame + 0x4cu);
    fr5 = rdf32(r9 + 0x4cu);
    fr4 = rdf32(frame + 0x50u);
    fr9 = fr9 + fr7;
    fr5 = fr5 + fr4;
    fr8 = fr8 + fr6;
    wrf32(r9 + 0x58u, fr5);
    wrf32(r9 + 0x54u, fr8);
    wrf32(r9 + 0x50u, fr9);
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    r13 = tc_call(0x8c0394d0u, &args);
    if (r13 == 0u) {
        goto L_868a;
    }
    call_040f5a_065df6(r13, frame);

L_868a:
    set_args(&args, rd32(r9 + 0xcu), rd32(r9 + 0x10u), 0u, 0u, frame);
    r13 = tc_call(0x8c0395dcu, &args);
    if (r13 == 0u) {
        return;
    }
    wr32(frame, frame + 0x48u);
    if (rd32(0x8c0a7304u) != 0u) {
        return;
    }
    wrf32(frame + 0x8u, 0.0f);
    set_args(&args, r13, 0u, 0u, 0u, frame);
    x = tc_call(0x8c040ff2u, &args);
    wr32(frame - 4u, r8);
    fr4 = rdf32(frame + 0x8u);
    set_args(&args, x, rd32(frame), 0u, 0u, frame - 4u);
    args.fr[0] = fr4;
    tc_call(0x8c04ba3au, &args);
}
