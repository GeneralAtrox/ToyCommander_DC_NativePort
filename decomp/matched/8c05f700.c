#include "tc_rt.h"

/* Fills the call's integer and float argument registers with zero, and the
 * stack words s0..s7 with the guest words at sp+0..sp+28 as they are now. */
static void setup_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        args->r[i] = 0;
        args->rlo[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c05f700(u32 param_1, u32 param_2)
{
    TcArgs args;
    u32 sp;  /* r15 after the prologue: 0x8cffe000 - 0x1c (pushes) - 0x54 */
    u32 p1;  /* r11 */
    u32 p2;  /* r10 */
    u32 v12; /* r12: *param_2 + 4 */
    u32 v13; /* r13: *param_1 + 4 */
    u32 a;   /* r2 after add #0x28: v12 + 0x28 */
    u32 b;   /* r3 after add #0x28: v13 + 0x28 */
    u32 ret;

    sp = 0x8cffe000u - 0x1c - 0x54;
    p1 = param_1;
    p2 = param_2;
    v12 = rd32(p2) + 4;
    v13 = rd32(p1) + 4;

    setup_args(&args, sp);
    args.r[0] = sp + 0x2c;
    args.r[1] = v13;
    args.r[2] = p1 + 4;
    tc_call(0x8c05d566, &args);

    setup_args(&args, sp);
    args.r[0] = sp + 0x20;
    args.r[1] = v12;
    args.r[2] = p2 + 4;
    tc_call(0x8c05d566, &args);

    setup_args(&args, sp);
    args.r[0] = sp + 0x2c;
    args.r[1] = sp + 0x20;
    args.fr[0] = rdf32(v13 + 0xc);
    args.fr[1] = rdf32(v12 + 0xc);
    ret = tc_call(0x8c07eadc, &args);
    if (ret == 0) {
        return 0;
    }

    setup_args(&args, sp);
    args.r[0] = sp + 0x2c;
    args.r[1] = v13 + 0x10;
    args.r[2] = p1 + 4;
    tc_call(0x8c05d566, &args);

    setup_args(&args, sp);
    args.r[0] = sp + 0x20;
    args.r[1] = v13 + 0x1c;
    args.r[2] = p1 + 4;
    tc_call(0x8c05d566, &args);

    setup_args(&args, sp);
    args.r[0] = sp + 0x14;
    args.r[1] = v12 + 0x10;
    args.r[2] = p2 + 4;
    tc_call(0x8c05d566, &args);

    setup_args(&args, sp);
    args.r[0] = sp + 0x8;
    args.r[1] = v12 + 0x1c;
    args.r[2] = p2 + 4;
    tc_call(0x8c05d566, &args);

    a = v12 + 0x28;
    b = v13 + 0x28;
    wr32(sp - 4, sp + 0x8);
    wr32(sp + 0x4, a);
    wr32(sp, b);

    /* the callee's stack arguments sit at sp-4 (r15 is sp-4 at this call) */
    setup_args(&args, sp - 4);
    args.r[0] = sp + 0x38;
    args.r[1] = sp + 0x2c;
    args.r[2] = sp + 0x20;
    args.r[3] = sp + 0x14;
    args.fr[0] = rdf32(b);
    args.fr[1] = rdf32(b + 4);
    args.fr[2] = rdf32(a);
    args.fr[3] = rdf32(a + 4);
    tc_call(0x8c080938, &args);

    return (0.0f > rdf32(sp + 0x50)) ? 1u : 0u;
}
