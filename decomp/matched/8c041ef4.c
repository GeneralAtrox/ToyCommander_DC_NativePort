#include "tc_rt.h"

/* Callee stack words s[0..7] = @(0..28,r15) at the call, with r15 = sp. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        a->s[k] = rd32(sp + 4u * k);
    }
}

u32 fn_8c041ef4(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    /* r15 at entry is 0x8cffe000; seven pushes and add #-0x44 leave r15 at sp */
    u32 sp = 0x8cffe000u - 0x60u;
    u32 p4 = (u32)param_4;
    u32 r10 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    u32 iVar2 = rd32(r10 + 0x40u);
    u32 iVar3 = rd32(r10 + 0x3cu);
    u32 idx = (u32)param_3 * iVar2 * iVar3 + (u32)param_2 * iVar3 + (u32)param_1;
    u32 r2 = r10 + 0xacu;
    u32 r13;
    TcArgs a = {0};

    wr32(sp + 4u, r2);
    wr32(sp, idx);
    a.r[0] = sp + 0x14u;
    a.r[1] = (u32)param_2 * iVar3;
    a.r[2] = idx;
    a.r[3] = iVar3;
    a.fr[0] = 1.0f;
    fill_stack_args(&a, sp);
    tc_call(0x8c0622f6u, &a);

    r13 = rd32(rd32(sp) * 12u + rd32(sp + 4u) + 4u);
    while (r13 != 0u) {
        if (rd32(r13 + 8u) == 7u) {
            u32 r12 = rd32(r13 + 4u);

            if (rd32(r12) != rd32(r10)) {
                u32 r9;
                u32 spp;
                u32 r3;
                f32 f2;
                f32 f3;
                TcArgs b = {0};

                wr32(r12, rd32(r10));
                r9 = rd32(r12 + 0x60u);
                wr32(sp + 0x38u, rd32(r9 + 0xcu));
                wr32(sp + 0x3cu, rd32(r9 + 0x10u));
                wr32(sp + 0x40u, rd32(r9 + 0x14u));

                if (rd32(rd32(r12 + 0x60u) + 4u) == 3u) {
                    wr32(sp - 4u, p4 + 0x10u);
                    spp = sp - 16u;
                    wr32(spp, rd32(p4 + 4u));
                    wr32(spp + 4u, rd32(p4 + 8u));
                    wr32(spp + 8u, rd32(p4 + 0xcu));

                    b.r[0] = spp + 0x24u;
                    b.r[1] = r9 + 0x4cu;
                    b.r[2] = rd32(r9 + 0x48u);
                    b.r[3] = spp + 0x18u;
                    b.fr[0] = 1.0f;
                    fill_stack_args(&b, spp);
                    tc_call(0x8c05fe5c, &b);

                    r3 = rd32(r12 + 0x60u);
                    f2 = rdf32(p4 + 0x24u);
                    f3 = rdf32(r3 + 0x18u);
                    f2 = f2 * f3;
                    f3 = 0.0f;
                    wrf32(p4 + 0x24u, f2);
                    if (!(f2 > f3)) {
                        return 0u;
                    }
                }
            }
        }
        r13 = rd32(r13);
    }

    return 1u;
}
