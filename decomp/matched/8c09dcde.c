#include "tc_rt.h"

static s32 ld16s(u32 addr)
{
    return (s32)(s16)rd16(addr);
}

void fn_8c09dcde(s32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 P = (u32)param_1;
    u32 E = 0x8cffe000u;
    u32 F = E - 0x3cu;
    u32 A, B, C, AB, CAB, D, R6, ret1, ret2, ret3, ret4, ret5;
    u32 H, K, M, X9, X10, HA, CA;
    s32 gs, tt, q;

    /* prologue: register saves (PR at E-28 is not reachable and is not written here) */
    wr32(E - 4u, sh4_r(12));
    wr32(E - 8u, sh4_r(11));
    wrf32(E - 12u, sh4_fr(15));
    wrf32(E - 16u, sh4_fr(14));
    wrf32(E - 20u, sh4_fr(13));
    wrf32(E - 24u, sh4_fr(12));

    A = rd32(P + 0x2a0u);
    wr32(F, A);
    B = rd32(P + 0x2b0u);
    C = (u32)ld16s(P + 0x56u);
    AB = A * B;
    CAB = C * AB;
    wr32(F + 0x18u, CAB);
    D = (u32)ld16s(P + 0x16u);

    /* call 1: 8c067d18(A, D) */
    args.r[0] = P;
    args.r[1] = 0u;
    args.r[2] = CAB;
    args.r[3] = C;
    args.rlo[0] = A;
    args.rlo[1] = D;
    ret1 = tc_call(0x8c067d18u, &args);
    wr32(F, ret1);

    wr32(F + 0x1cu, C);
    wr32(F + 0x10u, 0u);
    wr32(F + 0x14u, 1u);

    gs = ld16s(P + 0x14u);
    wr16(F + 4u, (u16)gs);
    tt = gs + ((gs < 0) ? 1 : 0);
    q = tt >> 1;
    R6 = CAB - (u32)q;

    /* call 2: 8c067d18(rd32(P+0x2a0), G) */
    args.r[0] = P;
    args.r[1] = 0u;
    args.r[2] = R6;
    args.r[3] = C;
    args.rlo[0] = rd32(P + 0x2a0u);
    args.rlo[1] = (u32)gs;
    ret2 = tc_call(0x8c067d18u, &args);

    /* call 3: 8c067d18(H, ret2) */
    H = (u32)ld16s(P + 0x54u);
    args.rlo[0] = H;
    args.rlo[1] = ret2;
    ret3 = tc_call(0x8c067d18u, &args);

    wr32(P + 0x1098u, ret3);
    K = rd32(P + 0x104cu);
    B = rd32(P + 0x2b0u);
    M = (B << 2) + K;
    wr32(P + 0x1050u, M);
    wr32(P + 0x1058u, M);
    sh4_set_r(14, rd32(P + 0x1050u));
    sh4_set_r(13, rd32(P + 0x104cu));
    sh4_set_r(10, rd32(P + 0x1048u));
    sh4_set_r(9, rd32(P + 0x1044u));

    wr32(F + 4u, rd32(P + 0x2a0u));
    H = (u32)ld16s(P + 0x54u);
    HA = H * rd32(P + 0x2a0u);
    wr32(F + 8u, HA);

    /* call 4: 8c067d18(HA, HA + G - 1) */
    args.rlo[0] = HA;
    args.rlo[1] = HA + (u32)gs - 1u;
    ret4 = tc_call(0x8c067d18u, &args);
    wr32(F + 8u, ret4);

    /* call 5: 8c067d18(CA, CA + D - 1) */
    A = rd32(P + 0x2a0u);
    C = (u32)ld16s(P + 0x56u);
    CA = C * A;
    wr32(F + 0xcu, CA);
    args.rlo[0] = CA;
    args.rlo[1] = CA + D - 1u;
    ret5 = tc_call(0x8c067d18u, &args);
    wr32(F + 4u, ret5);

    /* stack argument block for the call to 8c09de06 */
    wr32(F - 4u, F);
    wr32(F - 8u, R6);
    wr32(F - 12u, 1u);
    wr32(F - 16u, 0u);
    wr32(F - 20u, 0u);
    wr32(F - 24u, ret4);
    wr32(F - 28u, ret5);
    wr32(F - 32u, F - 28u);
    wr32(F - 36u, CAB);

    X9 = rd32(P + 0x1044u);
    X10 = rd32(P + 0x1048u);
    sh4_set_r(8, P + 0x744u);
    sh4_set_r(9, X9);
    sh4_set_r(10, X10);
    sh4_set_r(13, K);
    sh4_set_r(14, M);

    /* call 6: 8c09de06(P, ret1, C, s0..s7) */
    args.r[0] = P;
    args.r[1] = 0u;
    args.r[2] = ret1;
    args.r[3] = C;
    args.s[0] = CAB;
    args.s[1] = F - 28u;
    args.s[2] = ret5;
    args.s[3] = ret4;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 1u;
    args.s[7] = R6;
    (void)tc_call(0x8c09de06u, &args);
}
