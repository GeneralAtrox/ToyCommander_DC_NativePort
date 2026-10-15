#include "tc_rt.h"

void fn_8c0510ce(u32 param_r4, s32 param_r5, s32 param_r6, s32 param_r7, f32 param_fr4)
{
    TcArgs args = {0};
    /* r15 after the prologue (entry 0x8cffe000 minus 32 bytes of saved registers): the fr4 spill slot at @r15 */
    u32 sp = 0x8cffdfe0u;
    u32 r8 = (u32)param_r7;
    u32 r9 = (u32)param_r6;
    u32 r10 = param_r4;
    u32 r11 = (u32)param_r5;
    u32 r12 = 0;
    u32 r13 = 0;

    wrf32(sp, param_fr4);

    args.r[0] = r11;
    args.r[1] = r9;
    args.r[2] = r8;
    args.r[3] = (u32)param_r7;
    args.fr[0] = param_fr4;
    tc_call(0x8c050dd2u, &args);

    if (r10 != 0) {
        do {
            args.r[0] = r11 + 0x18u + r13;
            args.r[1] = r9 + 0x18u + r13;
            args.r[2] = r8 + 0x18u + r13;
            args.r[3] = (u32)param_r7;
            args.fr[0] = rdf32(sp);
            tc_call(0x8c050dd2u, &args);
            r12 = r12 + 1;
            r13 = r13 + 0x18u;
        } while (r12 < r10);
    }
}
