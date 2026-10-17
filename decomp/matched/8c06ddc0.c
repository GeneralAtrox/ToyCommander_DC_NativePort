#include "tc_rt.h"

u32 fn_8c06ddc0(s32 param_1, s32 param_2)
{
    /* mov.l r14,@-r15 : save the caller's r14 in the frame below r15 (0x8cffe000) */
    u32 saved_r14 = sh4_r(14);
    u32 r14 = (u32)param_1;
    u32 r5 = (u32)param_2;
    TcArgs args;
    u32 target;
    u8 flags;
    u8 newflags;

    wr32(0x8cffdffcu, saved_r14);

    /* tst r14,r14 ; bf -> nonzero */
    if (r14 == 0u) {
        return 0xfffffffeu; /* mov #-2,r0 ; rts */
    }

    /* mov.b @(7,r14),r0 ; tst #0x80,r0 ; bf -> continue */
    flags = rd8(r14 + 0x7u);
    if ((flags & 0x80u) == 0u) {
        return 0xffffffffu; /* mov #-1,r0 ; rts */
    }

    /* mov.l r5,@(0x18,r14) */
    wr32(r14 + 0x18u, r5);

    /* mov.b @(7,r14),r0 ; and #0xbf,r0 ; mov.b r0,@(7,r14) (delay slot of bt/s, always executed) */
    newflags = (u8)(flags & 0xbfu);
    wr8(r14 + 0x7u, newflags);

    /* tst r5,r5 ; bt/s -> return 0 (r5 == 0) */
    if (r5 == 0u) {
        return 0u;
    }

    /* mov.l @(0x30,r14),r3 ; tst r3,r3 ; bt -> return 0 */
    if (rd32(r14 + 0x30u) == 0u) {
        return 0u;
    }

    /* mov.l @(0x30,r14),r0 ; mov r14,r4 ; jmp @r0 (tail call, r4 = r14, r5 unchanged) */
    target = rd32(r14 + 0x30u);
    args.r[0] = r14;
    args.r[1] = r5;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    return tc_call(target, &args);
}
