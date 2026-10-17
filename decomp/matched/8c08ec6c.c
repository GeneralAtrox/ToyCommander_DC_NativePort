#include "tc_rt.h"

/* Builds the argument block for a call: r4..r7 set, no FP or stack arguments. */
static TcArgs make_args(u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs t;
    int i;

    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    for (i = 0; i < 8; i++) {
        t.fr[i] = 0.0f;
        t.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        t.rlo[i] = 0;
    }
    return t;
}

s32 fn_8c08ec6c(u32 param_1, u32 param_2)
{
    /* r15 at entry is 0x8cffe000; the prologue pushes 5 registers (0x14) and PR (0x4)
       and subtracts 0x10, so the frame base is 0x8cffe000 - 0x28. */
    u32 frame = 0x8cffdfd8u;
    TcArgs args;
    u32 ret;
    u32 r12;
    s32 r13;

    args = make_args(rd32(param_1 + 0x6cu), frame + 4u, 0xcu, 0u);
    ret = tc_call(0x8c097186u, &args);
    if (ret != 0xcu) {
        return -3;
    }
    if (rd32(frame + 4u) != 0x46464952u) {
        return -5;
    }
    if (rd32(frame + 0xcu) != 0x20495641u) {
        return -7;
    }

    wr32(param_1 + 0xb8u, 0xffffffffu);
    wr32(param_1 + 0xb4u, 0xffffffffu);
    wr32(param_1, rd32(frame + 8u));

    if (param_2 == 0u) {
        args = make_args(0x4000u, 1u, 0u, 0u);
        r12 = tc_call(0x8c04c164u, &args);
    } else {
        wr32(param_1 + 0xc0u, param_2);
        wr32(param_2, param_1);
        r12 = rd32(param_2 + 8u);
    }

    if (r12 == 0u) {
        return -8;
    }

    for (;;) {
        args = make_args(param_1, frame, r12, 0x4000u);
        r13 = (s32)tc_call(0x8c08ea7cu, &args);
        if (r13 > 0) {
            u32 r;
            args = make_args(param_1, rd32(frame), r12, (u32)r13);
            r = tc_call(0x8c08e6eau, &args);
            if (r == 0u) {
                continue;
            }
        }
        break;
    }

    wr32(param_1 + 0xc8u, (u32)r13);

    if (param_2 == 0u) {
        args = make_args(r12, 0u, 0u, 0u);
        (void)tc_call(0x8c04c1beu, &args);
    }

    if (r13 >= 0) {
        return 0;
    }
    return r13;
}
