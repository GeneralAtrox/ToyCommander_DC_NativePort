#include "tc_rt.h"

static void zero_args(TcArgs *a)
{
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

void fn_8c02fad8(void)
{
    TcArgs a;
    u32 sp = 0x8cffe000u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 pr = 0u;
    u32 p;
    u32 q;
    u32 end;
    u32 i;
    u32 k;
    u32 ptr;
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = 0u;
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r7 = 0u;
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    f32 f6 = 0.0f;
    f32 f7 = 0.0f;
    f32 f8 = 0.0f;

    /* prologue: save r13..r8 and PR, then sp -= 0xb8 */
    sp -= 4u;
    wr32(sp, r13);
    sp -= 4u;
    wr32(sp, r12);
    sp -= 4u;
    wr32(sp, r11);
    sp -= 4u;
    wr32(sp, r10);
    sp -= 4u;
    wr32(sp, r9);
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, pr);
    sp -= 0xb8u;

    /* copy 16 bytes from global 8c09fa3c to sp+0xa8 */
    wr32(sp + 0xa8u, rd32(0x8c09fa3cu));
    wr32(sp + 0xacu, rd32(0x8c09fa40u));
    wr32(sp + 0xb0u, rd32(0x8c09fa44u));
    wr32(sp + 0xb4u, rd32(0x8c09fa48u));

    /* copy 16 bytes from global 8c09fa4c to sp+0x98 */
    wr32(sp + 0x98u, rd32(0x8c09fa4cu));
    wr32(sp + 0x9cu, rd32(0x8c09fa50u));
    wr32(sp + 0xa0u, rd32(0x8c09fa54u));
    wr32(sp + 0xa4u, rd32(0x8c09fa58u));

    wr32(sp + 0x1cu, 0u);
    wrf32(sp + 0x48u, rdf32(0x8c02fc08u));
    wrf32(sp + 0x4cu, rdf32(0x8c02fc0cu));

    /* call 8c028f9a(r4=0xffb9bcdc, r5=0xff1031c9, r6=0xff04192e, fr4) */
    zero_args(&a);
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.fr[0] = rdf32(0x8c02fc1cu);
    (void)tc_call(0x8c028f9au, &a);

    /* call 8c028556() */
    zero_args(&a);
    (void)tc_call(0x8c028556u, &a);

    r13 = 0xff000000u;

    /* call 8c0511a2(r4=r13, fr4=0, fr5..fr8 from pool) */
    zero_args(&a);
    a.r[0] = r13;
    a.fr[0] = 0.0f;
    a.fr[1] = rdf32(0x8c02fc38u);
    a.fr[2] = rdf32(0x8c02fc34u);
    a.fr[3] = rdf32(0x8c02fc30u);
    a.fr[4] = rdf32(0x8c02fc2cu);
    (void)tc_call(0x8c0511a2u, &a);

    /* call 8c0511a2(r4=r13, fr4=pool 8c02fc48, fr5=0, fr6, fr7, fr8) */
    zero_args(&a);
    a.r[0] = r13;
    a.fr[0] = rdf32(0x8c02fc48u);
    a.fr[1] = 0.0f;
    a.fr[2] = rdf32(0x8c02fc44u);
    a.fr[3] = rdf32(0x8c02fc40u);
    a.fr[4] = rdf32(0x8c02fc2cu);
    (void)tc_call(0x8c0511a2u, &a);

    /* scan loop over 8c0c7dd4..8c0c7de4 in 16-byte steps; keep max in [sp+0x1c] */
    p = 0x8c0c7dd4u;
    q = p;
    end = 0x8c0c7de4u;
    if (p < end) {
        do {
            if ((s32)rd32(p) > (s32)rd32(sp + 0x1cu)) {
                wr32(sp + 0x1cu, rd32(q));
            }
            if ((s32)rd32(p + 4u) > (s32)rd32(sp + 0x1cu)) {
                wr32(sp + 0x1cu, rd32(q + 4u));
            }
            if ((s32)rd32(p + 8u) > (s32)rd32(sp + 0x1cu)) {
                wr32(sp + 0x1cu, rd32(q + 8u));
            }
            if ((s32)rd32(p + 12u) > (s32)rd32(sp + 0x1cu)) {
                wr32(sp + 0x1cu, rd32(q + 12u));
            }
            p += 16u;
            q += 16u;
        } while (p < end);
    }

    /* call 8c028e94(r4=0x2aaa) */
    zero_args(&a);
    a.r[0] = 0x2aaau;
    (void)tc_call(0x8c028e94u, &a);

    /* init: r9 = sp + 0x58, r8 = 1, globals stored into frame */
    r9 = sp + 0x58u;
    wr32(sp + 0x08u, 0u);
    wr32(sp + 0x34u, 0u);
    wr32(sp + 0x2cu, 0u);
    wr32(sp + 0x30u, 0u);
    r8 = 1u;
    wr32(sp + 0x38u, 0x8c0a60e8u);
    wr32(sp + 0x44u, 0x8c0d0c98u);
    r13 = 0x8c0cabc0u;
    wr32(sp + 0x3cu, 0x8c0a6048u);
    wr32(sp + 0x40u, 0x8c0d35ecu);

L_loop:
    /* LAB_8c02fbee: outer loop over i = [sp+8] = 0..3 */
    i = rd32(sp + 0x08u);
    if ((s32)rd32(0x8c0a6050u + 40u * i) < 2) {
        goto L_next;
    }

    /* LAB_8c02fc80 */
    r4 = 0x8c0a6048u + 40u * i;
    wr32(sp + 0x28u, rd32(0x8c0c7dd4u + 4u * rd32(r4)));
    r12 = 0x4cu * rd32(r4 + 4u) + 0x8c0cd418u;
    wr32(sp + 0x18u, 4u * i);
    f2 = rdf32(sp + 0xa8u + 4u * i);
    f3 = rdf32(0x8c02fde0u);
    f2 = f2 + f3;
    wrf32(sp + 0x24u, f2);
    f0 = rdf32(sp + 0x98u + 4u * i);
    f1 = 185.0f;
    f0 = f0 + f1;
    wrf32(sp + 0x20u, f0);
    f3 = rdf32(0x8c02fde8u);
    f2 = rdf32(sp + 0x24u);
    f2 = f2 + f3;
    wrf32(sp + 0x24u, f2);
    f1 = rdf32(0x8c02fdecu);
    f0 = rdf32(sp + 0x20u);
    f0 = f0 - f1;
    wrf32(sp + 0x20u, f0);
    f3 = rdf32(0x8c02fdf0u);
    f2 = rdf32(sp + 0x24u);
    f2 = f2 + f3;
    wrf32(sp + 0x24u, f2);
    f1 = rdf32(0x8c02fdf4u);
    f0 = rdf32(sp + 0x20u);
    f0 = f0 - f1;
    wrf32(sp + 0x20u, f0);
    if (rd32(0x8c0a5accu) != 0u) {
        goto L_030028;
    }

    /* LAB_8c02fd18 */
    f3 = rdf32(sp + 0x24u);
    wrf32(sp + 0x4u, f3);
    f0 = f0 + rdf32(0x8c02fdfcu);
    f7 = f0;
    f5 = f0;
    wrf32(sp + 0u, f0);
    f8 = rdf32(0x8c02fe00u);
    f3 = rdf32(0x8c02fde8u);
    f2 = rdf32(0x8c02fe04u);
    f6 = rdf32(sp + 0x4u);
    f1 = rdf32(0x8c02fe08u);
    f4 = rdf32(sp + 0x4u);
    f7 = f7 + f3;
    f6 = f6 + f2;
    f4 = f4 + f1;
    zero_args(&a);
    a.r[0] = 0x8c0cd33cu;
    a.r[1] = rd32(rd32(sp + 0x44u));
    a.r[2] = 0xffffffffu;
    a.r[3] = 0u;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    (void)tc_call(0x8c029308u, &a);
    f2 = rdf32(sp + 0u);
    f3 = rdf32(0x8c02fdf4u);
    f2 = f2 + f3;
    wrf32(sp + 0u, f2);
    f1 = rdf32(0x8c02fde8u);
    f0 = rdf32(sp + 0x4u);
    r10 = 20u * i;
    f0 = f0 + f1;
    r11 = rd32(sp + 0x3cu);
    r12 = r11;
    wrf32(sp + 0x10u, f0);
    f3 = rdf32(0x8c02fe18u);
    f2 = rdf32(sp + 0x4u);
    f2 = f2 + f3;
    wrf32(sp + 0x14u, f2);
    r10 = r10 + 0x8c0cdc68u;
    if (r12 >= rd32(sp + 0x38u)) {
        goto L_030076;
    }

    /* LAB_8c02fd9c */
L_02fd9c:
    if ((s32)rd32(r12 + 8u) >= 2) {
        /* LAB_8c02fda4 */
        f8 = rdf32(0x8c02fe00u);
        f7 = rdf32(sp + 0u);
        f3 = rdf32(0x8c02fde8u);
        f6 = rdf32(sp + 0x10u);
        r5 = rd32(r11);
        f7 = f7 + f3;
        r3 = r5;
        r5 = 20u * r5;
        f5 = rdf32(sp + 0u);
        f4 = rdf32(sp + 4u);
        r5 = r5 + 0x8c0cd3b4u;
        wr32(sp + 0xcu, r5);
        r5 = rd32(r5 + 0x10u);
        r4 = rd32(sp + 0xcu);
        /* call 8c029308(r4, r5, r6=-1, r7=0, fr4..fr8) */
        zero_args(&a);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0u;
        a.fr[0] = f4;
        a.fr[1] = f5;
        a.fr[2] = f6;
        a.fr[3] = f7;
        a.fr[4] = f8;
        (void)tc_call(0x8c029308u, &a);

        r2 = rd32(r10);
        sp -= 4u;
        wr32(sp, r2);
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        /* call 8c06829c(r4=r9; stack s0=0x8c09f960, s1=old [r10]) */
        zero_args(&a);
        a.r[0] = r9;
        a.s[0] = 0x8c09f960u;
        a.s[1] = r2;
        (void)tc_call(0x8c06829cu, &a);

        sp -= 4u;
        wr32(sp, r8);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        /* call 8c02872c(r4=r9, r5=0, r6=0, r7=-1; s0=0xff11429e, s1=r8; fr4..fr7) */
        f6 = rdf32(sp + 0x10u);
        f3 = 1.0f;
        f6 = f6 + f3;
        f5 = rdf32(sp + 0x24u);
        f7 = rdf32(0x8c030014u);
        zero_args(&a);
        a.r[0] = r9;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0xffffffffu;
        a.fr[0] = rdf32(0x8c030018u);
        a.fr[1] = f5;
        a.fr[2] = f6;
        a.fr[3] = f7;
        a.s[0] = 0xff11429eu;
        a.s[1] = r8;
        (void)tc_call(0x8c02872cu, &a);
        sp += 0x10u;
        f2 = rdf32(sp + 0u);
        f3 = rdf32(0x8c030020u);
        f2 = f2 + f3;
        wrf32(sp + 0u, f2);
    }

    /* LAB_8c02fe6a, LAB_8c02feea, LAB_8c02ff6a: advance to the next element; run the body when its count is >= 2 */
    for (k = 0u; k < 3u; k++) {
        r12 += 0x28u;
        r2 = rd32(r12 + 8u);
        r10 += 4u;
        r11 += 0x28u;
        if ((s32)r2 < 2) {
            continue;
        }
        /* body (asm 8c02fe78, 8c02fef8, 8c02ff78) */
        f8 = rdf32(0x8c030014u);
        f3 = rdf32(0x8c030024u);
        r5 = rd32(r11);
        r5 = 20u * r5;
        ptr = r5 + 0x8c0cd3b4u;
        f7 = rdf32(sp + 0u);
        f6 = rdf32(sp + 0x10u);
        f7 = f7 + f3;
        f4 = rdf32(sp + 4u);
        f5 = rdf32(sp + 0u);
        wr32(sp + 0xcu, ptr);
        r5 = rd32(ptr + 0x10u);
        r4 = rd32(sp + 0xcu);
        /* call 8c029308(r4, r5, r6=-1, r7=0, fr4..fr8) */
        zero_args(&a);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0u;
        a.fr[0] = f4;
        a.fr[1] = f5;
        a.fr[2] = f6;
        a.fr[3] = f7;
        a.fr[4] = f8;
        (void)tc_call(0x8c029308u, &a);

        r2 = rd32(r10);
        sp -= 4u;
        wr32(sp, rd32(r10));
        sp -= 4u;
        wr32(sp, 0x8c09f960u);
        /* call 8c06829c(r4=r9; stack s0=0x8c09f960, s1=old [r10]) */
        zero_args(&a);
        a.r[0] = r9;
        a.s[0] = 0x8c09f960u;
        a.s[1] = r2;
        (void)tc_call(0x8c06829cu, &a);

        sp -= 4u;
        wr32(sp, r8);
        sp -= 4u;
        wr32(sp, 0xff11429eu);
        /* call 8c02872c(r4=r9, r5=0, r6=0, r7=-1; s0=0xff11429e, s1=r8; fr4..fr7) */
        f6 = rdf32(sp + 0x10u);
        f3 = 1.0f;
        f6 = f6 + f3;
        f5 = rdf32(sp + 0x24u);
        f7 = rdf32(0x8c030014u);
        zero_args(&a);
        a.r[0] = r9;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0xffffffffu;
        a.fr[0] = rdf32(0x8c030018u);
        a.fr[1] = f5;
        a.fr[2] = f6;
        a.fr[3] = f7;
        a.s[0] = 0xff11429eu;
        a.s[1] = r8;
        (void)tc_call(0x8c02872cu, &a);
        sp += 0x10u;
        f2 = rdf32(sp + 0u);
        f3 = rdf32(0x8c030020u);
        f2 = f2 + f3;
        wrf32(sp + 0u, f2);
    }

    /* LAB_8c02ffea */
    r12 += 0x28u;
    r10 += 4u;
    r11 += 0x28u;
    if (r12 >= rd32(sp + 0x38u)) {
        goto L_030076;
    }
    goto L_02fd9c;

    /* LAB_8c030028: ftrc fr0 and the 8c0299a4 call with a stack argument 4000 */
L_030028:
    sp -= 4u;
    wr32(sp, 4000u);
    f3 = rdf32(sp + 0x28u);
    r5 = (u32)sh4_ftrc(f0);
    r4 = (u32)sh4_ftrc(f3);
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 100u;
    a.r[3] = 90u;
    a.s[0] = 4000u;
    (void)tc_call(0x8c0299a4u, &a);
    sp += 4u;
    r1 = 0x8c0a76c4u;
    r2 = rd32(r1) * 50u;
    zero_args(&a);
    a.r[0] = r12;
    a.r[1] = r2;
    (void)tc_call(0x8c062ca0u, &a);
    zero_args(&a);
    a.r[0] = r12 + 0x24u;
    a.fr[0] = 0.0f;
    (void)tc_call(0x8c028528u, &a);
    zero_args(&a);
    a.r[0] = r12 + 0x24u;
    a.r[1] = 4000u;
    a.fr[0] = rdf32(0x8c030100u);
    (void)tc_call(0x8c061180u, &a);
    zero_args(&a);
    a.r[0] = r12;
    a.r[1] = 0u;
    (void)tc_call(0x8c028f6au, &a);
    goto L_030076;

L_030076:
    /* LAB_8c030076 */
    i = rd32(sp + 0x08u);
    r12 = rd32(0x8c0a6048u + 40u * i);
    f3 = rdf32(sp + 0x98u + 4u * i);
    f8 = rdf32(0x8c030110u);
    wrf32(sp + 0x50u, f3);
    f7 = f3;
    f2 = rdf32(sp + 0x4cu);
    f3 = rdf32(sp + 0xa8u + 4u * i);
    f7 = f7 + f2;
    wrf32(sp + 0x54u, f3);
    f1 = rdf32(sp + 0x48u);
    f5 = rdf32(sp + 0x50u);
    r11 = 20u * r12;
    f6 = f3;
    f6 = f6 + f1;
    r11 = r11 + 0x8c0cd364u;
    r5 = rd32(r11 + 0x10u);
    f4 = f3;
    /* call 8c029308(r4=r11, r5, r6=-1, r7=0, fr4..fr8) */
    zero_args(&a);
    a.r[0] = r11;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0u;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    (void)tc_call(0x8c029308u, &a);
    if ((s32)rd32(sp + 0x28u) > 0 && (s32)rd32(sp + 0x28u) >= (s32)rd32(sp + 0x1cu)) {
        r11 = r8;
    } else {
        r11 = 0u;
    }

    /* LAB_8c03011e */
    f3 = rdf32(0x8c030298u);
    p = rd32(sp + 0x18u) + sp + 0xa8u;
    f2 = rdf32(p);
    f2 = f2 + f3;
    wrf32(p, f2);
    if (rd32(0x8c0a72d4u) != 620u * i + 0x8c0d5904u) {
        goto L_030232;
    }

    /* LAB_8c030144 */
    r4 = 21845u;
    r10 = rd32(r13);
    wr32(sp + 0x18u, rd32(r13 + 4u));
    r12 = rd32(sp + 0x30u) + sp + 0xa8u;
    f2 = rdf32(r12);
    r3 = (u32)sh4_ftrc(f2);
    wr32(r13, r3 + 0x3cu);
    r0 = rd32(sp + 0x30u) + sp + 0x98u;
    wr32(sp + 0xcu, r0);
    f2 = rdf32(r0);
    r2 = (u32)sh4_ftrc(f2) + 0x6eu;
    wr32(r13 + 4u, r2);
    /* call 8c028e94(r4=0x5555) */
    zero_args(&a);
    a.r[0] = r4;
    (void)tc_call(0x8c028e94u, &a);
    sp -= 4u;
    wr32(sp, 5000u);
    /* call 8c0299a4(r4=[r13], r5=[r13+4], r6=100, r7=90; s0=5000) */
    zero_args(&a);
    a.r[0] = rd32(r13);
    a.r[1] = rd32(r13 + 4u);
    a.r[2] = 100u;
    a.r[3] = 90u;
    a.s[0] = 5000u;
    (void)tc_call(0x8c0299a4u, &a);
    f3 = rdf32(r12);
    r6 = 100u;
    r7 = 90u;
    r3 = (u32)sh4_ftrc(f3);
    wr32(r13, r3 - 0x32u);
    f3 = rdf32(rd32(sp + 0x10u));
    r2 = 5000u;
    r3 = (u32)sh4_ftrc(f3);
    wr32(r13 + 4u, r3 + 0x14u);
    sp -= 4u;
    wr32(sp, r2);
    /* call 8c0299a4(r4=[r13], r5=[r13+4], r6=100, r7=90; s0=5000) */
    zero_args(&a);
    a.r[0] = rd32(r13);
    a.r[1] = rd32(r13 + 4u);
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = 5000u;
    (void)tc_call(0x8c0299a4u, &a);
    sp += 8u;
    r12 = rd32(r13 + 8u);
    if (r12 == 0u) {
        goto L_03035e;
    }
    goto L_0301b8;

L_0301b8:
    /* LAB_8c0301b8 */
    zero_args(&a);
    a.r[0] = r12 + 0x24u;
    a.fr[0] = 0.0f;
    (void)tc_call(0x8c028528u, &a);
    zero_args(&a);
    a.r[0] = r12 + 0x24u;
    a.r[1] = 10000u;
    a.r[2] = 32767u;
    a.r[3] = 0u;
    a.fr[0] = rdf32(0x8c0302b0u);
    (void)tc_call(0x8c061180u, &a);
    f3 = 1.0f;
    f3 = f3 + f3;
    wrf32(r12 + 0x24u, f3);
    zero_args(&a);
    a.r[0] = r12;
    a.r[1] = rd32(0x8c0a76c4u);
    (void)tc_call(0x8c05078cu, &a);
    zero_args(&a);
    a.r[0] = r12;
    a.r[1] = rd32(r13 + 0x5cu) + 8u;
    (void)tc_call(0x8c028f6au, &a);
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, 0xff11429eu);
    r6 = 0u;
    r5 = r6;
    r3 = rd32(r13 + 4u) + 0x37u;
    f7 = rdf32(0x8c0302c8u);
    r4 = rd32(sp + 0x48u);
    f3 = (f32)(s32)r3;
    r3 = rd32(r13) + 0x28u;
    f2 = (f32)(s32)r3;
    /* call 8c02872c(r4=rd32(r4), r5=0, r6=0, r7=-6400; s0=0xff11429e, s1=r8; fr4..fr7) */
    zero_args(&a);
    a.r[0] = rd32(r4);
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0xffffe700u;
    a.fr[0] = rdf32(0x8c0302ccu);
    a.fr[1] = f2;
    a.fr[2] = f3;
    a.fr[3] = f7;
    a.s[0] = 0xff11429eu;
    a.s[1] = r8;
    (void)tc_call(0x8c02872cu, &a);
    sp += 8u;
    r4 = 10922u;
    wr32(r13, r10);
    wr32(r13 + 4u, rd32(sp + 0x18u));
    zero_args(&a);
    a.r[0] = r4;
    (void)tc_call(0x8c028e94u, &a);
    goto L_030232;

