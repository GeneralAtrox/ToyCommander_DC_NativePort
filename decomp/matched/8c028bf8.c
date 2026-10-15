#include "tc_rt.h"

/* Builds the argument block for a call made with r15 = sp: s[i] is the word at @(4i,r15). */
static void set_args(TcArgs *args, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c028bf8(s32 param_r4)
{
    /* r15 after the prologue: 0x8cffe000 - 0x18 (pushed registers) - 0x34 (locals). */
    u32 frame = 0x8cffe000u - 0x4cu;
    u32 r4 = (u32)param_r4;
    u32 r13 = 0x8c0d5904u + 620u * r4;
    u32 r7 = rd32(rd32(r13 + 132u) + 268u);
    u32 r5 = 0u;
    u32 r6 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = frame + 0x14u;
    u32 r12 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 sel = 0u;
    u32 v = 0u;

    if (r13 == 0u) {
        return;
    }
    if ((rd32(r13) & 0xbu) == 0u) {
        return;
    }

    r5 = rd32(0x8c0c7dd4u + 4u * rd32(0x8c0a6048u + 40u * r4));
    r10 = 0u;
    r3 = rd32(0x8c0a5ac4u);

    if (r3 == 0u) {
        /* LAB_8c028d50 */
        f32 fr3;
        f32 fr4;
        f32 fr5;
        f32 fr6;
        f32 fr7;

        if (rd32(r13 + 280u) == 0u) {
            return;
        }
        if (rd32(r13 + 284u) != 0u) {
            r12 = rd32(r13 + 284u);
        } else {
            r12 = rd32(0x8c0a76c4u);
        }
        r3 = rd32(r13 + 280u);
        r12 = r12 - r3;

        /* call 0x8c0163a4 with r4 = r12, r5 = sp, r6 = sp+4, r7 = sp+8 */
        r4 = r12;
        r5 = frame;
        r6 = frame + 4u;
        r7 = frame + 8u;
        {
            TcArgs args = {0};
            set_args(&args, frame, r4, r5, r6, r7);
            tc_call(0x8c0163a4u, &args);
        }

        /* push three words and the format pointer, then call 0x8c06829c */
        wr32(frame - 4u, rd32(frame + 8u));
        r3 = rd32(frame + 4u);
        wr32(frame - 8u, r3);
        r2 = rd32(frame);
        wr32(frame - 12u, r2);
        wr32(frame - 16u, 0x8c09f964u);
        {
            TcArgs args = {0};
            set_args(&args, frame - 16u, r11, r5, r6, r7);
            tc_call(0x8c06829cu, &args);
        }

        r4 = 0x8c0a60f4u;
        r3 = rd32(r4);
        if (r3 == 0u) {
            v = rd32(0x8c0a5e5cu);
            if (rd32(0x8c0c9078u + 80u * v) != 0u &&
                r12 > rd32(0x8c0c9078u + 80u * v)) {
                wr32(r4, 1u);
                {
                    TcArgs args = {0};
                    set_args(&args, frame, 5u, r5, r6, r7);
                    tc_call(0x8c03119eu, &args);
                }
            }
        }

        /* LAB_8c028e12: call 0x8c02872c */
        fr3 = rdf32(0x8c028e80u);
        fr4 = rdf32(0x8c028e88u);
        fr6 = rdf32(r13 + 0x78u);
        fr5 = rdf32(0x8c028e8cu);
        fr7 = rdf32(0x8c0a77a0u);
        fr5 = rdf32(r13 + 0x7cu) + fr5;
        fr6 = fr6 + fr4;
        fr7 = fr7 + fr3;
        {
            TcArgs args = {0};
            f32 fr4_arg = rdf32(0x8c028e90u);

            wr32(frame - 4u, r10);
            wr32(frame - 8u, 0xff11429eu);
            set_args(&args, frame - 8u, r11, 0u, 0u, 0xffffe700u);
            args.fr[0] = fr4_arg;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            args.fr[3] = fr7;
            tc_call(0x8c02872cu, &args);
        }
        return;
    }

    /* LAB_8c028c52 */
    r6 = 0xffffffffu;
    sel = rd32(0x8c0a5acc);
    r4 = r10;
    if (sel == 0u) {
        r12 = r5;
    } else if (sel == 1u) {
        r12 = r5;
        r5 = rd32(0x8c0a5ad4u);
        if (rd32(r7 + 292u) == r5) {
            r4 = 1u;
        } else {
            r4 = 2u;
            if (r5 != 8u) {
                r6 = rd32(0x8c0a40acu + 4u * r5);
            }
        }
    } else if (sel == 2u) {
        r4 = 3u;
        r12 = r5;
    }

    /* LAB_8c028cc0 */
    r9 = 0x8c0d0c98u + 4u * r4;
    r2 = rd32(r9);
    if (r2 != 0u && (r4 != 1u || (rd32(0x8c0a76c4u) & 0x100u) != 0u)) {
        /* LAB_8c028ce0: call 0x8c029308 */
        f32 fr1;
        f32 fr2;
        f32 fr3;
        f32 fr4;
        f32 fr5;
        f32 fr6;
        f32 fr7;
        f32 fr8;

        fr8 = rdf32(0x8c028d7cu);
        fr3 = rdf32(r13 + 0x78u);
        wrf32(frame + 12u, fr3);
        fr2 = rdf32(0x8c028d80u);
        fr7 = fr3;
        fr3 = rdf32(r13 + 0x7cu);
        fr7 = fr7 + fr2;
        wrf32(frame + 16u, fr3);
        fr1 = rdf32(0x8c028d84u);
        fr5 = rdf32(frame + 12u);
        fr6 = fr3;
        fr6 = fr6 + fr1;
        fr3 = rdf32(0x8c028d88u);
        fr4 = rdf32(frame + 16u);
        fr4 = fr4 + fr3;
        r5 = rd32(r9);
        r7 = 0u;
        {
            TcArgs args = {0};
            set_args(&args, frame, 0x8c0cd33cu, r5, r6, r7);
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            args.fr[3] = fr7;
            args.fr[4] = fr8;
            tc_call(0x8c029308u, &args);
        }
    }

    /* LAB_8c028d1a: call 0x8c06829c, then 0x8c02872c */
    wr32(frame - 4u, r12);
    wr32(frame - 8u, 0x8c09f960u);
    {
        TcArgs args = {0};
        set_args(&args, frame - 8u, r11, r5, r6, r7);
        tc_call(0x8c06829cu, &args);
    }
    wr32(frame - 12u, r10);
    wr32(frame - 16u, 0xff11429eu);
    r5 = 0u;
    r6 = 0u;
    r7 = 0xffffe700u;
    {
        TcArgs args = {0};
        f32 fr3 = rdf32(0x8c028d9cu);
        f32 fr4 = rdf32(0x8c028da0u);
        f32 fr5 = rdf32(r13 + 0x7cu);
        f32 fr6 = rdf32(r13 + 0x78u);
        f32 fr7 = rdf32(0x8c028d7cu);

        fr5 = fr5 + fr3;
        set_args(&args, frame - 16u, r11, r5, r6, r7);
        args.fr[0] = fr4;
        args.fr[1] = fr5;
        args.fr[2] = fr6;
        args.fr[3] = fr7;
        tc_call(0x8c02872cu, &args);
    }
}
