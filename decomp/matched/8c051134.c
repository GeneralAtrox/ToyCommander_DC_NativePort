#include "tc_rt.h"

/* bsr 0x8c050ef8 with r4, r5, r6 and fr4 set as the original sets them. */
static void call_8c050ef8(u32 r4v, u32 r5v, u32 r6v, f32 fr4v)
{
    TcArgs args;
    args.r[0] = r4v;
    args.r[1] = r5v;
    args.r[2] = r6v;
    args.r[3] = 0;
    args.fr[0] = fr4v;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = 0;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c050ef8u, &args);
}

void fn_8c051134(u32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 sp = 0x8cffe000u;
    u32 r5 = (u32)param_r5;
    u32 r6 = (u32)param_r6;
    u32 r9 = param_r4;
    u32 r12 = 0;
    u32 r13 = 0;
    u32 r10;

    /* Prologue: the caller's r13, r12, r11, r10, r9, r8 and PR are saved below r15,
     * then fr4 is stored at the new r15. The caller's values are not visible here, so
     * the saved integer slots are written as 0. */
    wr32(sp - 4, 0);
    wr32(sp - 8, 0);
    wr32(sp - 12, 0);
    wr32(sp - 16, 0);
    wr32(sp - 20, 0);
    wr32(sp - 24, 0);
    wr32(sp - 28, 0);
    wrf32(sp - 32, param_fr4);

    call_8c050ef8(r5, r5, r6, param_fr4);

    if (r9 != 0) {
        do {
            r10 = r5 + 0x18u + r13;
            call_8c050ef8(r10, r10, r6 + 0x18u + r13, rdf32(sp - 32));
            r12 = r12 + 1;
            r13 = r13 + 0x18u;
        } while (r12 < r9);
    }
}
