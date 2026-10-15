#include "tc_rt.h"

/* Call block: r4, r5, fr4..fr11 (unused here), and the stack words at @(0..28,r15), sp being r15 at the call. */
static void set_args(TcArgs *args, u32 r4, u32 r5, u32 sp)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = 0u;
    args->r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c01fa0e(s32 param_1, u32 param_2)
{
    /* r15 after the prologue. The saved r10-r13 and PR slots are not modelled: their entry values are not inputs. */
    const u32 sp = 0x8cffe000u - 28u;
    u32 r12 = (u32)param_1;
    u32 r11 = (r12 - 1u) << 2;
    u32 g1;
    u32 r13;
    u32 r2;
    u32 x;
    TcArgs args;

    wr32(sp + 4u, param_2);
    g1 = rd32(0x8c0c78a0u);
    if (g1 != 0x8c0c73d8u) {
        x = 0u;
        if (r12 != 0u) {
            x = rd32(rd32(g1 + 456u) + r11);
            if (rd32(rd32(x + 256u)) != 4u) {
                return;
            }
        }
        set_args(&args, x, param_2, sp);
        (void)tc_call(0x8c027b56u, &args);
        return;
    }

    set_args(&args, 0u, param_2, sp);
    r13 = tc_call(0x8c03ffa8u, &args);
    if (r13 == 0u) {
        return;
    }

    if (r12 != 0u) {
        r12 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r11);
        if (rd32(rd32(r12 + 256u)) != 4u) {
            return;
        }
        r2 = rd32(r12 + 268u);
        wr32(sp, r2);
        set_args(&args, r13, rd32(r2 + 84u), sp);
        (void)tc_call(0x8c03e8beu, &args);
        wr32(r13 + 148u, r12);
        wr32(r13 + 152u, rd32(sp + 4u));
        return;
    }

    if (rd32(r13 + 132u) == 0u) {
        return;
    }
    wr32(r13 + 148u, 0u);
    wr32(r13 + 152u, 0u);
    set_args(&args, r13, 9000u, sp);
    (void)tc_call(0x8c03e8beu, &args);
    set_args(&args, r13, 0u, sp);
    (void)tc_call(0x8c03d3ecu, &args);
}
