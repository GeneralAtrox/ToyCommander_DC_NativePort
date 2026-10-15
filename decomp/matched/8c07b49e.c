#include "tc_rt.h"

void fn_8c07b49e(void)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r13;
    u32 r12;
    u32 r11;
    u32 r10;
    u32 r9;
    u32 r8;
    u32 r3;
    u32 r2;
    u32 r1;
    f32 fr3;

    /* prologue: save r13, r12, r11, r10, r9, r8 and PR on the stack */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    wr32(0x8cffdfe4u, 0u); /* saved PR: not reachable through the runtime API */

    /* mov.l @r3,r13 in the delay slot of jsr: read before the call */
    r13 = rd32(0x8c1128b8u);
    tc_call(0x8c073038u, &args);

    r10 = 0xfffffbffu;
    r12 = 0x00000400u;
    r9 = 4u;
    r8 = 0x8c1128ccu;
    r11 = 1u;

    if (r13 != 0u) {
        do {
            r3 = rd32(r13 + 0x60u);
            r2 = rd32(r13 + 0x5cu);
            r2 ^= r3;
            if ((r2 & r12) != 0u) {
                r1 = rd32(r13 + 0x5cu);
                if ((r1 & r12) == 0u) {
                    r2 = rd32(r13 + 0x60u) & r10;
                } else {
                    r2 = rd32(r13 + 0x60u) | r12;
                }
                wr32(r13 + 0x60u, r2);
                wr32(r8, r11);
            }
            r3 = rd32(r13 + 0x60u);
            if ((r3 & r9) != 0u) {
                args.r[0] = r13;
                sh4_set_r(14, sh4_r(14));
                (void)tc_callf(0x8c07b0c8u, &args);
            }
            r13 = rd32(r13);
        } while (r13 != 0u);
    }

    tc_call(0x8c073080u, &args);

    fr3 = rdf32(0x8c07b544u);
    wrf32(0x8c0a77a0u, fr3);
    fr3 = rdf32(0x8c07b54cu);
    wrf32(0x8c0a77a4u, fr3);
}
