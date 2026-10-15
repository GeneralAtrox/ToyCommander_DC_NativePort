#include "tc_rt.h"

void fn_8c0574a0(void)
{
    TcArgs args = {0};
    u32 p;
    u32 q;
    u32 k;

    /* sts.l PR,@-r15 / lds.l @r15+,PR: PR is not runtime state, so the saved slot is not modelled */
    args.r[0] = 0x8c0fce60u;
    (void)tc_call(0x8c06c11cu, &args);

    wr8(0x8c0a787cu, 1);
    p = rd32(0x8c0fce60u);
    k = 0x4c000000u;
    wr32(0x8c0fce08u, rd32(p + 0x8u) ^ k);
    wr32(0x8c0fce04u, rd32(p) ^ k);
    wr32(0x8c0fce0cu, rd32(p + 0x10u) ^ k);

    q = rd32(0x8c0a77f0u);
    if (rd32(q + 0x34u) != 0) {
        wr32(0x8c0fce10u, rd32(p + 0x4u) ^ k);
    }
    if (rd32(q + 0x38u) != 0) {
        wr32(0x8c0fce14u, rd32(p + 0xcu) ^ k);
    }

    sh4_set_r(14, rd32(0x8c0fce04u));
    wr32(0x8c1128a8u, 0x8c0fce04u);

    args.r[0] = 0u;
    args.r[1] = 0u;
    args.r[2] = 0x280u;
    args.r[3] = 0x1e0u;
    (void)tc_call(0x8c058466u, &args);
}
