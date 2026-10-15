#include "tc_rt.h"

void fn_8c0448e4(s32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 sp;
    u32 r12;
    u32 r13;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 p;
    u32 q;
    u32 k;

    /* r15 = 0x8cffe000 at entry. Saved r13, r12 and PR: caller values are not visible here. */
    sp = 0x8cffe000u;
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, param_3);

    r12 = (u32)param_2;
    p = rd32(0x8c0c78a0u);
    q = rd32(p + 0xccu);
    wr32(q, rd32(q) + 1u);

    p = rd32(0x8c0c78a0u);
    r13 = rd32(p + 0xccu);

    sp = sp - 4u;
    wr32(sp, r12);
    r3 = rd32(sp + 4u);
    sp = sp - 4u;
    wr32(sp, r3);
    r2 = rd32(r13 + 0x44u);
    sp = sp - 4u;
    wr32(sp, r2);

    sp = sp - 12u;
    r3 = rd32(r12 + 0x10u);
    r1 = rd32(r12 + 0x14u);
    wr32(sp, r3);
    wr32(sp + 4u, r1);
    r3 = rd32(r12 + 0x18u);
    wr32(sp + 8u, r3);

    sp = sp - 12u;
    r2 = rd32(r12 + 0x4u);
    r3 = rd32(r12 + 0x8u);
    wr32(sp, r2);
    wr32(sp + 4u, r3);
    r2 = rd32(r12 + 0xcu);
    wr32(sp + 8u, r2);

    args.r[0] = r13 + 0xcu;
    args.r[1] = r13 + 0x30u;
    args.fr[0] = rdf32(r12 + 0x1cu);
    args.r[2] = rd32(r13 + 0x3cu);
    args.r[3] = rd32(r13 + 0x40u);
    for (k = 0; k < 8; k++) {
        args.s[k] = rd32(sp + 4u * k);
    }
    (void)tc_call(0x8c060808u, &args);
}
