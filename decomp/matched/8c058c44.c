#include "tc_rt.h"

u32 fn_8c058c44(s32 param_1, u32 param_2)
{
    u32 r13 = (u32)param_1;
    u32 r11 = 0;
    u32 r12;
    u32 r0;
    u32 r3;
    u32 r4;
    u32 r6;
    f32 fr3;
    s32 fpul;

    /* mov.l r5,@r15: the local at r15 (0x8cffe000 - 20) */
    wr32(0x8cffdfecu, param_2);

    fr3 = rdf32(r13 + 0x28u);
    fpul = sh4_ftrc(fr3);
    fr3 = rdf32(r13 + 0x2cu);
    r4 = (u32)fpul;
    fpul = sh4_ftrc(fr3);
    r3 = (u32)fpul;
    r4 = r3 * r4;
    r3 = rd32(r13 + 0x0cu) + 1u;
    r4 = r3 * r4;

    {
        TcArgs args = { { 0 } };
        args.r[0] = r4;
        args.r[1] = param_2;
        r12 = tc_call(0x8c04f0cc, &args);
    }

    if (r12 != 0) {
        {
            TcArgs args = { { 0 } };
            args.r[0] = r13;
            args.r[1] = r12;
            r0 = tc_call(0x8c058bd8, &args);
        }
        if (r0 != 0) {
            TcArgs args = { { 0 } };
            r6 = rd32(0x8cffdfecu);
            args.r[0] = r13;
            args.r[1] = r12;
            args.r[2] = r6;
            tc_call(0x8c058938, &args);
            r11 = 1;
        }
        {
            TcArgs args = { { 0 } };
            args.r[0] = r12;
            tc_call(0x8c04f102, &args);
        }
    } else {
        /* literal-pool globals: 0x8c0dfb50 = 1, then the error call with stack args */
        wr32(0x8c0dfb50u, 1);
        wr32(0x8cffdfe8u, 0x8c0a0950u);
        wr32(0x8cffdfe4u, 0x8c0a0954u);
        {
            TcArgs args = { { 0 } };
            args.r[0] = 0x8c0dfb54u;
            args.s[0] = 0x8c0a0954u;
            args.s[1] = 0x8c0a0950u;
            tc_call(0x8c06829cu, &args);
        }
    }

    return r11;
}
