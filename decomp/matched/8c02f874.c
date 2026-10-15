#include "tc_rt.h"

/* Callee stack arguments: s[k] = the word at @(4k,r15) at the call. */
static void load_stack_args(TcArgs *a, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(sp + 4 * k);
    }
}

void fn_8c02f874(void)
{
    TcArgs a = {0};
    u32 sp = 0x8cffdfd4u; /* r15: entry 0x8cffe000 less the 0x2c-byte prologue frame */
    u32 i;                /* r13 */
    u32 p;                /* r12: pointer into the 0x4c-byte records at 0x8c0d0cac */
    u32 r4;
    u32 r8;
    u32 n;
    u32 t;
    f32 fr0 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;

    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.fr[0] = rdf32(0x8c02f964u);
    load_stack_args(&a, sp);
    tc_call(0x8c028f9au, &a);

    a.r[0] = 0xaaa9u;
    load_stack_args(&a, sp);
    tc_call(0x8c028e94u, &a);

    i = 0u;
    p = 0x8c0d0cacu;
    for (;;) {
        n = rd32(0x8c0a5b08u);
        if ((s32)i >= (s32)n) {
            break;
        }
        if (p != 0u) {
            if (rd32(0x8c0a5a78u) == i) {
                r8 = 0xffff6600u;
            } else {
                r8 = 0xffffe700u;
            }
            fr2 = rdf32(0x8c02f984u);
            fr0 = rdf32(0x8c02f988u);
            fr3 = (f32)(s32)i;
            r4 = 200u * i;
            fr2 = fr0 * fr3 + fr2;
            wrf32(sp + 4u, fr2);
            r4 = r4 + 140u;
            wr32(sp, i << 2);

            n = rd32(0x8c0a5b08u);
            if (n == 2u) {
                a.r[0] = r4;
                a.r[1] = 175u;
                a.r[2] = 100u;
                a.r[3] = 100u;
                sp -= 4u;
                wr32(sp, 4000u);
                load_stack_args(&a, sp);
                tc_call(0x8c0299a4u, &a);

                sp -= 4u;
                wr32(sp, 1u);
                sp -= 4u;
                wr32(sp, 0xff11429eu);
                fr7 = rdf32(0x8c02f994u);
                fr6 = rdf32(0x8c02f998u);
                fr5 = rdf32(sp + 16u);
                t = rd32(sp + 12u);
                a.r[0] = rd32(0x8c0a6180u + t);
                a.r[1] = 0u;
                a.r[2] = 1u;
                a.r[3] = r8;
                a.fr[0] = rdf32(0x8c02f9a0u);
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                load_stack_args(&a, sp);
                tc_call(0x8c02872cu, &a);
                sp += 12u;
            } else {
                t = rd32(0x8c0a5a64u);
                wr32(sp + 8u, t);
                if ((s32)i >= 2) {
                    r4 = i - 2u;
                    sp -= 4u;
                    wr32(sp, 4000u);
                    wr32(sp + 16u, r4);
                    r4 = (250u - 50u) * r4;
                    a.r[0] = r4 + 140u;
                    a.r[1] = 250u;
                    a.r[2] = 100u;
                    a.r[3] = 100u;
                    load_stack_args(&a, sp);
                    tc_call(0x8c0299a4u, &a);

                    sp -= 4u;
                    wr32(sp, 1u);
                    sp -= 4u;
                    wr32(sp, 0xff11429eu);
                    t = rd32(sp + 24u);
                    fr7 = rdf32(0x8c02fa98u);
                    fr6 = rdf32(0x8c02fa9cu);
                    fr5 = rdf32(0x8c02faa0u);
                    fr3 = (f32)(s32)t;
                    fr0 = rdf32(0x8c02faa4u);
                    fr5 = fr0 * fr3 + fr5;
                } else {
                    a.r[0] = r4;
                    a.r[1] = 100u;
                    a.r[2] = 100u;
                    a.r[3] = 100u;
                    sp -= 4u;
                    wr32(sp, 4000u);
                    load_stack_args(&a, sp);
                    tc_call(0x8c0299a4u, &a);

                    sp -= 4u;
                    wr32(sp, 1u);
                    sp -= 4u;
                    wr32(sp, 0xff11429eu);
                    fr7 = rdf32(0x8c02f994u);
                    fr6 = rdf32(0x8c02f9acu);
                    fr5 = rdf32(sp + 16u);
                }
                t = rd32(sp + 12u);
                a.r[0] = rd32(0x8c0a6180u + t);
                a.r[1] = 0u;
                a.r[2] = 1u;
                a.r[3] = r8;
                a.fr[0] = rdf32(0x8c02faacu);
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                load_stack_args(&a, sp);
                tc_call(0x8c02872cu, &a);

                sp += 12u;
                wr32(0x8c0a5a64u, rd32(sp + 8u));
            }

            a.r[0] = p + 0x24u;
            a.r[1] = 5000u;
            a.r[2] = 28767u;
            a.r[3] = 0u;
            a.fr[0] = rdf32(0x8c02fab8u);
            load_stack_args(&a, sp);
            tc_call(0x8c061180u, &a);

            if (rd32(0x8c0a5a78u) == i) {
                a.r[0] = p + 0x24u;
                a.r[1] = 5000u;
                a.r[2] = 28767u;
                a.r[3] = 0u;
                a.fr[0] = rdf32(0x8c02fab8u);
                load_stack_args(&a, sp);
                tc_call(0x8c061180u, &a);

                a.r[0] = p;
                a.r[1] = rd32(0x8c0a76c4u);
                load_stack_args(&a, sp);
                tc_call(0x8c05078cu, &a);

                a.r[0] = p;
                a.r[1] = rd32(0x8c0d0e24u) + 8u;
                load_stack_args(&a, sp);
                tc_call(0x8c028f6au, &a);
            } else {
                a.r[0] = p + 0x24u;
                a.r[1] = 0u;
                a.r[2] = 32767u;
                a.r[3] = 0u;
                a.fr[0] = rdf32(0x8c02fab8u);
                load_stack_args(&a, sp);
                tc_call(0x8c061180u, &a);

                a.r[0] = p;
                a.r[1] = 0u;
                load_stack_args(&a, sp);
                tc_call(0x8c028f6au, &a);
            }
        }
        p += 0x4cu;
        i += 1u;
    }
}
