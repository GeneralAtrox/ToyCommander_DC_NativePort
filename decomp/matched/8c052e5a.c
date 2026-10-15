#include "tc_rt.h"

/* Stack argument words: s[i] = @(4*i, r15) at the call. */
static void fill_stack_args(TcArgs *args, u32 frame)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(frame + 4 * i);
    }
}

f32 fn_8c052e5a(u32 param_r4)
{
    /* r15 is 0x8cffe000 at entry; 4 pushes and add #-0xc give 0x8cffdfe4. */
    u32 frame = 0x8cffdfe4u;
    u32 r13 = param_r4;
    f32 fr2;
    f32 fr3;

    /* fldi0 fr3 ; fmov.s fr3,@r15 (delay slot of bt/s, runs on every path) */
    fr3 = 0.0f;
    wrf32(frame, fr3);

    if (r13 != 0 && rd8(r13) != 0) {
        do {
            TcArgs args = {0};
            args.r[0] = r13;
            args.r[1] = frame + 4;
            fill_stack_args(&args, frame);
            r13 = tc_call(0x8c052ac2u, &args);

            if ((s32)rd32(frame + 4) > 0x20) {
                TcArgs args2 = {0};
                args2.r[0] = 0;
                args2.r[1] = rd32(frame + 4);
                args2.r[2] = frame + 8;
                args2.r[3] = 0;
                fill_stack_args(&args2, frame);
                tc_call(0x8c0525eeu, &args2);
                fr3 = rdf32(frame + 8);
            } else {
                fr3 = rdf32(rd32(0x8c0fc384u) + 0x24);
            }

            fr2 = rdf32(frame);
            fr2 = fr2 + fr3;
            wrf32(frame, fr2);

            fr3 = rdf32(rd32(0x8c0fc384u) + 0x20);
            fr2 = fr2 + fr3;
            wrf32(frame, fr2);
        } while (rd8(r13) != 0);
    }

    return rdf32(frame);
}
