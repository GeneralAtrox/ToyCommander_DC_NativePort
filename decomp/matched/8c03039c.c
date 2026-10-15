#include "tc_rt.h"

void fn_8c03039c(void)
{
    u32 sp;
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr3;
    s32 fpul;

    /* mov.l r13,@-r15; sts.l PR,@-r15; mov.w 0x8c0304b2,r0 (= 0xfffffea8); add r0,r15 */
    sp = 0x8cffe000u;
    sp -= 4u;
    wr32(sp, sh4_r(13));
    sp -= 4u;
    r0 = 0xfffffea8u;
    sp += r0;

    /* jsr 8c028f9a (r4, r5, r6, fr4; r14 is runtime state) */
    r4 = 0xffb9bcdcu;
    r5 = 0xff1031c9u;
    r6 = 0xff04192eu;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = rdf32(0x8c0304d4u);
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c028f9au, &a);
    }

    /* jsr 8c067c64 with r0 = 1000, r1 = [8c0a76c4] - [8c0a5b50] */
    r1 = rd32(0x8c0a76c4u);
    r3 = rd32(0x8c0a5b50u);
    r0 = 1000u;
    r1 -= r3;
    {
        TcArgs a = {0};
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        r0 = tc_call(0x8c067c64u, &a);
    }
    r4 = 5u - r0;

    /* mov.l r4,@-r15; mov.l r1,@-r15 (r1 = 0x8c09f960); jsr 8c06829c with r4 = 336 + r15 */
    sp -= 4u;
    wr32(sp, r4);
    r1 = 0x8c09f960u;
    r4 = 336u;
    sp -= 4u;
    wr32(sp, r1);
    r4 += sp;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.s[0] = rd32(sp);
        (void)tc_call(0x8c06829cu, &a);
    }

    /* push 0 and 0xff11429e; jsr 8c02872c with r4 = 344 + r15, fr4..fr7 from the literal pool */
    sp -= 4u;
    wr32(sp, 0u);
    r3 = 0xff11429eu;
    sp -= 4u;
    wr32(sp, r3);
    r4 = 344u;
    r4 += sp;
    {
        TcArgs a = {0};
        a.r[0] = r4;
        a.r[1] = 0u;
        a.r[2] = 1u;
        a.r[3] = 0xffffe700u;
        a.fr[0] = rdf32(0x8c030500u);
        a.fr[1] = rdf32(0x8c0304fcu);
        a.fr[2] = rdf32(0x8c0304f8u);
        a.fr[3] = rdf32(0x8c0304f4u);
        a.s[0] = rd32(sp);
        a.s[1] = rd32(sp + 4u);
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c02872cu, &a);
    }

    /* mov.l @r13,r3 (global 8c0a5ae0); tst r3,r3; bt/s 8c0304a8; add #0x10,r15 (delay slot) */
    r3 = rd32(0x8c0a5ae0u);
    sp += 0x10u;
    if (r3 != 0u) {
        /* jsr 8c0286e8 */
        {
            TcArgs a = {0};
            (void)tc_call(0x8c0286e8u, &a);
        }

        /* jsr 8c0624b6 with r4 = 280 + r15, r5 = r6 = r7 = 0 */
        r4 = 280u;
        r4 += sp;
        {
            TcArgs a = {0};
            a.r[0] = r4;
            (void)tc_call(0x8c0624b6u, &a);
        }

        /* jsr 8c028528 with r4 = 316 + r15, fr4 = 0.0 */
        r4 = 316u;
        r4 += sp;
        {
            TcArgs a = {0};
            a.r[0] = r4;
            a.fr[0] = 0.0f;
            (void)tc_call(0x8c028528u, &a);
        }

        /* fr3 = [8c030518] stored at r15 + 324; jsr 8c028528 with r4 = 268 + r15, fr4 = 1.0 */
        fr3 = rdf32(0x8c030518u);
        wrf32(324u + sp, fr3);
        r4 = 268u;
        r4 += sp;
        {
            TcArgs a = {0};
            a.r[0] = r4;
            a.fr[0] = 1.0f;
            (void)tc_call(0x8c028528u, &a);
        }

        /* jsr 8c028660 with r4 = 12 + r15, r5 = 280 + r15, r6 = 0x80000004, r7 = 268 + r15 */
        r4 = sp;
        r4 += 12u;
        r5 = 280u;
        r5 += sp;
        r6 = 0x80000004u;
        r7 = 268u;
        r7 += sp;
        {
            TcArgs a = {0};
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = rdf32(0x8c030520u);
            a.fr[1] = rdf32(0x8c03051cu);
            a.fr[2] = 1.0f;
            a.fr[3] = 1.0f;
            (void)tc_call(0x8c028660u, &a);
        }

        /* jsr 8c053f18 with r4 = 12 + r15 */
        r4 = sp;
        r4 += 12u;
        {
            TcArgs a = {0};
            a.r[0] = r4;
            (void)tc_call(0x8c053f18u, &a);
        }

        /* push 4000; ftrc of [8c0fc434] -> r7, ftrc of [8c0fc430] -> r6; jsr 8c0299a4 with r4 = r5 = 0 */
        sp -= 4u;
        wr32(sp, 4000u);
        fr3 = rdf32(0x8c0fc434u);
        fpul = sh4_ftrc(fr3);
        r7 = (u32)fpul;
        fr3 = rdf32(0x8c0fc430u);
        fpul = sh4_ftrc(fr3);
        r6 = (u32)fpul;
        r5 = 0u;
        {
            TcArgs a = {0};
            a.r[0] = r5;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.s[0] = rd32(sp);
            (void)tc_call(0x8c0299a4u, &a);
        }

        /* add #4,r15; jsr 8c028528 with r4 = r15, fr4 = 0.0 */
        sp += 4u;
        {
            TcArgs a = {0};
            a.r[0] = sp;
            a.fr[0] = 0.0f;
            (void)tc_call(0x8c028528u, &a);
        }

        /* jsr 8c061180 with r4 = r15, r5 = 0, r6 = 32767, r7 = 0, fr4 = [8c030518] */
        {
            TcArgs a = {0};
            a.r[0] = sp;
            a.r[1] = 0u;
            a.r[2] = 32767u;
            a.r[3] = 0u;
            a.fr[0] = rdf32(0x8c030518u);
            (void)tc_call(0x8c061180u, &a);
        }

        /* jsr 8c05078c with r4 = [8c0a5ae0], r5 = [8c0a76c4] */
        {
            TcArgs a = {0};
            a.r[1] = rd32(0x8c0a76c4u);
            a.r[0] = rd32(0x8c0a5ae0u);
            (void)tc_call(0x8c05078cu, &a);
        }

        /* jsr 8c028f6a with r4 = [8c0a5ae0], r5 = [8c0cdd18] + 8 */
        {
            TcArgs a = {0};
            a.r[1] = rd32(0x8c0cdd18u) + 8u;
            a.r[0] = rd32(0x8c0a5ae0u);
            sh4_set_r(14, sh4_r(14));
            (void)tc_call(0x8c028f6au, &a);
        }
    }

    /* LAB_8c0304a8: mov.w 0x8c0304ba,r1 (= 344); add r1,r15; lds.l @r15+,PR; rts; mov.l @r15+,r13 */
    sp += 0x158u;
}
