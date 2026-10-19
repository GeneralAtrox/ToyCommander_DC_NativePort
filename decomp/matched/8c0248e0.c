#include "tc_rt.h"

/* SH-4 "mov.l Rn,@-r15": pre-decrement the guest stack pointer and store. */
static void push32(u32 *sp, u32 value)
{
    *sp = *sp - 4u;
    wr32(*sp, value);
}

/* Callee stack words: s[N] = the word at @(4N,r15) at the call. */
static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

/* jsr/bsr to an integer-argument callee; only r4..r7 are passed. */
static u32 call_plain(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    load_stack_args(&args, sp);
    return tc_call(target, &args);
}

/* jsr to an SHC runtime helper that takes its inputs in r0 and r1 (plus r4..r7 as the original has them). */
static u32 call_rlo01(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, u32 r0v, u32 r1v)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.rlo[0] = r0v;
    args.rlo[1] = r1v;
    load_stack_args(&args, sp);
    return tc_call(target, &args);
}

u32 fn_8c0248e0(s32 param_2)
{
    u32 sp = 0x8cffe000u;
    u32 r0 = 0u, r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 fpul = 0u;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs args = {0};

    /* 8c0248e0..8c0248ee: save r13..r8 and PR, then reserve 12 bytes. */
    push32(&sp, r13);
    push32(&sp, r12);
    push32(&sp, r11);
    push32(&sp, r10);
    push32(&sp, r9);
    push32(&sp, r8);
    push32(&sp, 0u);
    sp = sp - 12u;

    /* 8c0248f0..8c02491e: load globals and set up the frame locals. */
    r4 = (u32)param_2;
    r2 = 0x8c0a6008u;
    r10 = r4;
    r3 = 0x8c0a72d4u;
    r13 = 0u;
    r0 = rd32(r2);
    r12 = 1u;
    r1 = 0x8c0a7790u;
    r11 = 2u;
    r7 = rd32(r3);
    wr32(sp, r0);
    r0 = rd32(r1);
    wr32(sp + 4u, r0);
    r3 = 0x8c0a7788u;
    r0 = rd32(r3);
    r2 = 0x8c0a76c4u;
    r3 = 0x8c0a601cu;
    r5 = 0x8c0a6048u;
    r6 = 0x8c0a5b38u;
    r9 = 0x8c0d35dcu;
    fr4 = 0.0f;
    wr32(sp + 8u, r0);
    r4 = rd32(r3);
    r8 = rd32(r2);

    /* 8c024922..8c024928: r10 - 0x3b >= 0x68 (unsigned) returns 0; otherwise the jump table. */
    switch ((s32)r10) {
    case 0x3b: case 0x3c: case 0x3d: case 0x3e:
        goto L_3b;
    case 0x3f: case 0x40: case 0x41:
        goto L_ret0;
    case 0x42:
        goto L_8c024a86;
    case 0x43: case 0x44: case 0x45: case 0x46:
        goto L_8c024b12;
    case 0x47: case 0x48: case 0x49: case 0x4a:
        goto L_8c024b24;
    case 0x4b:
        goto L_8c024b84;
    case 0x4c:
        goto L_8c024bfc;
    case 0x4d:
        goto L_8c024c88;
    case 0x4e:
        goto L_8c024cc2;
    case 0x4f:
        goto L_8c024d0c;
    case 0x50:
        goto L_8c024d8e;
    case 0x51:
        goto L_8c024d96;
    case 0x52:
        goto L_8c024e28;
    case 0x53:
        goto L_8c024e46;
    case 0x54:
        goto L_8c024e64;
    case 0x55:
        goto L_8c024e7e;
    case 0x56:
        goto L_8c024e98;
    case 0x57:
        goto L_8c024eee;
    case 0x58:
        goto L_8c024ef4;
    case 0x59:
        goto L_8c024f04;
    case 0x5a:
        goto L_8c025000;
    case 0x5b:
        goto L_8c02500a;
    case 0x5c:
        goto L_8c025012;
    case 0x5d:
        goto L_8c02504c;
    case 0x5e:
        goto L_8c025062;
    case 0x5f:
        goto L_8c025068;
    case 0x61: case 0x62: case 0x63: case 0x64:
        goto L_8c025070;
    case 0x65:
        goto L_8c025082;
    case 0x66:
        goto L_8c025086;
    case 0x67:
        goto L_8c0250fc;
    case 0x68:
        goto L_8c02510a;
    case 0x69:
        goto L_8c02511a;
    case 0x6a:
        goto L_8c025144;
    case 0x6b:
        goto L_8c025160;
    case 0x6c:
        goto L_8c025166;
    case 0x6d:
        goto L_8c02516c;
    case 0x6e:
        goto L_8c025172;
    case 0x6f:
        goto L_8c025178;
    case 0x70:
        goto L_8c025188;
    case 0x71:
        goto L_8c025198;
    case 0x72:
        goto L_8c0251aa;
    case 0x73:
        goto L_8c0251b0;
    case 0x74:
        goto L_8c0251b6;
    case 0x75:
        goto L_8c0251ba;
    case 0x76:
        goto L_8c0251cc;
    case 0x77:
        goto L_8c0251d2;
    case 0x78:
        goto L_8c02522c;
    case 0x79:
        goto L_8c025232;
    case 0x7a:
        goto L_8c02523a;
    case 0x7b: case 0x7c: case 0x7d: case 0x7e:
        goto L_8c025242;
    case 0x7f: case 0x80: case 0x81: case 0x82:
        goto L_8c025254;
    case 0x83: case 0x84: case 0x85: case 0x86:
        goto L_8c02526a;
    case 0x87: case 0x88: case 0x89: case 0x8a:
        goto L_8c02527e;
    case 0x8b: case 0x8c: case 0x8d: case 0x8e:
        goto L_8c025294;
    case 0x8f: case 0x90: case 0x91: case 0x92:
        goto L_8c0252a8;
    case 0x93:
        goto L_8c0252bc;
    case 0x94:
        goto L_8c0252c4;
    case 0x95:
        goto L_8c0252e4;
    case 0x96:
        goto L_8c0252ea;
    case 0x97:
        goto L_8c0252fa;
    case 0x98:
        goto L_8c025300;
    case 0x99:
        goto L_8c025306;
    case 0x9a:
        goto L_8c02530c;
    case 0x9b:
        goto L_8c025312;
    case 0x9c:
        goto L_8c025360;
    case 0x9d:
        goto L_8c0253a8;
    case 0x9e: case 0x9f: case 0xa0: case 0xa1:
        goto L_8c0253ae;
    case 0xa2:
        goto L_8c0253c2;
    default:
        goto L_ret0;
    }

/* 8c024a30..8c024a7a: call 8c06829c, then call 8c047f20, then return 0. */
L_3b:
    r0 = 0x760u;
    r10 = (u32)(s32)(s8)(u8)(r10 - 0x3bu) + 0x41u;
    r4 = 0x8c0cd23cu;
    r2 = rd32(r9 + r0);
    r0 = r0 - 4u;
    push32(&sp, r2);
    r1 = rd32(r9 + r0);
    r0 = r0 - 4u;
    push32(&sp, r1);
    r2 = rd32(r9 + r0);
    r0 = r0 - 4u;
    push32(&sp, r2);
    r1 = rd32(r9 + r0);
    r0 = r0 - 4u;
    push32(&sp, r1);
    r1 = 0x8c09f740u;
    push32(&sp, r10);
    r2 = rd32(r9 + r0);
    push32(&sp, r2);
    push32(&sp, r1);
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    load_stack_args(&args, sp);
    (void)tc_call(0x8c06829cu, &args);
    sp = sp + 0x1cu;

    r0 = 0x8c024b54u;
    fr7 = rdf32(r0);
    r0 = 0x8c024b58u;
    fr6 = rdf32(r0);
    r0 = 0x8c024b5cu;
    fr5 = rdf32(r0);
    r0 = 0x8c024b60u;
    r4 = 0x8c0cd23cu;
    fr8 = 1.0f;
    fr4 = rdf32(r0);
    args.r[0] = r4;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    load_stack_args(&args, sp);
    (void)tc_callf(0x8c047f20u, &args);
    goto L_ret0;

/* 8c024a86: table loop over the 0xa0-byte records, four calls per pass. */
L_8c024a86:
    r4 = 0x8c0a6048u;
    r3 = 0x8c0a60e8u;
    r2 = 0x8c0a5ac4u;
    r10 = r4;
    r1 = r3;
    wr32(r2, r13);
    r9 = r4;
    wr32(sp, r3);
    r8 = r4;
    if (r10 >= r1) {
        goto L_ret0;
    }
L_8c024aa0:
    wr32(r10 + 0x14u, r12);
    r2 = rd32(r10 + 0x8u);
    if ((s32)r2 <= (s32)r11) {
        goto L_8c024aaa;
    }
    wr32(r8 + 0x8u, r11);
L_8c024aaa:
    r4 = 0x8c0cdc68u;
    wr32(r9 + 0x24u, r13);
    r5 = 0x50u;
    (void)call_plain(0x8c04eed8u, sp, r4, r5, r6, r7);
    r10 = r10 + 0x28u;
    r9 = r9 + 0x28u;
    wr32(r10 + 0x14u, r12);
    r3 = rd32(r10 + 0x8u);
    r8 = r8 + 0x28u;
    if ((s32)r3 <= (s32)r11) {
        goto L_8c024ac4;
    }
    wr32(r8 + 0x8u, r11);
L_8c024ac4:
    r4 = 0x8c0cdc68u;
    wr32(r9 + 0x24u, r13);
    r5 = 0x50u;
    (void)call_plain(0x8c04eed8u, sp, r4, r5, r6, r7);
    r10 = r10 + 0x28u;
    r9 = r9 + 0x28u;
    wr32(r10 + 0x14u, r12);
    r2 = rd32(r10 + 0x8u);
    r8 = r8 + 0x28u;
    if ((s32)r2 <= (s32)r11) {
        goto L_8c024ade;
    }
    wr32(r8 + 0x8u, r11);
L_8c024ade:
    r4 = 0x8c0cdc68u;
    wr32(r9 + 0x24u, r13);
    r5 = 0x50u;
    (void)call_plain(0x8c04eed8u, sp, r4, r5, r6, r7);
    r10 = r10 + 0x28u;
    r9 = r9 + 0x28u;
    wr32(r10 + 0x14u, r12);
    r3 = rd32(r10 + 0x8u);
    r8 = r8 + 0x28u;
    if ((s32)r3 <= (s32)r11) {
        goto L_8c024af8;
    }
    wr32(r8 + 0x8u, r11);
L_8c024af8:
    r4 = 0x8c0cdc68u;
    wr32(r9 + 0x24u, r13);
    r5 = 0x50u;
    (void)call_plain(0x8c04eed8u, sp, r4, r5, r6, r7);
    r2 = rd32(sp);
    r10 = r10 + 0x28u;
    r9 = r9 + 0x28u;
    r8 = r8 + 0x28u;
    if (r10 < r2) {
        goto L_8c024aa0;
    }
    goto L_ret0;

/* 8c024b12: clear the record's 0x14 word. */
L_8c024b12:
    r10 = r10 - 0x43u;
    r2 = r10;
    r10 = r10 << 2;
    r10 = r10 + r2;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x14u, r13);
    goto L_ret0;

