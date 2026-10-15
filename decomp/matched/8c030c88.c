#include "tc_rt.h"

/* Fills the callee stack arguments s[0..7] = words at @(0..28,r15) at the call. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 k;
    for (k = 0; k < 8u; k = k + 1u) {
        a->s[k] = rd32(sp + 4u * k);
    }
}

void fn_8c030c88(void)
{
    TcArgs a = {0};
    /* Entry r15 is not visible from C; frame base = entry r15 - 0x48 (saved r13, PR and 0x40 frame). */
    u32 frame = 0x8cffe000u - 0x48u;
    u32 sp;
    u32 idx = 0u;
    u32 found = 0u;

    while (idx < 4u) {
        if (idx * 620u + 0x8c0d5904u == rd32(0x8c0a72d4u)) {
            found = 1u;
            break;
        }
        idx = idx + 1u;
    }

    sp = frame;
    if (found != 0u) {
        sp = sp - 4u;
        wr32(sp, idx + 1u);
        sp = sp - 4u;
        wr32(sp, rd32(0x8c0d3d2cu));
        sp = sp - 4u;
        wr32(sp, 0x8c09fa6cu);

        a.r[0] = sp + 0xcu;
        a.r[1] = 620u;
        a.r[2] = 0x8c0d5904u;
        a.r[3] = 0x8c0a72d4u;
        fill_stack_args(&a, sp);
        (void)tc_call(0x8c06829cu, &a);
        sp = frame;
    }

    sp = sp - 4u;
    wr32(sp, 1u);
    sp = sp - 4u;
    wr32(sp, 0xffff6600u);

    a.r[0] = sp + 8u;
    a.r[1] = 0u;
    a.r[2] = 1u;
    a.r[3] = 0xffffe700u;
    a.fr[0] = rdf32(0x8c030d64u);
    a.fr[1] = rdf32(0x8c030d60u);
    a.fr[2] = rdf32(0x8c030d5cu);
    a.fr[3] = rdf32(0x8c030d58u);
    fill_stack_args(&a, sp);
    (void)tc_call(0x8c02872cu, &a);
}
