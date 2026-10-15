#include "tc_rt.h"

void fn_8c07b304(void)
{
    /* r8 = 8 (tst mask), r9 = 0x70000007, r10 = 0x4000, r11 = 0x8c0fc5dc, r12 = 0x8c0fc430 (constant bases).
     * r13 = node pointer n. The local at @r15 is 0x8cffdfe0 (r15 after the prologue). */
    u32 n;
    u32 v;
    u32 r2;
    u32 r3;
    u32 p;
    u32 p2;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    TcArgs a = {{0}};

    n = rd32(0x8c1128b8u);
    if (n == 0u) {
        return;
    }

    for (;;) {
        /* LAB_8c07b32a */
        v = rd32(n + 0x5cu);
        wr32(0x8cffdfe0u, v);
        wr32(n + 0x5cu, rd32(n + 0x5cu) & 0xffffffd7u);

        f4 = rdf32(n + 0x3cu);
        f5 = rdf32(n + 0x40u);
        f2 = rdf32(n + 0x44u);
        f3 = rdf32(0x8c0fc430u);
        if (f2 > f3) {
            f2 = rdf32(0x8c0fc430u);
            f3 = rdf32(n + 0x44u);
            f2 = f2 - f3;
            f3 = f4;
            f4 = f2;
            f4 = f4 + f3;
            f2 = 0.0f;
            if (f2 > f4) {
                f4 = f2;
            }
        }

        /* LAB_8c07b360 */
        f6 = rdf32(0x8c0fc434u);
        f3 = rdf32(n + 0x48u);
        if (f3 > f6) {
            f3 = rdf32(n + 0x48u);
            f2 = 0.0f;
            f6 = f6 - f3;
            f3 = f5;
            f5 = f6;
            f5 = f5 + f3;
            if (f2 > f5) {
                f5 = f2;
            }
        }

        /* LAB_8c07b37e */
        f3 = rdf32(n + 0x3cu);
        if (f4 == f3) {
            f3 = rdf32(n + 0x40u);
            if (f5 == f3) {
                goto LAB_8c07b394;
            }
        }
        /* LAB_8c07b38e: call 8c07c964(n, fr4, fr5) */
        a.r[0] = n;
        a.fr[0] = f4;
        a.fr[1] = f5;
        (void)tc_call(0x8c07c964u, &a);

LAB_8c07b394:
        v = rd32(0x8cffdfe0u);
        wr32(n + 0x5cu, v);
        r2 = rd32(n + 0x60u);
        if ((0x8u & r2) != 0u) {
            f3 = 1.0f;
            f3 = f3 + f3;
            f1 = rdf32(0x8c0fc430u);
            f2 = rdf32(0x8c0fc5dcu + 0x81cu);
            f2 = f2 * f3;
            f1 = f1 / f2;
            r3 = (u32)sh4_ftrc(f1);
            wr32(n + 0x34u, r3);
        }

        /* LAB_8c07b3d4 */
        r2 = rd32(n + 0x60u);
        if ((r2 & 0x10u) != 0u) {
            f3 = 1.0f;
            f3 = f3 + f3;
            f2 = rdf32(0x8c0fc5dcu + 0x820u);
            f1 = rdf32(0x8c0fc434u);
            f2 = f2 * f3;
            f1 = f1 / f2;
            r3 = (u32)sh4_ftrc(f1);
            wr32(n + 0x38u, r3);
        }

        /* LAB_8c07b3d4 (continued) */
        r2 = rd32(n + 0x5cu);
        if ((r2 & 0x4000u) != 0u) {
            /* call 8c077098(n, 0x70000007) */
            a.r[0] = n;
            a.r[1] = 0x70000007u;
            p = tc_call(0x8c077098u, &a);
            if (p != 0u) {
                p2 = rd32(p + 0x28u);
                f6 = rdf32(0x8c0fc430u);
                f4 = rdf32(p2 + 4u);
                f3 = rdf32(p2 + 8u);
                f5 = rdf32(p2);
                if (f3 > f6) {
                    f3 = rdf32(p2 + 8u);
                    f2 = 0.0f;
                    f6 = f6 - f3;
                    f3 = f5;
                    f5 = f6;
                    f5 = f5 + f3;
                    if (f2 > f5) {
                        f5 = f2;
                    }
                }

                /* LAB_8c07b40e */
                f6 = rdf32(0x8c0fc434u);
                f3 = rdf32(p2 + 0xcu);
                if (f3 > f6) {
                    f3 = rdf32(p2 + 0xcu);
                    f6 = f6 - f3;
                    f3 = f4;
                    f4 = f6;
                    f4 = f4 + f3;
                    f2 = 0.0f;
                    if (f2 > f4) {
                        f4 = f2;
                    }
                }

                /* LAB_8c07b450 */
                f3 = rdf32(p2);
                f2 = f5;
                f2 = f2 - f3;
                f3 = rdf32(p2 + 8u);
                f3 = f3 + f2;
                f2 = f4;
                wrf32(p2 + 8u, f3);
                wrf32(p2, f5);
                f3 = rdf32(p2 + 4u);
                f2 = f2 - f3;
                f3 = rdf32(p2 + 0xcu);
                f3 = f3 + f2;
                wrf32(p2 + 0xcu, f3);
                wrf32(p2 + 4u, f4);

                /* call 8c07d68c(n) */
                a.r[0] = n;
                (void)tc_call(0x8c07d68cu, &a);
                /* call 8c07d570(n) */
                a.r[0] = n;
                (void)tc_call(0x8c07d570u, &a);
            }
        }

        /* LAB_8c07b482 */
        n = rd32(n);
        if (n == 0u) {
            return;
        }
    }
}
