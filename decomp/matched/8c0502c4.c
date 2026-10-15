#include "tc_rt.h"

/* Fills the callee's stack words s[0..7] from the words at @(0,r15)..@(28,r15). */
static void fill_stack_words(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c0502c4(s32 param_1, u32 param_2, u32 param_3)
{
    u32 base = (u32)param_1;
    u32 sp = 0x8cffdfdc; /* r15 after the prologue (saved registers sit above it) */
    u32 cur;
    u32 next;
    u32 i = 0;
    u32 done;
    u32 ret;
    TcArgs jsr_args = {0};
    TcArgs bsr_args = {0};

    wr32(sp, param_2);
    wr32(sp + 4, param_3);
    cur = base + 8;

    while (i < rd32(base + 4)) {
        next = rd32(cur) + cur;
        cur += 12;
        done = 0;
        while (done == 0) {
            jsr_args.r[0] = base;
            jsr_args.r[1] = i;
            jsr_args.r[2] = cur;
            jsr_args.r[3] = rd32(sp + 4);
            fill_stack_words(&jsr_args, sp);
            tc_call(rd32(sp), &jsr_args);

            ret = rd32(cur);
            if (ret == 202 || ret == 200 || ret == 203 || ret == 100) {
                bsr_args.r[0] = ret;
                fill_stack_words(&bsr_args, sp);
                cur += tc_call(0x8c04ffe4, &bsr_args);
                done = (cur >= next) ? 1 : 0;
            } else {
                done = 1;
            }
        }
        i += 1;
        cur = next;
    }
}