/* 8c024b24: flag test against the global at 8c0a60ec. */
L_8c024b24:
    r2 = 0x8c0a60ecu;
    r4 = rd32(r2);
    if (r4 != 0u) {
        goto L_8c024b30;
    }
    goto L_ret0;
L_8c024b30:
    r0 = 0x8c0c7dd4u;
    r10 = r10 - 0x47u;
    r10 = r10 << 2;
    r3 = rd32(r0 + r10);
    if ((s32)r3 >= (s32)r4) {
        goto L_ret1;
    }
    goto L_ret0;

/* 8c024b84: latch the masked state word and derive the status. */
L_8c024b84:
    r0 = 0x8c0e0078u;
    r2 = 0x3f0u;
    r1 = rd32(r0);
    r10 = 0x8c0a5b10u;
    r1 = r1 & r2;
    r6 = 0x80u;
    r4 = r1;
    wr32(r10, r1);
    r1 = 0x8c0df500u;
    r3 = rd32(r1);
    r5 = 0xffffffffu;
    if (r3 != 0u) {
        goto L_8c024bca;
    }
    if (r4 != 0x20u) {
        goto L_8c024baa;
    }
    wr32(r10, r13);
    goto L_8c024bd4;
L_8c024baa:
    if (r4 == r6) {
        goto L_8c024bce;
    }
    if (r4 != 0x40u) {
        goto L_8c024bba;
    }
    wr32(r10, r11);
    goto L_8c024bd4;
