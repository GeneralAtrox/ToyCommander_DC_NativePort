#include "tc_rt.h"

/* Stack arguments of a call: the caller's frame words at @(0,r15)..@(28,r15). */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c052c78(s32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r15 = 0x8cffe000u;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 a;
    u32 r1;
    u32 r2;
    u32 target;
    s32 r3;
    u32 local70;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 c1;
    f32 c2;
    TcArgs args = {0};

    /* mov.l r12,@-r15; mov.l r11,@-r15; mov.l r10,@-r15; sts.l PR,@-r15 (entry values not in the interface) */
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    r15 -= 4u;
    wr32(r15, 0u);
    /* add #-0x60,r15 */
    r15 -= 0x60u;

    wrf32(r15 + 0xcu, param_fr4);
    wrf32(r15 + 0x10u, param_fr5);

    r12 = rd32(0x8c052d80u);
    r11 = param_r6;
    a = rd32(r12);
    r3 = (s32)rd32(a);
    if ((r3 > 0 || rd32(a + 8u) != 0xffffffffu) && r11 != 0u && rd8(r11) != 0u) {
        /* cb2: fsca of -param_r4 */
        r1 = 0u - (u32)param_r4;
        r10 = rd32(0x8c052d84u);
        r2 = rd32(0x8c052d88u);
        sh4_fsca(r1, &fr0, &fr1);
        fr3 = rdf32(r10);
        wrf32(r15 + 0x18u, fr3);
        wr32(r2, 1u);
        wr32(r15 + 0x1cu, r1);
        wrf32(r15 + 0x5cu, fr0);
        wrf32(r15 + 0x58u, fr1);

        r2 = rd32(r12);
        fr5 = rdf32(r15 + 0x58u);
        fr7 = rdf32(r2 + 0x24u);
        fr4 = rdf32(r15 + 0x5cu);
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
        wrf32(r15 + 0x50u, fr5);
        wrf32(r15 + 0x54u, fr4);

        r2 = rd32(r12);
        fr5 = rdf32(r15 + 0x58u);
        fr7 = rdf32(r2 + 0x20u);
        fr4 = rdf32(r15 + 0x5cu);
        fr5 = fr5 * fr7;
        fr4 = fr4 * fr7;
        wrf32(r15 + 0x48u, fr5);
        wrf32(r15 + 0x4cu, fr4);

        wrf32(r10, param_fr6);

        c1 = rdf32(0x8c052d8cu);
        fr3 = rdf32(r15 + 0xcu);
        if (fr3 == c1 || rdf32(r15 + 0x10u) == c1 || param_r5 != 0) {
            /* d2a: call 0x8c052ec4 */
            args.r[0] = r15 + 0x28u;
            args.r[1] = (u32)param_r4;
            args.r[2] = (u32)param_r5;
            args.r[3] = r11;
            args.fr[0] = rdf32(r15 + 0xcu);
            args.fr[1] = rdf32(r15 + 0x10u);
            fill_stack_args(&args, r15);
            (void)tc_call(0x8c052ec4u, &args);

            fr3 = rdf32(r15 + 0x28u);
            wrf32(r15 + 0xcu, fr3);
            fr3 = rdf32(r15 + 0x2cu);
            wrf32(r15 + 0x10u, fr3);
        }

        /* d50: two calls to 0x8c068140 */
        target = rd32(0x8c052d9cu);
        c2 = rdf32(0x8c052d90u);
        fr3 = c2;
        fr4 = rdf32(r15 + 0xcu);
        fr4 = fr4 + fr3;
        args.fr[0] = fr4;
        fill_stack_args(&args, r15);
        fr0 = tc_callf(target, &args);
        wrf32(r15 + 4u, fr0);

        fr3 = c2;
        fr4 = rdf32(r15 + 0x10u);
        fr4 = fr4 + fr3;
        args.fr[0] = fr4;
        fill_stack_args(&args, r15);
        fr0 = tc_callf(target, &args);
        wrf32(r15 + 8u, fr0);

        /* e38: loop while the byte at r11 is non-zero */
        while (rd8(r11) != 0u) {
            /* da4: r11 = fn_8c052ac2(r11, frame) */
            args.r[0] = r11;
            args.r[1] = r15;
            fill_stack_args(&args, r15);
            r11 = tc_call(0x8c052ac2u, &args);

            local70 = rd32(r15);
            if ((s32)local70 > 0x20) {
                /* db4: call 0x8c0525ee */
                args.r[0] = 0u;
                args.r[1] = local70;
                args.r[2] = r15 + 0x14u;
                args.r[3] = 0u;
                fill_stack_args(&args, r15);
                (void)tc_call(0x8c0525eeu, &args);

                fr5 = rdf32(r15 + 0x58u);
                fr6 = rdf32(r15 + 0x14u);
                fr4 = rdf32(r15 + 0x5cu);
                fr5 = fr5 * fr6;
                fr4 = fr4 * fr6;
                wrf32(r15 + 0x20u, fr5);
                wrf32(r15 + 0x24u, fr4);

                fr5 = rdf32(r15 + 8u);
                fr4 = rdf32(r15 + 4u);
                args.r[0] = rd32(r15);
                args.r[1] = r15 + 0x58u;
                args.fr[0] = fr4;
                args.fr[1] = fr5;
                fill_stack_args(&args, r15);
                (void)tc_call(0x8c052864u, &args);

                fr3 = rdf32(r15 + 0x20u);
                fr2 = rdf32(r15 + 4u);
                fr2 = fr2 + fr3;
                wrf32(r15 + 4u, fr2);
                fr3 = rdf32(r15 + 0x24u);
            } else {
                /* e00 */
                fr3 = rdf32(r15 + 0x50u);
                fr2 = rdf32(r15 + 4u);
                fr2 = fr2 + fr3;
                wrf32(r15 + 4u, fr2);
                fr3 = rdf32(r15 + 0x54u);
            }

            /* e12 */
            fr1 = rdf32(r15 + 8u);
            fr1 = fr1 + fr3;
            wrf32(r15 + 8u, fr1);
            fr3 = rdf32(r15 + 0x48u);
            fr2 = rdf32(r15 + 4u);
            fr2 = fr2 + fr3;
            wrf32(r15 + 4u, fr2);
            fr3 = rdf32(r15 + 0x4cu);
            fr1 = rdf32(r15 + 8u);
            fr1 = fr1 + fr3;
            wrf32(r15 + 8u, fr1);
        }

        /* e3e */
        r3 = (s32)rd32(0x8c053074u);
        r2 = rd32(0x8c053078u);
        fr3 = rdf32(r15 + 0x18u);
        wrf32(r10, fr3);
        wr32((u32)r3, 0u);
        wr32(r2, 0u);
    }
}
