#include "tc_rt.h"

static TcArgs fresh_args(void)
{
    TcArgs z = {
        {0u, 0u, 0u, 0u},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
        {0u, 0u, 0u, 0u}
    };
    return z;
}

u32 fn_8c041602(void)
{
    TcArgs a;
    u32 frame;
    u32 r4;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    u32 r0;
    u32 n;

    /* r15 after the prologue: 0x8cffe000 - 7*4 (pushes) - 0x100 (add r0,r15). */
    frame = 0x8cffdee4u;
    r13 = sh4_r(13);
    r12 = 0u;

    if (rd32(0x8c0d6470u) == 0u) {
        r4 = rd32(0x8c0d6460u);
        if (r4 != 0u) {
            r12 = 0x8c0d6454u;
            r0 = (u32)(s32)(s16)rd16(r12 + 8u);
            if (r0 == 0u) {
                r13 = r4;
            } else if (r0 == 1u || r0 == 2u) {
                r13 = rd32(0x8c0d6450u) - rd32(r12);
                r13 = (r13 - 1u) & 0xffffffe0u;
                if (r13 < rd32(0x8c0d6464u)) {
                    a = fresh_args();
                    a.r[0] = 0x8c09fbd0u;
                    a.r[1] = 0x2b8u;
                    a.s[0] = 0x8c09fcecu;
                    tc_call(0x8c0163e6u, &a);
                }
                r0 = (u32)(s32)(s16)rd16(r12 + 8u);
                a = fresh_args();
                a.r[0] = r13;
                a.r[1] = rd32(0x8c0d6460u);
                a.r[2] = rd32(r12);
                a.r[3] = r0 + 1u;
                tc_call(0x8c04c928u, &a);
            }
        }

        r12 = r13;
        r13 = r13 + 4u;
        a = fresh_args();
        a.r[0] = rd32(0x8c0d6468u);
        a.r[1] = rd32(0x8c0d646cu) * 60u;
        tc_call(0x8c04eed8u, &a);

        n = rd32(0x8c0d646cu);
        r10 = rd32(0x8c0d6468u);
        r9 = frame;
        if ((s32)n > 0) {
            do {
                a = fresh_args();
                a.r[0] = r10;
                a.r[1] = rd32(r13) + r12;
                a.r[2] = 0u;
                r0 = tc_call(0x8c056368u, &a);
                if (r0 == 0u) {
                    a = fresh_args();
                    a.r[0] = r9;
                    a.s[0] = 0x8c09fd28u;
                    a.s[1] = 0x8c0dfb54u;
                    tc_call(0x8c06829cu, &a);
                    a = fresh_args();
                    a.r[0] = rd32(0x8c0dfc74u);
                    a.r[1] = r9;
                    a.r[2] = 0u;
                    a.r[3] = 0u;
                    tc_call(0x8c0580b8u, &a);
                }
                r13 = r13 + 4u;
                r10 = r10 + 60u;
                n = n - 1u;
            } while ((s32)n > 0);
        }
        wr32(0x8c0d6470u, 1u);
    }
    return 1u;
}
