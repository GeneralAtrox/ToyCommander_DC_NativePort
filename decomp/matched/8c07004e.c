#include "tc_rt.h"

static void call_579c(u32 a, u32 b)
{
    TcArgs ta = { { a, b, 0u, 0u },
                  { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                  { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                  { 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c07579cu, &ta);
}

static void call_fd38(u32 a, u32 b, u32 c, u32 d)
{
    TcArgs ta = { { a, b, c, d },
                  { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                  { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                  { 0u, 0u, 0u, 0u } };
    (void)tc_call(0x8c06fd38u, &ta);
}

void fn_8c07004e(u32 param_1, u32 param_2, u32 param_3)
{
    u32 g1 = 0x8c110d28u;
    u32 g2 = 0x8c110d2cu;
    u32 g3 = 0x8c110d38u;
    u32 g4 = 0x8c110cecu;
    u32 g5 = 0x8c110d30u;
    u32 g6 = 0x8c110cf4u;
    u32 g7 = 0x8c110cf0u;
    u32 g8 = 0x8c110d34u;
    u32 g9 = 0x8c0a899cu;
    u32 r0, r1, r2, r3, r4, r5, r6, r7;

    /* xor the flag at 0x8c110d38 */
    r0 = rd32(g3) ^ 1u;
    wr32(g3, r0);

    /* copy 16 bytes from param_2 to *G1 */
    r2 = rd32(param_2);
    r1 = rd32(param_2 + 4u);
    r3 = rd32(g1);
    wr32(r3, r2);
    wr32(r3 + 4u, r1);
    r1 = rd32(param_2 + 12u);
    r2 = rd32(param_2 + 8u);
    wr32(r3 + 8u, r2);
    wr32(r3 + 12u, r1);

    /* rotate the pointers G1, G2, G5 */
    r3 = rd32(g2);
    r4 = rd32(g1);
    wr32(g1, r3);
    r3 = g5;
    r2 = rd32(g5);
    wr32(g2, r2);
    wr32(g5, r4);

    /* rotate the pointers G4, G7, G6 */
    r4 = rd32(g4);
    r2 = rd32(g7);
    wr32(g4, r2);
    r2 = r4;
    r0 = rd32(g6);
    wr32(g7, r0);
    wr32(g6, r4);

    /* copy 12 bytes from param_3 to Q (r2) */
    r0 = rd32(param_3);
    r1 = rd32(param_3 + 4u);
    wr32(r2, r0);
    wr32(r2 + 4u, r1);
    r0 = rd32(param_3 + 8u);
    wr32(r2 + 8u, r0);

    /* store param_1 (fr4 bits) at Q+12 */
    r2 = rd32(g6);
    wr32(r2 + 12u, param_1);

    /* flag test on *G5 + 12 */
    r3 = g5;
    r2 = rd32(r3);
    r4 = rd32(g8);
    r5 = rd32(r2 + 12u);
    r4 = r4 >> 1;
    if ((s32)r5 < 0) {
        r4 = r4 | 4u;
    }
    r5 = r4;
    wr32(g8, r4);

    if (r4 != 7u) {
        r0 = rd32(g8);
        r5 = rd32(g4);
        r0 = r0 & 3u;
        r4 = rd32(g1);

        if (r0 == 0u) {
            call_579c(r4, r5);
            r5 = rd32(g7);
            r4 = rd32(g2);
            call_579c(r4, r5);
            r3 = rd32(g8);
            if (r3 == 0u) {
                r5 = rd32(g6);
                r4 = rd32(g5);
                call_579c(r4, r5);
                wr32(g9, 0x8c06fdc6u);
            } else {
                wr32(g9, 0x8c06ff88u);
            }
        } else if (r0 == 1u) {
            r7 = rd32(g7);
            r6 = rd32(g2);
            call_fd38(r4, r5, r6, r7);
            r5 = rd32(g7);
            r4 = rd32(g2);
            call_579c(r4, r5);
            wr32(g9, 0x8c06ff88u);
        } else if (r0 == 2u) {
            call_579c(r4, r5);
            r5 = rd32(g7);
            r6 = rd32(g1);
            r7 = rd32(g4);
            r4 = rd32(g2);
            call_fd38(r4, r5, r6, r7);
            wr32(g9, 0x8c06ff88u);
        } else {
            wr32(g9, 0x8c06ff88u);
        }
    }
}
