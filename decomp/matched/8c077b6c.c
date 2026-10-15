#include "tc_rt.h"

void fn_8c077b6c(s32 param_2)
{
    u32 r13 = (u32)param_2;
    u32 f = 0x8cffdfe0u;      /* r15 after the prologue (frame base) */
    u32 pool = 0x8c077c24u;   /* float literal-pool constant */
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 res1;
    f32 res2;
    u32 r3;

    r3 = rd32(r13 + 0x10u);
    if ((s32)r3 >= 0) {
        {
            TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
            wr32(f - 4u, f + 0xcu);
            wr32(f - 8u, f + 8u);
            a.r[0] = r13;
            a.r[1] = rd32(r13 + 0x10u);
            a.r[2] = f;
            a.r[3] = f + 4u;
            a.s[0] = f + 8u;
            a.s[1] = f + 0xcu;
            (void)tc_call(0x8c0797deu, &a);
        }

        fr2 = rdf32(f + 0u);
        fr3 = rdf32(f + 8u);
        fr1 = rdf32(pool);
        fr2 = fr2 + fr3;
        fr2 = fr2 * fr1;
        wrf32(f + 0x10u, fr2);
        fr3 = rdf32(f + 0xcu);
        fr0 = rdf32(f + 4u);
        fr0 = fr0 + fr3;
        fr0 = fr0 * fr1;
        wrf32(f + 0x14u, fr0);
    } else {
        fr3 = rdf32(r13 + 0x44u);
        fr2 = rdf32(r13 + 0x3cu);
        fr2 = fr2 + fr3;
        fr3 = rdf32(pool);
        fr2 = fr2 * fr3;
        wrf32(f + 0x10u, fr2);
        fr2 = rdf32(r13 + 0x48u);
        fr1 = rdf32(r13 + 0x40u);
        fr1 = fr1 + fr2;
        fr1 = fr1 * fr3;
        wrf32(f + 0x14u, fr1);
    }

    /* LAB_8c077be0 */
    {
        TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
        fr3 = rdf32(pool);
        fr4 = rdf32(f + 0x14u);
        fr4 = fr4 + fr3;
        a.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &a);
        res1 = fr0;
    }

    /* fmov.s fr0,@-r15 : r15 = f - 4 */
    wrf32(f - 4u, res1);
    {
        TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
        fr3 = rdf32(pool);
        fr4 = rdf32((f - 4u) + 0x14u);
        fr4 = fr4 + fr3;
        a.fr[0] = fr4;
        fr0 = tc_callf(0x8c068140u, &a);
        res2 = fr0;
    }

    fr4 = res2;
    fr5 = rdf32(f - 4u);
    {
        TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        (void)tc_call(0x8c054d32u, &a);
    }
}
