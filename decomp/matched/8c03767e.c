#include "tc_rt.h"

void fn_8c03767e(f32 param_fr8)
{
    u32 r4;
    u32 r8;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 prod;
    u32 ret;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 p;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* 8c03767e..8c03768e: save r13..r8 (PR at 8cffdfe4 is not modelled: its value is not visible to C) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));

    /* 8c037692..8c0376ca */
    r11 = rd32(0x8c0a76c8u);
    r4 = 8;
    if (r11 <= 0x18u) {
        TcArgs a = {0};
        a.rlo[0] = r4;
        a.rlo[1] = r11;
        r13 = tc_call(0x8c067d18u, &a);
    } else {
        TcArgs a = {0};
        a.rlo[0] = 3;
        a.rlo[1] = r11;
        r4 = tc_call(0x8c067d18u, &a);
        r13 = 3;
    }

    /* 8c0376cc..8c0376ec */
    prod = r4 * r13;
    r3 = r11 - prod;
    r2 = rd32(0x8c0a412cu) + r3;
    wr32(0x8c0a412cu, r2);
    r10 = 1;
    if (r2 >= r4) {
        r13 = r13 + 1;
        r1 = rd32(0x8c0a412cu) - r4;
        wr32(0x8c0a412cu, r1);
    }

    /* 8c0376ec..8c0376f0: r13 == 0 becomes 1. After this r13 is never 0, so the
       8c037762 branch (flags only, overwritten at 8c037774) is unreachable. */
    if (r13 == 0) {
        r13 = r10;
    }

    /* 8c0376f8..8c03770e */
    fr3 = (f32)(s32)r13;
    r8 = 0;
    r12 = r10;
    if ((s32)r13 < 0) {
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }

    /* 8c03770e..8c03771e */
    fr2 = rdf32(0x8c0a76ccu);
    fr2 = fr2 / fr3;
    wrf32(0x8c0a76ccu, fr2);
    {
        TcArgs a = {0};
        a.rlo[0] = r13;
        a.rlo[1] = rd32(0x8c0a76c8u);
        ret = tc_call(0x8c067d18u, &a);
    }
    /* 8c037722 */
    wr32(0x8c0a76c8u, ret);

    /* 8c037724..8c037734 */
    p = rd32(rd32(0x8c0c78a0u) + 204u);
    r2 = rd32(p + 8u) + 1u;
    wr32(p + 8u, r2);

    /* 8c037736..8c03775c: loop r13 times */
    do {
        if (r13 == 1) {
            r8 = r10;
        }
        {
            TcArgs a = {0};
            tc_call(0x8c0375d0u, &a);
        }
        {
            TcArgs a = {0};
            a.r[0] = r12;
            a.fr[4] = param_fr8;
            tc_call(0x8c036fc8u, &a);
        }
        {
            TcArgs a = {0};
            a.r[0] = r12;
            tc_call(0x8c036f6au, &a);
        }
        {
            TcArgs a = {0};
            a.r[0] = r8;
            tc_call(0x8c037068u, &a);
        }
        {
            TcArgs a = {0};
            tc_call(0x8c0374d4u, &a);
        }
        r13 = r13 - 1;
        r12 = 0;
    } while (r13 != 0);

    /* 8c037768..8c037786 */
    wr32(0x8c0a76c8u, r11);
    fr3 = 0.0f;
    fr2 = (f32)(s32)r11;
    fr4 = fr2;
    if (fr3 > fr2) {
        fr2 = 4294967296.0f;
        fr3 = fr4 + fr2;
    } else {
        fr3 = fr4;
    }
    wrf32(0x8c0a76ccu, fr3);
}
