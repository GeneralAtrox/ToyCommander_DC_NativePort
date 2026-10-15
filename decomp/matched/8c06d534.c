#include "tc_rt.h"

s32 fn_8c06d534(u32 param_1, s32 param_2)
{
    u32 r13 = param_1;
    u32 r9 = (u32)param_2;
    u32 r12 = (u32)param_2;
    u32 sp = 0x8cffdfe4u; /* r15 after the prologue pushes */
    u32 a;
    u32 r0;
    u32 r5;
    u32 r6;
    TcArgs args = {0};

    for (;;) {
        /* L_5d2: a = fn_8c08dc52(@(0x1c,r13), @(0x18,r13), r12) */
        args.r[0] = rd32(r13 + 0x1c);
        args.r[1] = rd32(r13 + 0x18);
        args.r[2] = r12;
        a = tc_call(0x8c08dc52u, &args);
        if (a == r12) {
            return (s32)r9;
        }

        /* L_578 */
        r12 = r12 - a;
        if ((s32)rd32(r13 + 0x70) >= 0) {
            /* fn_8c08ef34(@r13, @(0x70,r13)) */
            args.r[0] = rd32(r13);
            args.r[1] = rd32(r13 + 0x70);
            (void)tc_call(0x8c08ef34u, &args);
        }

        /* L_58a: fn_8c08edbc(@(0x14,r13), r13+0x80, r13+0x78, 1, stack arg 1) */
        wr32(sp - 4u, 1u); /* mov.l r8,@-r15 with r8 = 1 */
        args.r[0] = rd32(r13 + 0x14);
        args.r[1] = r13 + 0x80u;
        args.r[2] = r13 + 0x78u;
        args.r[3] = 1u;
        args.s[0] = 1u;
        r0 = tc_call(0x8c08edbcu, &args);
        wr32(r13 + 0x70, r0);

        if ((s32)r0 >= 0) {
            /* L_5ae */
            r6 = rd32(r13 + 0x78);
            r5 = rd32(r13 + 0x80);
        } else if (r0 == 0xffffffffu) {
            /* L_5be */
            r6 = 0u;
            r5 = 0u;
        } else {
            /* L_5ca: return r9 - r12 */
            return (s32)(r9 - r12);
        }

        /* L_5c2: fn_8c08e0ea(@(0x1c,r13), r5, r6) */
        args.r[0] = rd32(r13 + 0x1c);
        args.r[1] = r5;
        args.r[2] = r6;
        (void)tc_call(0x8c08e0eau, &args);
    }
}