L_030232:
    /* LAB_8c030232 */
    r2 = rd32(sp + 0x28u);
    sp -= 4u;
    wr32(sp, r2);
    r3 = 0x8c09f960u;
    sp -= 4u;
    wr32(sp, r3);
    /* call 8c06829c(r4=sp+128; s0=0x8c09f960, s1=old [sp+0x28]) */
    zero_args(&a);
    a.r[0] = sp + 128u;
    a.s[0] = 0x8c09f960u;
    a.s[1] = r2;
    (void)tc_call(0x8c06829cu, &a);
    sp -= 4u;
    wr32(sp, r8);
    sp -= 4u;
    wr32(sp, 0xff11429eu);
    r6 = 0u;
    r5 = 0u;
    r12 = rd32(sp + 0x3cu);
    r2 = 168u + sp;
    r1 = rd32(sp + 0x3cu) + r2;
    f6 = rdf32(r1);
    r1 = 184u + sp;
    r4 = 136u + sp;
    r12 = r12 + r1;
    f7 = rdf32(0x8c0302c8u);
    f5 = rdf32(r12);
    /* call 8c02872c(r4, r5=0, r6=0, r7=-6400; s0=0xff11429e, s1=r8; fr4=1.0, fr5..fr7) */
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0xffffe700u;
    a.fr[0] = 1.0f;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.s[0] = 0xff11429eu;
    a.s[1] = r8;
    (void)tc_call(0x8c02872cu, &a);
    sp += 0x10u;
    f2 = rdf32(r12);
    f3 = rdf32(0x8c0302dcu);
    f2 = f2 + f3;
    wrf32(r12, f2);
    if (r11 == 0u) {
        goto L_next;
    }

    /* LAB_8c0302e4 */
    r2 = 4000u;
    r7 = 100u;
    r3 = 156u;
    r6 = r7;
    sp -= 4u;
    wr32(sp, r2);
    r5 = rd32(sp + 0x38u);
    r3 = r3 + sp;
    r1 = 172u;
    r5 = r5 + r3;
    r4 = rd32(sp + 0x38u);
    f2 = rdf32(r5);
    r1 = r1 + sp;
    r4 = r4 + r1;
    f2 = rdf32(r4);
    r5 = (u32)sh4_ftrc(rdf32(r5));
    r4 = (u32)sh4_ftrc(f2);
    r5 = r5 + 100u;
    /* call 8c0299a4(r4, r5, r6=100, r7=100; s0=4000) */
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = 4000u;
    (void)tc_call(0x8c0299a4u, &a);
    sp += 4u;
    r2 = 0x8c0a76c4u;
    r4 = 0x8c0cdc1cu;
    r5 = rd32(r2);
    r3 = r5;
    r5 = r5 << 2;
    r5 = r5 + r3;
    r5 = r5 << 2;
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    (void)tc_call(0x8c062ca0u, &a);
    r4 = 0x8c0cdc40u;
    r5 = 4000u;
    r7 = 0u;
    r6 = r7;
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = rdf32(0x8c03038cu);
    (void)tc_call(0x8c061180u, &a);
    r4 = 0x8c0cdc1cu;
    r5 = 0u;
    zero_args(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    (void)tc_call(0x8c028f6au, &a);

L_next:
    /* LAB_8c03033a */
    wr32(sp + 0x08u, rd32(sp + 0x08u) + 1u);
    wr32(sp + 0x34u, rd32(sp + 0x34u) + 4u);
    wr32(sp + 0x2cu, rd32(sp + 0x2cu) + 4u);
    wr32(sp + 0x30u, rd32(sp + 0x30u) + 4u);
    if ((s32)rd32(sp + 0x08u) < 4) {
        goto L_loop;
    }

L_03035e:
    /* epilogue: sp += 0xb8, pops (restores caller registers, no memory writes) */
    sp += 0xb8u;
    return;
}
