#include "tc_rt.h"

void fn_8c02c998(void)
{
    u32 r15 = 0x8cffe000u;
    u32 r13;
    u32 r9;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 i;
    s32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr6;

    /* Prologue: mov.l r13..r9 and sts.l PR pushed at @-r15. The entry values are not visible
       through tc_rt.h, so the save slots are written as 0. */
    wr32(r15 - 0x04u, 0u);
    wr32(r15 - 0x08u, 0u);
    wr32(r15 - 0x0cu, 0u);
    wr32(r15 - 0x10u, 0u);
    wr32(r15 - 0x14u, 0u);
    wr32(r15 - 0x18u, 0u);
    r15 -= 0x48u;
    r13 = r15;

    {
        TcArgs a = {0};
        a.r[0] = 0xffb9bcdcu;
        a.r[1] = 0xff1031c9u;
        a.r[2] = 0xff04192eu;
        a.fr[0] = rdf32(0x8c02ca94u);
        (void)tc_call(0x8c028f9au, &a);
    }

    r2 = rd32(0x8c0df500u);
    if (r2 == 0u) {
        wr32(r13, rd32(0x8c0d35dcu + 0x2f4u));
        wr32(r13 + 0x4u, rd32(0x8c0d35dcu + 0x2f8u));
        {
            TcArgs a = {0};
            a.r[0] = 0x8c0a6028u;
            a.r[1] = 2u;
            a.r[2] = r13;
            a.r[3] = 2u;
            a.fr[0] = rdf32(0x8c02cab0u);
            a.fr[1] = rdf32(0x8c02caacu);
            a.fr[2] = rdf32(0x8c02caa8u);
            (void)tc_call(0x8c02c4c8u, &a);
        }

        r3 = rd32(0x8c0a6028u);
        r2 = rd32(0x8c0a6024u);
        if (r2 != r3) {
            wr32(0x8c0a6024u, rd32(0x8c0a6028u));
            {
                TcArgs a = {0};
                a.r[0] = rd32(0x8c0a6028u);
                (void)tc_call(0x8c04e8b2u, &a);
            }
            {
                TcArgs a = {0};
                (void)tc_call(0x8c04a8cau, &a);
            }
        }
    }

    r2 = rd32(0x8c0a6028u);
    r9 = rd32(0x8c0a602cu);
    if (r2 == 0u) {
        fpul = (s32)r9;
        fr2 = 1.0f;
        fr3 = (f32)fpul;
        fr3 = fr3 * fr2;
        fpul = sh4_ftrc(fr3);
        r4 = (u32)fpul;
    } else {
        r4 = r9;
    }
    {
        TcArgs a = {0};
        a.r[0] = r4;
        (void)tc_call(0x8c04a8b4u, &a);
    }

    r3 = rd32(0x8c0df500u);
    if (r3 == 0u) {
        for (i = 0u; i < 12u; i++) {
            wr32(r13 + 4u * i, rd32(0x8c0d38dcu + 4u * i));
        }
        fr6 = rdf32(0x8c02caa8u);
        r5 = 0xcu;
    } else {
        wr32(r13, rd32(0x8c0d38e8u));
        fr6 = rdf32(0x8c02cb2cu);
        r5 = 1u;
    }
    {
        TcArgs a = {0};
        a.r[0] = 0x8c0a601cu;
        a.r[1] = r5;
        a.r[2] = r13;
        a.r[3] = 0u;
        a.fr[0] = rdf32(0x8c02cb38u);
        a.fr[1] = rdf32(0x8c02cb34u);
        a.fr[2] = fr6;
        (void)tc_call(0x8c02c4c8u, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = 0x8c0a602cu;
        a.r[1] = 0x7fu;
        a.r[2] = 1u;
        a.fr[0] = rdf32(0x8c02cb44u);
        a.fr[1] = rdf32(0x8c02cb38u);
        a.fr[2] = rdf32(0x8c02cb40u);
        a.fr[3] = rdf32(0x8c02cb2cu);
        (void)tc_call(0x8c02c670u, &a);
    }

    r3 = rd32(0x8c0a6028u);
    r13 = rd32(0x8c0a602cu);
    if (r3 == 0u) {
        fpul = (s32)r13;
        fr2 = 1.0f;
        fr3 = (f32)fpul;
        fr3 = fr3 * fr2;
        fpul = sh4_ftrc(fr3);
        r4 = (u32)fpul;
    } else {
        r4 = r13;
    }
    {
        TcArgs a = {0};
        a.r[0] = r4;
        (void)tc_call(0x8c04a8b4u, &a);
    }
}