L_8c024bba:
    if (r4 != 0x100u) {
        goto L_8c024bc6;
    }
    wr32(r10, 3u);
    goto L_8c024bd4;
L_8c024bc6:
    wr32(r10, r5);
    goto L_8c024bd4;
L_8c024bca:
    if (r4 != r6) {
        goto L_8c024bd2;
    }
L_8c024bce:
    wr32(r10, r12);
    goto L_8c024bd4;
L_8c024bd2:
    wr32(r10, r13);
L_8c024bd4:
    r2 = rd32(r10);
    r4 = 0x8c0a5b0cu;
    r3 = 0x8c0a5b14u;
    wr32(r4, r2);
    wr32(r3, r5);
    r2 = rd32(r10);
    if ((s32)r2 >= 0) {
        goto L_8c024bf2;
    }
    wr32(r10, r13);
    wr32(r4, r13);
    r4 = 0u;
    (void)call_plain(0x8c022568u, sp, r4, r5, r6, r7);
    goto L_ret1;
L_8c024bf2:
    r4 = rd32(r10);
    (void)call_plain(0x8c022568u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c024bfc: count the records with state 3 whose field 0 matches each of four indices. */
L_8c024bfc:
    r7 = 0xa0u;
    r10 = r5;
    r6 = 0u;
    r12 = 0u;
    r7 = r7 + r5;
    r11 = 4u;
    goto L_8c024c80;
L_8c024c2c:
    r4 = r10;
    r5 = 0u;
    if (r4 >= r7) {
        goto L_8c024c78;
    }
L_8c024c34:
    r0 = rd32(r4 + 0x8u);
    if (r0 != 3u) {
        goto L_8c024c42;
    }
    r3 = rd32(r4);
    if (r3 != r6) {
        goto L_8c024c42;
    }
    r5 = r5 + 1u;
L_8c024c42:
    r4 = r4 + 0x28u;
    r0 = rd32(r4 + 0x8u);
    if (r0 != 3u) {
        goto L_8c024c52;
    }
    r2 = rd32(r4);
    if (r2 != r6) {
        goto L_8c024c52;
    }
    r5 = r5 + 1u;
L_8c024c52:
    r4 = r4 + 0x28u;
    r0 = rd32(r4 + 0x8u);
    if (r0 != 3u) {
        goto L_8c024c62;
    }
    r3 = rd32(r4);
    if (r3 != r6) {
        goto L_8c024c62;
    }
    r5 = r5 + 1u;
L_8c024c62:
    r4 = r4 + 0x28u;
    r0 = rd32(r4 + 0x8u);
    if (r0 != 3u) {
        goto L_8c024c72;
    }
    r2 = rd32(r4);
    if (r2 != r6) {
        goto L_8c024c72;
    }
    r5 = r5 + 1u;
L_8c024c72:
    r4 = r4 + 0x28u;
    if (r4 < r7) {
        goto L_8c024c34;
    }
L_8c024c78:
    r6 = r6 + 1u;
    if (r5 == 0u) {
        goto L_8c024c80;
    }
    r12 = r12 + 1u;
L_8c024c80:
    if ((s32)r6 < (s32)r11) {
        goto L_8c024c2c;
    }
    r0 = r12;
    goto L_epi;

/* 8c024c88: when r7 (the global at 8c0a72d4) is set, update the flag at 8c0a5b30. */
L_8c024c88:
    if (r7 != 0u) {
        goto L_8c024c90;
    }
    goto L_ret0;
L_8c024c90:
    r2 = 0x8c0a5b30u;
    r1 = rd32(r2);
    if (r1 == 0u) {
        goto L_8c024cac;
    }
    r0 = 0x220u;
    r1 = rd32(r7 + r0);
    r3 = rd32(r1 + 0xcu);
    if (r3 != 0u) {
        goto L_8c024ca6;
    }
    goto L_ret0;
L_8c024ca6:
    wr32(0x8c0a5b30u, r13);
    goto L_ret0;
L_8c024cac:
    r0 = 0x220u;
    r0 = rd32(r7 + r0);
    r0 = rd32(r0 + 0xcu);
    r0 = r0 & 0xcu;
    if (r0 == 0xcu) {
        goto L_8c024cbc;
    }
    goto L_ret0;
L_8c024cbc:
    wr32(0x8c0a5b30u, r12);
    goto L_ret0;

/* 8c024cc2: call 8c0482c0 with the record selected by the index at 8c0a5b34. */
L_8c024cc2:
    r2 = 0x8c0a5b34u;
    r5 = 0u;
    wrf32(r6, fr4);
    r0 = rd32(r2);
    r0 = r0 << 2;
    r4 = rd32(r9 + r0);
    r0 = 0x8c024cf4u;
    fr8 = rdf32(r0);
    r0 = 0x8c024cf8u;
    fr7 = rdf32(r0);
    r0 = 0x8c024cfcu;
    fr6 = rdf32(r0);
    r0 = 0x8c024d00u;
    fr5 = rdf32(r0);
    r0 = 0x8c024d04u;
    fr4 = rdf32(r0);
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    load_stack_args(&args, sp);
    (void)tc_call(0x8c0482c0u, &args);
    goto L_ret0;

/* 8c024d0c: adjust the float at (r6) by fr4 from the record's flag word. */
L_8c024d0c:
    if (r7 == 0u) {
        goto L_8c024d38;
    }
    r0 = 0x8c024df0u;
    r1 = 0x880u;
    fr4 = rdf32(r0);
    r0 = 0x220u;
    r2 = rd32(r7 + r0);
    r2 = rd32(r2 + 0x8u);
    if ((r2 & r1) == 0u) {
        goto L_8c024d28;
    }
    fr3 = rdf32(r6);
    fr3 = fr3 + fr4;
    wrf32(r6, fr3);
    goto L_8c024d38;
L_8c024d28:
    r2 = rd32(r7 + r0);
    r3 = 0x440u;
    r2 = rd32(r2 + 0x8u);
    if ((r3 & r2) == 0u) {
        goto L_8c024d38;
    }
    fr3 = rdf32(r6);
    fr3 = fr3 - fr4;
    wrf32(r6, fr3);
L_8c024d38:
    r2 = 0x8c0a4110u;
    r3 = 0x8c0a5b3cu;
    r4 = 0x8c0a5b00u;
    wr32(r3, r12);
    r0 = rd32(r2);
    if ((r0 & 0x8u) == 0u) {
        goto L_8c024d66;
    }
    r0 = 0x8c0a5e5cu;
    r1 = rd32(r0);
    r0 = r1;
    r1 = r1 << 2;
    r1 = r1 + r0;
    r0 = 0x8c0c9078u;
    r1 = r1 << 2;
    r1 = r1 << 2;
    r3 = rd32(r0 + r1);
    if (r3 != 0u) {
        wr32(r4, r12);
    }
    goto L_ret0;
L_8c024d66:
    r0 = 0x8c0a5abcu;
    r2 = 0x8c0a5ac0u;
    r1 = rd32(r0);
    r3 = rd32(r2);
    r1 = r1 << 2;
    r0 = 0x8c0c9078u;
    r1 = r1 << 1;
    r1 = r1 + r3;
    r2 = r1;
    r1 = r1 << 2;
    r1 = r1 + r2;
    r1 = r1 << 2;
    r1 = r1 << 2;
    r2 = rd32(r0 + r1);
    if (r2 != 0u) {
        wr32(r4, r12);
    }
    goto L_ret0;

/* 8c024d8e: set the flag at 8c0a5b48 and fall into the shared 8c025100 store. */
L_8c024d8e:
    r2 = 0x8c0a5b48u;
    wr32(r2, r12);
    goto L_8c025100;

/* 8c024d96: state-machine step for global 8c0a600c and 8c0a6008. */
L_8c024d96:
    r1 = rd32(sp);
    if (r1 != 0u) {
        goto L_8c024dce;
    }
    r2 = 0x8c0a600cu;
    r0 = rd32(r2);
    if (r0 != 1u) {
        goto L_8c024dce;
    }
    r0 = 0x8c0a7790u;
    r2 = 0x8c0a6008u;
    r3 = 0x8c0a600cu;
    wr32(r3, r13);
    wr32(r2, r13);
    r1 = rd32(r0);
    if (r1 != 0u) {
        goto L_8c024db8;
    }
    goto L_ret0;
L_8c024db8:
    r3 = 0x8c0a7788u;
    r0 = rd32(r3);
    if (r0 == 2u) {
        goto L_8c024dc4;
    }
    goto L_ret0;
L_8c024dc4:
    r4 = 0u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
    goto L_ret0;
L_8c024dce:
    r0 = rd32(sp);
    if (r0 == 1u) {
        goto L_8c024dd8;
    }
    goto L_ret0;
L_8c024dd8:
    r3 = 0x8c0a600cu;
    r2 = rd32(r3);
    if (r2 == 0u) {
        goto L_8c024de4;
    }
    goto L_ret0;
L_8c024de4:
    goto L_ret1;

/* 8c024e28: if global 8c0a6008-style frame words say so, call 8c056db4(1). */
L_8c024e28:
    r0 = rd32(sp + 4u);
    if (r0 == 1u) {
        goto L_ret0;
    }
    r0 = rd32(sp + 8u);
    if (r0 != 2u) {
        goto L_ret0;
    }
    r4 = 1u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c024e46: same test as 8c024e28 with the first frame word non-zero, calls 8c056db4(0). */
L_8c024e46:
    r2 = rd32(sp + 4u);
    if (r2 == 0u) {
        goto L_ret0;
    }
    r0 = rd32(sp + 8u);
    if (r0 != 2u) {
        goto L_ret0;
    }
    r4 = 0u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c024e64: optional call 8c056db4(1), then set 8c0a600c and 8c0a6008 to 1. */
L_8c024e64:
    r0 = rd32(sp + 4u);
    if (r0 == 1u) {
        goto L_8c024e76;
    }
    r0 = rd32(sp + 8u);
    if (r0 != 2u) {
        goto L_8c024e76;
    }
    r4 = 1u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
L_8c024e76:
    r3 = 0x8c0a6008u;
    r2 = 0x8c0a600cu;
    wr32(r2, r12);
    wr32(r3, r12);
    goto L_ret0;

/* 8c024e7e: optional call 8c056db4(0), then set 8c0a600c and 8c0a6008 to 0. */
L_8c024e7e:
    r2 = rd32(sp + 4u);
    if (r2 == 0u) {
        goto L_8c024e90;
    }
    r0 = rd32(sp + 8u);
    if (r0 != 2u) {
        goto L_8c024e90;
    }
    r4 = 0u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
L_8c024e90:
    r3 = 0x8c0a6008u;
    r2 = 0x8c0a600cu;
    wr32(r2, r13);
    wr32(r3, r13);
    goto L_ret0;

/* 8c024e98: state step on 8c0a600c and 8c0a6008 with the frame word at sp. */
L_8c024e98:
    r0 = rd32(sp);
    if (r0 != 1u) {
        goto L_8c024eae;
    }
    r2 = 0x8c0a600cu;
    r1 = rd32(r2);
    if (r1 != 0u) {
        goto L_8c024eae;
    }
    wr32(0x8c0a6008u, r13);
    wr32(0x8c0a600cu, r13);
    goto L_ret0;
L_8c024eae:
    r3 = rd32(sp);
    if (r3 != 0u) {
        goto L_ret0;
    }
    r3 = 0x8c0a600cu;
    r0 = rd32(r3);
    if (r0 == 1u) {
        goto L_8c024ec4;
    }
    goto L_ret0;
L_8c024ec4:
    r0 = 0x8c0a7790u;
    r3 = 0x8c0a6008u;
    r1 = 0x8c0a600cu;
    wr32(r1, r13);
    wr32(r3, r13);
    r2 = rd32(r0);
    if (r2 != 0u) {
        goto L_8c024ed8;
    }
    goto L_ret0;
L_8c024ed8:
    r2 = 0x8c0a7788u;
    r0 = rd32(r2);
    if (r0 != 2u) {
        goto L_ret0;
    }
    r4 = 0u;
    (void)call_plain(0x8c056db4u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c024eee: return the word at 8c0a6010 through the shared 8c025064 tail. */
L_8c024eee:
    r2 = 0x8c0a6010u;
    goto L_8c025064;

/* 8c024ef4: return 1 when the global at 8c0a4110 has bit 3 set. */
L_8c024ef4:
    r1 = 0x8c0a4110u;
    r0 = rd32(r1);
    if ((r0 & 0x8u) != 0u) {
        goto L_ret1;
    }
    goto L_ret0;

/* 8c024f04: latch 8c0a5b2c / 8c0a5b28 from the global at 8c0a76c4, then call 8c068220 and friends. */
L_8c024f04:
    r1 = 0x8c0a5b2cu;
    r4 = rd32(r1);
    if (r4 == 0u) {
        goto L_8c024fdc;
    }
    r2 = 0x8c0a76c4u;
    r0 = rd32(r2);
    if (!(r0 > r4)) {
        goto L_8c024fdc;
    }
    r3 = 0x8c0a5b28u;
    r1 = rd32(r3);
    if (r1 == 0u) {
        goto L_8c024f3a;
    }
    r4 = 0x8c0d1718u;
    r5 = r8;
    r0 = call_plain(0x8c05078cu, sp, r4, r5, r6, r7);
    r4 = r0;
    if ((r4 & r12) != 0u) {
        wr32(0x8c0a5b28u, r13);
        wr32(0x8c0a5b2cu, r13);
    }
    goto L_ret0;
L_8c024f3a:
    r0 = call_plain(0x8c068220u, sp, r4, r5, r6, r7);
    if ((s32)r0 >= 0) {
        r0 = r0 & 1u;
    } else {
        r0 = ~r0;
        r0 = r0 + 1u;
        r0 = r0 & 1u;
        r0 = ~r0;
        r0 = r0 + 1u;
    }
    if (r0 == 0u) {
        goto L_8c024fa8;
    }
    r2 = 0x8c0a76c4u;
    r4 = 0x8c0d1718u;
    r5 = 0x8c0d176cu;
    r7 = rd32(r2);
    r3 = 0x8c0d1764u;
    r6 = rd32(r3);
    (void)call_plain(0x8c0506fcu, sp, r4, r5, r6, r7);
    goto L_8c024fb8;
L_8c024fa8:
    r3 = 0x8c0a76c4u;
    r4 = 0x8c0d1718u;
    r5 = 0x8c0d176cu;
    r7 = rd32(r3);
    r2 = 0x8c0d1768u;
    r6 = rd32(r2);
    (void)call_plain(0x8c0506fcu, sp, r4, r5, r6, r7);
L_8c024fb8:
    r0 = call_plain(0x8c068220u, sp, r4, r5, r6, r7);
    r1 = r0;
    r0 = call_rlo01(0x8c067dc0u, sp, r4, r5, r6, r7, 0xc8u, r1);
    fpul = r0;
    fr2 = rdf32(0x8c0250acu);
    r3 = 0x8c0d1740u;
    fr3 = (f32)(s32)fpul;
    r2 = 0x8c0a5b28u;
    fr3 = -fr3;
    fr3 = fr3 + fr2;
    wrf32(r3, fr3);
    wr32(r2, r12);
    goto L_ret0;
L_8c024fdc:
    if (r4 != 0u) {
        goto L_ret0;
    }
    r0 = call_plain(0x8c068220u, sp, r4, r5, r6, r7);
    r1 = r0;
    r0 = call_rlo01(0x8c067dc0u, sp, r4, r5, r6, r7, 0x14u, r1);
    r0 = r0 + 0xau;
    r2 = 1000u;
    r0 = r2 * r0;
    r8 = r8 + r0;
    wr32(0x8c0a5b2cu, r8);
    goto L_ret0;

/* 8c025000: call 8c03119e(4). */
L_8c025000:
    (void)call_plain(0x8c03119eu, sp, 4u, r5, r6, r7);
    goto L_ret0;

/* 8c02500a: clear 8c0a5b28 and 8c0a5b2c. */
L_8c02500a:
    r1 = 0x8c0a5b2cu;
    r2 = 0x8c0a5b28u;
    wr32(r2, r13);
    wr32(r1, r13);
    goto L_ret0;

/* 8c025012: compare the globals at 8c0a6134 and 8c0d2220; update 8c0a5af4 and call 8c067c64 when they differ. */
L_8c025012:
    r0 = 0x8c0a6134u;
    r3 = 0x8c0d2220u;
    r1 = rd32(r0);
    r0 = rd32(r3);
    r5 = 0x8c0a5af4u;
    r2 = 0x8c0a6118u;
    r4 = rd32(r2);
    if (r0 != r1) {
        goto L_8c025032;
    }
    r0 = 0x8c0a611cu;
    r4 = r4 << 2;
    r4 = r4 << 1;
    r1 = rd32(r0 + r4);
    r1 = r1 - 1u;
    wr32(r5, r1);
    goto L_8c02503c;
L_8c025032:
    r1 = r4;
    r0 = call_rlo01(0x8c067c64u, sp, r4, r5, r6, r7, 7u, r1);
    wr32(r5, r0);
L_8c02503c:
    r4 = 0x8c0a5a6cu;
    r3 = 0x08000000u;
    r2 = 0x8c0a5af8u;
    wr32(r2, r13);
    r1 = rd32(r4);
    r1 = r1 | r3;
    wr32(r4, r1);
    goto L_ret0;

/* 8c02504c: return the word at 8c0c902c + 80 * (the index at 8c0a5e5c). */
L_8c02504c:
    r2 = 0x8c0a5e5cu;
    r1 = 0x8c0c902cu;
    r0 = rd32(r2);
    r2 = r0;
    r0 = r0 << 2;
    r0 = r0 + r2;
    r0 = r0 << 2;
    r0 = r0 << 2;
    r0 = rd32(r0 + r1);
    goto L_epi;

/* 8c025062: return the word at 8c0a5abc. */
L_8c025062:
    r2 = 0x8c0a5abcu;
L_8c025064:
    r0 = rd32(r2);
    goto L_epi;

/* 8c025068: return the word at 8c0a5ac0. */
L_8c025068:
    r1 = 0x8c0a5ac0u;
    r0 = rd32(r1);
    goto L_epi;

/* 8c025070: store 1 at the record's 0x14 word for indices 0x61..0x64. */
L_8c025070:
    r10 = r10 - 0x61u;
    r2 = r10;
    r10 = r10 << 2;
    r10 = r10 + r2;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x14u, r12);
    goto L_ret0;

/* 8c025082: store 6 (or 7) at 8c0a5b58 and clear 8c0a5b5c. */
L_8c025082:
    r2 = 6u;
    goto L_8c025088;
L_8c025086:
    r2 = 7u;
L_8c025088:
    r0 = 0x8c0a5b5cu;
    r1 = 0x8c0a5b58u;
    wr32(r1, r2);
    wr32(r0, r13);
    goto L_ret0;

/* 8c0250fc: set 8c0a5b4c, then clear 8c0a5b60 and 8c0a5b64. */
L_8c0250fc:
    r2 = 0x8c0a5b4cu;
    wr32(r2, r12);
L_8c025100:
    r1 = 0x8c0a5b60u;
    r3 = 0x8c0a5b64u;
    wr32(r1, r13);
    wr32(r3, r13);
    goto L_ret0;

/* 8c02510a: call 8c019e60(8c0a61b4 value, 8c0a61b8 value). */
L_8c02510a:
    r1 = 0x8c0a61b8u;
    r2 = 0x8c0a61b4u;
    r5 = rd32(r1);
    r4 = rd32(r2);
    (void)call_plain(0x8c019e60u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c02511a: call 8c0482c0 with the record at 2008 + r9, then clear 8c0a5b44 and set 8c0a5b40. */
L_8c02511a:
    r0 = 0x7d8u;
    r5 = 0u;
    wrf32(r6, fr4);
    r4 = rd32(r9 + r0);
    r0 = 0x8c0251f4u;
    fr8 = rdf32(r0);
    r0 = 0x8c0251f8u;
    fr7 = rdf32(r0);
    r0 = 0x8c0251fcu;
    fr6 = rdf32(r0);
    r0 = 0x8c025200u;
    fr5 = rdf32(r0);
    fr4 = fr5;
    args.r[0] = r4;
    args.r[1] = r5;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    load_stack_args(&args, sp);
    (void)tc_call(0x8c0482c0u, &args);
    r3 = 0x8c0a5b40u;
    r2 = 0u;
    r1 = 0x8c0a5b44u;
    wr32(r3, r12);
    wr32(r1, r2);
    goto L_ret0;

/* 8c025144: add 1.0 to the float at (r6); set 8c0a5b40; return 1 when 8c0a5b44 is non-zero. */
L_8c025144:
    fr2 = rdf32(r6);
    fr3 = 1.0f;
    r0 = 0x8c0a5b44u;
    fr2 = fr2 + fr3;
    r2 = 0x8c0a5b40u;
    wrf32(r6, fr2);
    wr32(r2, r12);
    r1 = rd32(r0);
    if (r1 != 0u) {
        goto L_ret1;
    }
    goto L_ret0;

/* 8c025160: store 1 at 8c0a5b60. */
L_8c025160:
    r2 = 0x8c0a5b60u;
    wr32(r2, r12);
    goto L_ret0;

/* 8c025166: store 1 at 8c0a5b64. */
L_8c025166:
    r1 = 0x8c0a5b64u;
    wr32(r1, r12);
    goto L_ret0;

/* 8c02516c: store 1 at 8c0a5b68. */
L_8c02516c:
    r0 = 0x8c0a5b68u;
    wr32(r0, r12);
    goto L_ret0;

/* 8c025172: clear 8c0a5b68. */
L_8c025172:
    r1 = 0x8c0a5b68u;
    wr32(r1, r13);
    goto L_ret0;

/* 8c025178: return 1 when the signed word at 8c0a72a8 is negative. */
L_8c025178:
    r2 = 0x8c0a72a8u;
    r0 = rd32(r2);
    if ((s32)r0 < 0) {
        goto L_ret1;
    }
    goto L_ret0;

/* 8c025188: consume the word at 8c0a40a4 (clear it and return 1 when it was set). */
L_8c025188:
    r4 = 0x8c0a40a4u;
    r2 = rd32(r4);
    if (r2 != 0u) {
        wr32(r4, r13);
        goto L_ret1;
    }
    goto L_ret0;

/* 8c025198: consume the word at 8c0a40a8 (clear it and return 1 when it was set). */
L_8c025198:
    r4 = 0x8c0a40a8u;
    r3 = rd32(r4);
    if (r3 != 0u) {
        wr32(r4, r13);
        goto L_ret1;
    }
    goto L_ret0;

/* 8c0251aa: store 1 at 8c0a5b6c. */
L_8c0251aa:
    r3 = 0x8c0a5b6cu;
    wr32(r3, r12);
    goto L_ret0;

/* 8c0251b0: clear 8c0a5b6c. */
L_8c0251b0:
    r1 = 0x8c0a5b6cu;
    wr32(r1, r13);
    goto L_ret0;

/* 8c0251b6: return the global at 8c0a601c (the value of r4 on entry to this block). */
L_8c0251b6:
    r0 = r4;
    goto L_epi;

/* 8c0251ba: epilogue, then tail call 8c024744 with the entry stack pointer. */
L_8c0251ba:
    sp = sp + 40u;
    return call_plain(0x8c024744u, sp, r4, r5, r6, r7);

/* 8c0251cc: store 1 at 8c0a60f8. */
L_8c0251cc:
    r2 = 0x8c0a60f8u;
    wr32(r2, r12);
    goto L_ret0;

/* 8c0251d2: store 1 at 8c0a60fc. */
L_8c0251d2:
    r1 = 0x8c0a60fcu;
    wr32(r1, r12);
    goto L_ret0;

/* 8c02522c: store 2 at 8c0a60fc. */
L_8c02522c:
    r0 = 0x8c0a60fcu;
    wr32(r0, r11);
    goto L_ret0;

/* 8c025232: call 8c0247f0. */
L_8c025232:
    (void)call_plain(0x8c0247f0u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c02523a: call 8c024844. */
L_8c02523a:
    (void)call_plain(0x8c024844u, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c025242: store 1 at the record's 0x1c word for indices 0x7b..0x7e. */
L_8c025242:
    r10 = r10 - 0x7bu;
    r2 = r10;
    r10 = r10 << 2;
    r10 = r10 + r2;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x1cu, r12);
    goto L_ret0;

/* 8c025254: return the record's 0x1c word for indices 0x7f..0x82. */
L_8c025254:
    r0 = r10 - 0x7fu;
    r2 = r0;
    r0 = r0 << 2;
    r0 = r0 + r2;
    r0 = r0 << 2;
    r0 = r0 << 1;
    r0 = r0 + r5;
    r0 = rd32(r0 + 0x1cu);
    goto L_epi;

/* 8c02526a: clear the record's 0x1c word for indices 0x83..0x86. */
L_8c02526a:
    r10 = r10 - 0x83u;
    r1 = r10;
    r10 = r10 << 2;
    r10 = r10 + r1;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x1cu, r13);
    goto L_ret0;

/* 8c02527e: set the record's 0x20 word to 1 and its 0x24 word to 0 for indices 0x87..0x8a. */
L_8c02527e:
    r4 = r10 - 0x87u;
    r2 = r4;
    r4 = r4 << 2;
    r4 = r4 + r2;
    r4 = r4 << 2;
    r4 = r4 << 1;
    r4 = r4 + r5;
    wr32(r4 + 0x20u, r12);
    wr32(r4 + 0x24u, r13);
    goto L_ret0;

/* 8c025294: return the record's 0x20 word for indices 0x8b..0x8e. */
L_8c025294:
    r0 = r10 - 0x8bu;
    r2 = r0;
    r0 = r0 << 2;
    r0 = r0 + r2;
    r0 = r0 << 2;
    r0 = r0 << 1;
    r0 = r0 + r5;
    r0 = rd32(r0 + 0x20u);
    goto L_epi;

/* 8c0252a8: clear the record's 0x20 word for indices 0x8f..0x92. */
L_8c0252a8:
    r10 = r10 - 0x8fu;
    r1 = r10;
    r10 = r10 << 2;
    r10 = r10 + r1;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x20u, r13);
    goto L_ret0;

/* 8c0252bc: return the flag bit 0 of the word at 8c0fc0c4 (bit 0 of r12). */
L_8c0252bc:
    r2 = 0x8c0fc0c4u;
    r0 = rd32(r2);
    r0 = r0 & r12;
    goto L_epi;

/* 8c0252c4: clear bit 0 of 8c0fc0c4, clear 8c0a5b30, and clear the record at 8c0a72d4's 0x220 pointer's 0xc word. */
L_8c0252c4:
    r3 = 0x8c0fc0c4u;
    r2 = 0xfffffffeu;
    r0 = 0x8c0a72d4u;
    r1 = rd32(r3);
    r1 = r1 & r2;
    wr32(r3, r1);
    r3 = 0x8c0a5b30u;
    wr32(r3, r13);
    r2 = rd32(r0);
    if (r2 == 0u) {
        goto L_ret0;
    }
    r2 = rd32(r0);
    r0 = 0x220u;
    r1 = rd32(r2 + r0);
    wr32(r1 + 0xcu, r13);
    goto L_ret0;

/* 8c0252e4: store 1 at 8c0a5a80. */
L_8c0252e4:
    r2 = 0x8c0a5a80u;
    wr32(r2, r12);
    goto L_ret0;

/* 8c0252ea: if the word at 8c0a72d8 is non-zero, copy it to 8c0a72d4 and clear the source. */
L_8c0252ea:
    r5 = 0x8c0a72d8u;
    r4 = rd32(r5);
    if (r4 == 0u) {
        goto L_ret0;
    }
    r1 = 0x8c0a72d4u;
    wr32(r1, r4);
    wr32(r5, r13);
    goto L_ret0;

/* 8c0252fa: store 1 at 8c0a5a84. */
L_8c0252fa:
    r2 = 0x8c0a5a84u;
    wr32(r2, r12);
    goto L_ret0;

/* 8c025300: store 1 at 8c0a5a88. */
L_8c025300:
    r0 = 0x8c0a5a88u;
    wr32(r0, r12);
    goto L_ret0;

/* 8c025306: store r8 at 8c0a5b70. */
L_8c025306:
    r1 = 0x8c0a5b70u;
    wr32(r1, r8);
    goto L_ret0;

/* 8c02530c: clear 8c0a5b70. */
L_8c02530c:
    r0 = 0x8c0a5b70u;
    wr32(r0, r13);
    goto L_ret0;

/* 8c025312: store r8 at 8c0a5c04, then call 8c014e6c(8c0c7fcc, 0, 0, 1). */
L_8c025312:
    r1 = 0x8c0a5c04u;
    r6 = 0u;
    r4 = 0x8c0c7fccu;
    r7 = 1u;
    wr32(r1, r8);
    r5 = r6;
    (void)call_plain(0x8c014e6cu, sp, r4, r5, r6, r7);
    goto L_ret0;

/* 8c025360: when the word at 8c0a5c04 is non-zero, convert r8 - it to a 24-bit fraction and store it at 8c0c7fcc+0x2c. */
L_8c025360:
    r2 = 0x8c0a5c04u;
    r4 = rd32(r2);
    if (r4 == 0u) {
        goto L_ret0;
    }
    r8 = r8 - r4;
    fpul = r8;
    fr3 = (f32)(s32)fpul;
    if ((s32)r8 >= 0) {
        goto L_8c025378;
    }
    r0 = 0x8c0253e0u;
    fr2 = rdf32(r0);
    fr3 = fr3 + fr2;
L_8c025378:
    r0 = 0x8c0253e4u;
    fr4 = fr3;
    fr2 = rdf32(r0);
    fr3 = 1.0f;
    fr4 = fr4 * fr2;
    if (!(fr4 > fr3)) {
        goto L_8c02538c;
    }
    r0 = 0x8c0a5c04u;
    fr4 = fr3;
    wr32(r0, r13);
L_8c02538c:
    r0 = 0x8c0253e8u;
    fr2 = fr4;
    fr3 = rdf32(r0);
    r2 = 0x00ffffffu;
    fr2 = fr2 * fr3;
    r3 = 0x8c0c7fccu;
    fpul = (u32)sh4_ftrc(fr2);
    r4 = fpul;
    r4 = r4 << 16;
    r4 = r4 << 8;
    r4 = r4 | r2;
    wr32(r3 + 0x2cu, r4);
    goto L_ret0;

/* 8c0253a8: clear 8c0a5c04. */
L_8c0253a8:
    r2 = 0x8c0a5c04u;
    wr32(r2, r13);
    goto L_ret0;

/* 8c0253ae: set the record's 0x24 word to 1 for indices 0x9e..0xa1. */
L_8c0253ae:
    r10 = r10 - 0x9eu;
    r2 = r10;
    r10 = r10 << 2;
    r10 = r10 + r2;
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r5;
    wr32(r10 + 0x24u, r12);
    goto L_ret0;

/* 8c0253c2: store 1 at 8c0a5ad8. */
L_8c0253c2:
    r2 = 0x8c0a5ad8u;
    wr32(r2, r12);
    goto L_ret0;

L_ret1:
    r0 = 1u;
    goto L_epi;
L_ret0:
    r0 = 0u;
L_epi:
    return r0;
}
