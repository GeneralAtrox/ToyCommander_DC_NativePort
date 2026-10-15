#include "tc_rt.h"

/* Fills the callee's stack words s[0..7] from the words at @(0..28,r15) at the call. */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

void fn_8c0163e6(u32 param_1, u32 param_2, u32 param_s0)
{
    /* r15 at entry */
    u32 sp_entry = 0x8cffe000u;
    /* r15 after sts.l PR,@-r15 and add r0 = 0xfffff7f8 (-0x808) */
    u32 frame = sp_entry - 4u - 0x808u;
    u32 r5_arg;
    u32 ret;
    u32 k;

    wr32(frame, param_1);
    wr32(frame + 4u, param_2);

    /* tst r0,#3 with r0 = sp_entry + 4: bt taken when aligned */
    if (((sp_entry + 4u) & 3u) == 0u) {
        r5_arg = sp_entry + 4u;
    } else {
        r5_arg = sp_entry + 8u;
    }

    {
        TcArgs a = {0};

        a.r[0] = frame + 0x408u;
        a.r[1] = param_s0;
        a.r[2] = r5_arg;
        fill_stack_args(&a, frame);
        ret = tc_call(0x8c0683f0u, &a);
    }

    if (ret == 0xffffffffu) {
        /* Copy the 36-byte message block from 0x8c09f678 to frame+0x408. */
        for (k = 0; k < 9; k++) {
            wr32(frame + 0x408u + 4u * k, rd32(0x8c09f678u + 4u * k));
        }
    }

    wr32(frame - 4u, frame + 0x408u);
    wr32(frame - 8u, param_2);
    wr32(frame - 12u, param_1);
    wr32(frame - 16u, 0x8c09f69cu);

    {
        TcArgs a = {0};

        a.r[0] = frame + 8u;
        fill_stack_args(&a, frame - 16u);
        tc_call(0x8c06829cu, &a);
    }

    {
        TcArgs a = {0};

        a.r[0] = rd32(0x8c0dfc74u);
        a.r[1] = frame + 8u;
        a.r[2] = 0u;
        a.r[3] = 1u;
        fill_stack_args(&a, frame - 16u);
        tc_call(0x8c0580b8u, &a);
    }

    {
        TcArgs a = {0};

        a.r[0] = 1u;
        fill_stack_args(&a, frame - 16u);
        tc_call(0x8c04ea24u, &a);
    }
}
