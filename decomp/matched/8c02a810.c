#include "tc_rt.h"

void fn_8c02a810(s32 param_2)
{
    u32 sp = 0x8cffe000u;
    u32 r12;
    u32 r13;
    f32 fr3;
    TcArgs a = {0};

    /* 8c02a810..8c02a81e: save r13..r8 and PR, r15 -= 4 */
    sp -= 4u;
    wr32(sp, sh4_r(13));
    sp -= 4u;
    wr32(sp, sh4_r(12));
    sp -= 4u;
    wr32(sp, sh4_r(11));
    sp -= 4u;
    wr32(sp, sh4_r(10));
    sp -= 4u;
    wr32(sp, sh4_r(9));
    sp -= 4u;
    wr32(sp, sh4_r(8));
    sp -= 4u;
    wr32(sp, 0u); /* sts.l PR,@-r15: PR is not readable from C */
    sp -= 4u;
    wr32(sp, (u32)param_2); /* 8c02a820: mov.l r4,@r15 */

    /* 8c02a822: jsr 0x8c028e94 (r4 = 0x5555) */
    a.r[0] = 0x5555u;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    tc_call(0x8c028e94u, &a);

    /* 8c02a82a..8c02a834: push 4000, bsr 0x8c0299a4 */
    sp -= 4u;
    wr32(sp, 4000u);
    a.r[0] = 0u;
    a.r[1] = 370u;
    a.r[2] = 640u;
    a.r[3] = 0x5au;
    a.s[0] = rd32(sp);
    tc_call(0x8c0299a4u, &a);
    sp += 4u;

    /* 8c02a838..8c02a840 */
    r12 = 0x8c0cabc0u;
    r13 = rd32(r12 + 0xcu);
    if (r13 != 0u) {
        /* 8c02a846: jsr 0x8c028528 (r4 = r13 + 0x24, fr4 = 0) */
        a.r[0] = r13 + 0x24u;
        a.r[1] = 0u;
        a.r[2] = 0u;
        a.r[3] = 0u;
        a.fr[0] = 0.0f;
        tc_call(0x8c028528u, &a);

        /* 8c02a850..8c02a85c */
        fr3 = rdf32(0x8c02a944u);
        wrf32(r13 + 0x24u, fr3);

        /* 8c02a864..8c02a866: jsr 0x8c061180 */
        a.r[0] = r13 + 0x24u;
        a.r[1] = 10000u;
        a.r[2] = 32767u;
        a.r[3] = 0u;
        a.fr[0] = rdf32(0x8c02a948u);
        tc_call(0x8c061180u, &a);

        /* 8c02a870..8c02a872 */
        fr3 = rdf32(0x8c02a950u);
        wrf32(r13 + 0x24u, fr3);

        /* 8c02a874..8c02a878 */
        if (rd32(0x8c0a5b64u) == 0u) {
            /* 8c02a87a..8c02a88e */
            a.r[0] = r13;
            a.r[1] = rd32(0x8c0a76c4u);
            a.r[2] = 0u;
            a.r[3] = 0u;
            tc_call(0x8c05078cu, &a);

            a.r[0] = r13;
            a.r[1] = rd32(r12 + 0x994u) + 8u;
            a.r[2] = 0u;
            a.r[3] = 0u;
            tc_call(0x8c028f6au, &a);
        }

        /* 8c02a890..8c02a896 */
        r13 = rd32(r12 + 0x8u);
        if (r13 != 0u) {
            /* 8c02a89a: jsr 0x8c028528 (r4 = r13 + 0x24, fr4 = 0) */
            a.r[0] = r13 + 0x24u;
            a.r[1] = 0u;
            a.r[2] = 0u;
            a.r[3] = 0u;
            a.fr[0] = 0.0f;
            tc_call(0x8c028528u, &a);

            /* 8c02a8a4..8c02a8ae: fr3 = 1.0 + 1.0 */
            fr3 = 1.0f;
            fr3 = fr3 + fr3;
            wrf32(r13 + 0x24u, fr3);

            /* 8c02a8b0..8c02a8b4: jsr 0x8c05078c */
            a.r[0] = r13;
            a.r[1] = rd32(0x8c0a76c4u);
            a.r[2] = 0u;
            a.r[3] = 0u;
            tc_call(0x8c05078cu, &a);

            /* 8c02a8b6..8c02a8c0: jsr 0x8c028f6a */
            a.r[0] = r13;
            a.r[1] = rd32(r12 + 0x5cu) + 8u;
            a.r[2] = 0u;
            a.r[3] = 0u;
            tc_call(0x8c028f6au, &a);

            /* 8c02a8c2..8c02a8cc */
            r13 = 1u;
            r12 = 0xff11429eu;
            if ((s32)rd32(sp) != 0) {
                /* 8c02a8d2: first 0x8c02872c call */
                sp -= 4u;
                wr32(sp, r13);
                sp -= 4u;
                wr32(sp, r12);
                a.r[0] = rd32(0x8c0d35dcu + 0x728u);
                a.r[1] = 0u;
                a.r[2] = 4u;
                a.r[3] = 0xffffe700u;
                a.fr[0] = rdf32(0x8c02a978u);
                a.fr[1] = rdf32(0x8c02a974u);
                a.fr[2] = rdf32(0x8c02a970u);
                a.fr[3] = rdf32(0x8c02a96cu);
                a.s[0] = rd32(sp);
                a.s[1] = rd32(sp + 4u);
                tc_call(0x8c02872cu, &a);
                sp += 8u;

                /* 8c02a8f4..8c02a8f8 */
                if (rd32(0x8c0a5b64u) != 0u) {
                    return;
                }

                /* 8c02a8fc..8c02a91e: second 0x8c02872c call */
                sp -= 4u;
                wr32(sp, r13);
                sp -= 4u;
                wr32(sp, r12);
                a.r[0] = rd32(0x8c0d35dcu + 0x72cu);
                a.r[1] = 0u;
                a.r[2] = 0u;
                a.r[3] = 0xffffe700u;
                a.fr[0] = rdf32(0x8c02a978u);
                a.fr[1] = rdf32(0x8c02a980u);
                a.fr[2] = rdf32(0x8c02a970u);
                a.fr[3] = rdf32(0x8c02a96cu);
                a.s[0] = rd32(sp);
                a.s[1] = rd32(sp + 4u);
                tc_call(0x8c02872cu, &a);
                return;
            }

            /* 8c02a984..8c02a988 */
            if (rd32(0x8c0a5b64u) != 0u) {
                /* 8c02a9d2: single 0x8c02872c call */
                sp -= 4u;
                wr32(sp, r13);
                sp -= 4u;
                wr32(sp, r12);
                a.r[0] = rd32(0x8c0d35dcu + 0x10u);
                a.r[1] = 0u;
                a.r[2] = 4u;
                a.r[3] = 0xffffe700u;
                a.fr[0] = rdf32(0x8c02aa14u);
                a.fr[1] = rdf32(0x8c02aa10u);
                a.fr[2] = rdf32(0x8c02aa0cu);
                a.fr[3] = rdf32(0x8c02aa08u);
                a.s[0] = rd32(sp);
                a.s[1] = rd32(sp + 4u);
                tc_call(0x8c02872cu, &a);
                return;
            }

            /* 8c02a98a..8c02a9ce: two 0x8c02872c calls */
            sp -= 4u;
            wr32(sp, r13);
            sp -= 4u;
            wr32(sp, r12);
            a.r[0] = rd32(0x8c0d35dcu + 0x48u);
            a.r[1] = 0u;
            a.r[2] = 4u;
            a.r[3] = 0xffffe700u;
            a.fr[0] = rdf32(0x8c02aa14u);
            a.fr[1] = rdf32(0x8c02aa10u);
            a.fr[2] = rdf32(0x8c02aa0cu);
            a.fr[3] = rdf32(0x8c02aa08u);
            a.s[0] = rd32(sp);
            a.s[1] = rd32(sp + 4u);
            tc_call(0x8c02872cu, &a);

            sp -= 4u;
            wr32(sp, r13);
            sp -= 4u;
            wr32(sp, r12);
            a.r[0] = rd32(0x8c0d35dcu + 0x1cu);
            a.r[1] = 0u;
            a.r[2] = 0u;
            a.r[3] = 0xffffe700u;
            a.fr[0] = rdf32(0x8c02aa14u);
            a.fr[1] = rdf32(0x8c02aa1cu);
            a.fr[2] = rdf32(0x8c02aa0cu);
            a.fr[3] = rdf32(0x8c02aa08u);
            a.s[0] = rd32(sp);
            a.s[1] = rd32(sp + 4u);
            tc_call(0x8c02872cu, &a);
        }
    }
}
