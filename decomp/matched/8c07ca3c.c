#include "tc_rt.h"

/* Call to 0x8c07cc22. s0 and s1 are the stack words at @(0,r15) and @(4,r15) at the call. */
static void call_cc22(u32 base, u32 r5, u32 r6, u32 r7, u32 s0, u32 s1)
{
    TcArgs a = {0};
    a.r[0] = base;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.s[0] = s0;
    a.s[1] = s1;
    (void)tc_call(0x8c07cc22u, &a);
}

void fn_8c07ca3c(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 base = (u32)param_1;
    u32 frame = 0x8cffdfe0u; /* r15 after the prologue: 0x8cffe000 - 32 */
    u32 r4v = 0u;
    u32 r5 = (u32)param_2;
    u32 r6 = (u32)param_3;
    u32 r7 = (u32)param_4;
    u32 r9 = 0u;
    u32 r10 = (u32)param_3;
    u32 r12 = (u32)param_2;
    u32 flags = 0u;
    u32 p4 = 0u;
    u32 fp = 0u;
    s32 lo = 0;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;

    wr32(frame + 0u, (u32)param_4);

    flags = rd32(base + 0x5cu);
    if ((flags & 0x10000u) == 0u) {
        lo = (s32)rd32(base + 0x2cu);
        if ((s32)r12 < lo) {
            r12 = (u32)lo;
        }
        lo = (s32)rd32(base + 0x30u);
        if ((s32)r10 < lo) {
            r10 = (u32)lo;
        }
        lo = (s32)rd32(base + 0x34u);
        if ((s32)r12 > lo) {
            r12 = (u32)lo;
        }
        lo = (s32)rd32(base + 0x38u);
        if ((s32)r10 > lo) {
            r10 = (u32)lo;
        }
    }

    if (rd32(base + 0x24u) == r12 && rd32(base + 0x28u) == r10) {
        return;
    }

    /* 8c07ca8c: position changed, update and call 0x8c07a5e4 */
    flags = rd32(base + 0x5cu);
    wr32(frame + 4u, flags);
    wr32(0x8c1128ccu, 1u);
    flags = rd32(base + 0x5cu) & 0xffffffd7u;
    wr32(base + 0x5cu, flags);
    fr4 = rdf32(base + 0x3cu);
    fr5 = rdf32(base + 0x40u);
    wr32(base + 0x24u, r12);
    wr32(base + 0x28u, r10);
    {
        TcArgs a = {0};
        a.r[0] = base;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        (void)tc_call(0x8c07a5e4u, &a);
    }
    wr32(base + 0x5cu, rd32(frame + 4u));
    p4 = rd32(frame + 0u);
    if (p4 == 0u) {
        return;
    }

    /* 8c07cabe: bit 0x40 of flags */
    flags = rd32(base + 0x5cu);
    if ((flags & 0x40u) != 0u) {
        flags = rd32(base + 0x5cu);
        if ((flags & 0x2u) != 0u) {
            r4v = r12 - 1u;
            r6 = 1u;
        } else {
            r4v = r12;
            r6 = 0u;
        }
        flags = rd32(base + 0x5cu);
        if ((flags & 0x80u) != 0u) {
            r4v = r4v - 1u;
        }
        flags = rd32(base + 0x5cu);
        wr32(frame - 4u, 1u);
        if ((flags & 0x4200u) != 0u) {
            r4v = r4v - 1u;
        }
        r5 = 0x70000001u;
        r7 = 0u;
        wr32(frame - 8u, r4v);
        call_cc22(base, r5, r6, r7, r4v, 1u);
    }

    /* 8c07cafa: bit 0x100 */
    flags = rd32(base + 0x5cu);
    r9 = r12 - 1u;
    if ((flags & 0x100u) != 0u) {
        r7 = r10 - 1u;
        r5 = 0x70000005u;
        wr32(frame - 4u, 1u);
        r6 = r9;
        wr32(frame - 8u, 1u);
        call_cc22(base, r5, r6, r7, 1u, 1u);
    }

    /* 8c07cb1a: bit 0x80 */
    flags = rd32(base + 0x5cu);
    if ((flags & 0x80u) != 0u) {
        r5 = 0x70000003u;
        r6 = r9;
        wr32(frame - 4u, 1u);
        r7 = 0u;
        wr32(frame - 8u, 1u);
        call_cc22(base, r5, r6, r7, 1u, 1u);
        r12 = r12 - 1u;
    }

    /* 8c07cb34: bit 0x200 */
    flags = rd32(base + 0x5cu);
    r10 = r12 - 1u;
    if ((flags & 0x200u) != 0u) {
        wr32(frame - 4u, 1u);
        r6 = r10;
        r7 = 0u;
        wr32(frame - 8u, 1u);
        r5 = 0x70000006u;
        call_cc22(base, r5, r6, r7, 1u, 1u);
    }

    /* 8c07cb74: bit 0x4000 */
    flags = rd32(base + 0x5cu);
    if ((flags & 0x4000u) != 0u) {
        r5 = 0x70000007u;
        r6 = r10;
        wr32(frame - 4u, 1u);
        r7 = 0u;
        wr32(frame - 8u, 1u);
        call_cc22(base, r5, r6, r7, 1u, 1u);
    }

    /* 8c07cb8e: tail jump through the pointer at +0x78 */
    fp = rd32(base + 0x78u);
    if (fp != 0u) {
        TcArgs t = {0};
        t.r[0] = base;
        t.r[1] = r5;
        t.r[2] = r6;
        t.r[3] = r7;
        t.fr[0] = fr4;
        t.fr[1] = fr5;
        (void)tc_call(fp, &t);
    }
    return;
}
