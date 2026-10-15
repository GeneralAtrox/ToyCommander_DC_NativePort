#include "tc_rt.h"

void fn_8c07c8d8(u32 param_2)
{
    TcArgs a = {0};
    u32 r12 = param_2;
    u32 r13;
    u32 r4;
    f32 fr3;
    f32 fr4;

    /* 8c07c8d8: if (*D == r12) return (pop and rts) */
    if (rd32(0x8c1128bcu) == r12) {
        return;
    }

    /* 8c07c8e8: *E = 1; r4 = *A */
    wr32(0x8c1128ccu, 1u);
    r4 = rd32(0x8c1128b8u);
    if (r4 == 0) {
        /* 8c07c8f6: *A = r12 */
        wr32(0x8c1128b8u, r12);
    } else {
        /* 8c07c8fa */
        r13 = r4;
        if (rd32(r13) != 0) {
            /* 8c07c902: call fn_8c07ab6a(r12) */
            a.r[0] = r12;
            a.r[1] = 0x8c1128b8u;
            (void)tc_call(0x8c07ab6au, &a);
            if (rd32(r13) != 0) {
                /* 8c07c90e: walk to the last node */
                do {
                    r13 = rd32(r13);
                } while (rd32(r13) != 0);
            }
            /* 8c07c916 */
            wr32(r13, r12);
            wr32(r12, 0u);
        }
        /* 8c07c91c: *D = r12 */
        wr32(0x8c1128bcu, r12);
    }

    /* 8c07c8b0: float loop over the list at *A */
    fr4 = rdf32(0x8c0ad6b0u);
    r4 = rd32(0x8c1128b8u);
    if (r4 != 0) {
        do {
            wrf32(r4 + 0x54u, fr4);
            fr3 = rdf32(0x8c0ad6b4u);
            fr4 = fr4 + fr3;
            wrf32(r4 + 0x58u, fr4);
            r4 = rd32(r4);
            fr3 = rdf32(0x8c0ad6b4u);
            fr4 = fr4 + fr3;
        } while (r4 != 0);
    }
}
