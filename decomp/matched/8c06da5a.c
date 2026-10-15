#include "tc_rt.h"

u32 fn_8c06da5a(u32 param_1, s32 param_2)
{
    u32 p = param_1;
    s32 n = param_2;
    u32 cnt;
    u32 q;
    u8 b;
    TcArgs args1 = {0};

    /* jsr 8c04bd8a with r4 = 0 */
    args1.r[0] = 0u;
    args1.r[1] = (u32)n;
    (void)tc_call(0x8c04bd8au, &args1);

    if (rd32(p + 0x14u) == 0u) {
        return 0u;
    }

    b = rd8(p + 0xbau);
    if ((b & 0x40u) != 0u) {
        TcArgs args2 = {0};
        u32 r0;

        if (rd32(p + 0x14u) == 0u) {
            return 0u;
        }
        /* push 1 onto the stack: stack argument s0 of the call (at r15-28) */
        wr32(0x8cffdfe4u, 1u);
        args2.r[0] = rd32(p + 0x14u);
        args2.r[1] = p + 0x80u;
        args2.r[2] = p + 0x78u;
        args2.r[3] = 1u;
        args2.s[0] = 1u;
        r0 = tc_call(0x8c08edbcu, &args2);
        wr32(p + 0x70u, r0);
        if ((s32)rd32(p + 0x70u) <= -1) {
            return 0u;
        }
        if ((rd8(p + 0xbau) & 0x10u) != 0u) {
            return 0u;
        }
        {
            TcArgs args3 = {0};
            args3.r[0] = rd32(p);
            args3.r[1] = rd32(p + 0x70u);
            (void)tc_call(0x8c08ef34u, &args3);
        }
        return 0u;
    }

    /* byte & 0x40 == 0 path */
    {
        s32 avail;
        u32 x = rd32(p + 0x218u);

        avail = (s32)(0x9000u - x);
        if (n > avail) {
            n = avail;
        }
        if (n != 0) {
            TcArgs args4 = {0};
            s32 m;

            args4.r[0] = p;
            args4.r[1] = (u32)n;
            m = (s32)tc_call(0x8c06d534u, &args4);
            if (m != 0) {
                b = rd8(p + 0xbau);
                if ((b & 0x40u) == 0u) {
                    u32 t = rd32(p + 0x218u);
                    wr32(p + 0x218u, t + (u32)m);
                }
                /* clear the P4 operand-cache address array, 0x40 bytes per step */
                q = 0u;
                do {
                    wr32(0xf4000000u | q, 0u);
                    {
                        u32 q2 = q + 0x20u;
                        wr32(0xf4000000u | q2, 0u);
                        q = q2 + 0x20u;
                    }
                } while (q < 0x4000u);
            }
        }
    }

    if ((s32)rd32(p + 0x218u) < 0x1000) {
        return 0u;
    }

    {
        TcArgs args5 = {0};
        args5.r[0] = p;
        (void)tc_call(0x8c06d424u, &args5);
    }

    {
        u32 r3v = rd32(p + 0x248u);
        u32 r4v = rd32(p + 0x244u);
        r4v = r4v - r3v;
        r4v = r4v + 0x10000u;
        if ((s32)r4v < 0x1000) {
            return 0u;
        }
    }

    {
        u32 off;
        u32 a5;
        u32 a6;
        TcArgs args6 = {0};

        off = rd32(p + 0x21cu);
        off = off << 13;
        /* local slot at r15-24 holds p+0x220 */
        wr32(0x8cffdfe8u, p + 0x220u);
        a5 = rd32(p + 0x220u) + off;
        a6 = rd32(p + 0x224u) + off;
        args6.r[0] = p;
        args6.r[1] = a5;
        args6.r[2] = a6;
        args6.r[3] = 0x1000u;
        (void)tc_call(0x8c06d476u, &args6);
    }

    cnt = rd32(p + 0x21cu) + 1u;
    wr32(p + 0x21cu, cnt);
    if ((s32)cnt >= 9) {
        wr32(p + 0x21cu, 0u);
    }
    wr32(p + 0x218u, rd32(p + 0x218u) - 0x1000u);

    return 0u;
}
