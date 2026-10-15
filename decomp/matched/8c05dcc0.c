#include "tc_rt.h"

/* fsqrt FR3 (single precision, correctly rounded). */
f32 sqrtf(f32 x);

f32 fn_8c05dcc0(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    TcArgs args;
    f32 global_val;
    f32 fr4_slot;
    f32 sqrt_fr5;

    /* Frame slot at r15+4 holds fr4 until the non-equal path overwrites it. */
    global_val = rdf32(0x8c0a0ee4u);
    fr4_slot = param_fr4;

    if (param_fr4 == global_val) {
        args.r[0] = param_r4;
        args.r[1] = param_r5;
        args.r[2] = param_r6;
        args.r[3] = 0;
        args.fr[0] = 0.0f;
        args.fr[1] = param_fr5;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        (void)tc_call(0x8c05d524u, &args);
    } else {
        sqrt_fr5 = sqrtf(param_fr5);
        fr4_slot = param_fr4 - sqrt_fr5;

        args.r[0] = param_r4;
        args.r[1] = param_r6;
        args.r[2] = param_r6;
        args.r[3] = 0;
        args.fr[0] = fr4_slot;
        args.fr[1] = param_fr5;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        (void)tc_call(0x8c05d54cu, &args);

        args.r[0] = param_r4;
        args.r[1] = param_r5;
        args.r[2] = param_r6;
        args.r[3] = 0;
        (void)tc_call(0x8c05d586u, &args);
    }

    return fr4_slot;
}
