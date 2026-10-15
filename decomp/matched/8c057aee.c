#include "tc_rt.h"

/* jsr to 0x8c067c64 (SHC helper). At the jsr: r0 = 0x20, r1 = r1_val, r2 = target, r3 = r3_val,
 * r4..r7 = 0x8c0fcec8, 0x8c0fce08, 0x8c0fce0c, 0x8c0fce04. sp is the original's r15 (stack args). */
static u32 call_8c067c64(u32 r1_val, u32 r3_val, u32 sp)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = 0x8c0fcec8u;
    args.r[1] = 0x8c0fce08u;
    args.r[2] = 0x8c0fce0cu;
    args.r[3] = 0x8c0fce04u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    args.rlo[0] = 0x20u;
    args.rlo[1] = r1_val;
    args.rlo[2] = 0x8c067c64u;
    args.rlo[3] = r3_val;
    return tc_call(0x8c067c64u, &args);
}

void fn_8c057aee(void)
{
    u32 frame = 0x8cffe000u - 0x2cu; /* r15 after 7 pushes and add #-0x10 */
    u32 j = 0x8c0fcec8u;
    u32 k = 0x4c000000u;
    u32 saved_a;
    u32 v_b;
    u32 v_c;
    u32 v_d;
    u32 v_g;
    u32 v_h;
    u32 ptr;
    u32 t;
    u32 ret;

    /* prologue: mov.l rN,@-r15 for r13..r8 (entry values), sts.l PR,@-r15 (PR not readable here) */
    wr32(0x8cffe000u - 0x04u, sh4_r(13));
    wr32(0x8cffe000u - 0x08u, sh4_r(12));
    wr32(0x8cffe000u - 0x0cu, sh4_r(11));
    wr32(0x8cffe000u - 0x10u, sh4_r(10));
    wr32(0x8cffe000u - 0x14u, sh4_r(9));
    wr32(0x8cffe000u - 0x18u, sh4_r(8));

    saved_a = rd8(0x8c0a787cu);
    wr8(frame + 0x0cu, (u8)saved_a);
    wr8(0x8c0a787cu, (u8)0);

    ptr = rd32(0x8c1128a8u);
    wr32(ptr, sh4_r(14));

    v_b = rd32(0x8c0fce0cu);
    v_g = rd32(0x8c0fce04u);
    v_h = rd32(0x8c0fce08u);
    wr32(frame, v_b);
    v_c = rd32(0x8c0fce10u);
    wr32(frame + 0x04u, v_c);
    v_d = rd32(0x8c0fce14u);
    wr32(frame + 0x08u, v_d);

    wr32(0x8c0fce04u, rd32(rd32(0x8c0fce60u)) ^ k);
    wr32(0x8c0fce08u, rd32(rd32(0x8c0fce60u) + 0x08u) ^ k);
    wr32(0x8c0fce0cu, rd32(rd32(0x8c0fce60u) + 0x10u) ^ k);

    t = rd32(rd32(0x8c0a77f0u) + 0x34u);
    if (t != 0) {
        wr32(0x8c0fce10u, rd32(rd32(0x8c0fce60u) + 0x04u) ^ k);
    }

    t = rd32(rd32(0x8c0a77f0u) + 0x38u);
    if (t != 0) {
        wr32(0x8c0fce14u, k ^ rd32(rd32(0x8c0fce60u) + 0x0cu));
    }

    wr32(j, rd32(0x8c0fce04u));
    wr32(j + 0x04u, rd32(0x8c0fce08u));
    wr32(j + 0x08u, rd32(0x8c0fce0cu));
    wr32(j + 0x0cu, rd32(0x8c0fce10u));
    wr32(j + 0x10u, rd32(0x8c0fce14u));

    t = rd32(0x8c0fce04u);
    ret = call_8c067c64(v_g - t, t, frame);
    wr32(j + 0x14u, ret);

    t = rd32(0x8c0fce08u);
    ret = call_8c067c64(v_h - t, t, frame);
    wr32(j + 0x18u, ret);

    t = rd32(0x8c0fce0cu);
    ret = call_8c067c64(rd32(frame) - t, t, frame);
    wr32(j + 0x1cu, ret);

    t = rd32(0x8c0fce10u);
    ret = call_8c067c64(rd32(frame + 0x04u) - t, t, frame);
    wr32(j + 0x20u, ret);

    t = rd32(0x8c0fce14u);
    ret = call_8c067c64(rd32(frame + 0x08u) - t, t, frame);
    wr32(j + 0x24u, ret);

    wr8(0x8c0a787cu, rd8(frame + 0x0cu));
    wr32(0x8c0fce04u, v_g);
    wr32(0x8c0fce08u, v_h);
    wr32(0x8c0fce0cu, rd32(frame));
    wr32(0x8c0fce10u, rd32(frame + 0x04u));
    wr32(0x8c0fce14u, rd32(frame + 0x08u));

    ptr = rd32(0x8c0a77f0u);
    wr32(j + 0x28u, rd32(ptr + 0x18u) - 1u);
}
