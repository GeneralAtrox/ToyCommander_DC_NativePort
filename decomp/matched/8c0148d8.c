#include "tc_rt.h"

/* Reinterpret the 32-bit pattern of an FPU register as f32 (fmov store + fmov.s reload). */
static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } c;
    c.u = bits;
    return c.f;
}

void fn_8c0148d8(u32 param_1, u32 param_2, f32 param_fr4)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};

    /* bsr 0x8c0148a8 with r4 = param_2 (reloaded from the stack slot) and fr4 unchanged */
    args.r[0] = param_2;
    args.fr[0] = param_fr4;
    (void)tc_call(0x8c0148a8, &args);

    /* fr4 is reloaded from the stack slot that holds fr5 (param_1); r4 = param_2 */
    args.r[0] = param_2;
    args.fr[0] = bits_to_f32(param_1);
    (void)tc_call(0x8c014878, &args);
}
