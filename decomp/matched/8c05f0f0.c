#include "tc_rt.h"

/* The original reserves 0x34 bytes below the entry r15: seven saved registers
 * (r8-r13, PR) and a 0x18-byte block of locals. The saved-register slots hold
 * caller values that are never read here, so only the frame addresses that are
 * passed to callees and the stack arguments are modelled. */
u32 fn_8c05f0f0(u32 param_1, u32 param_2)
{
    TcArgs args = {{0}};
    u32 sp = 0x8cffe000u - 0x34u;
    u32 a = param_1;
    u32 b = param_2;
    u32 pa = rd32(a) + 4u;
    u32 pb = rd32(b) + 4u;
    u32 ret;

    args.r[0] = sp + 0xcu;
    args.r[1] = pa;
    args.r[2] = a + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = sp;
    args.r[1] = pb;
    args.r[2] = b + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = sp + 0xcu;
    args.r[1] = sp;
    args.fr[0] = rdf32(pa + 0xcu);
    args.fr[1] = rdf32(pb + 0xcu);
    ret = tc_call(0x8c07eadc, &args);
    if (ret == 0) {
        return 0;
    }

    args.r[0] = sp + 0xcu;
    args.r[1] = pa + 0x10u;
    args.r[2] = a + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = sp;
    args.r[1] = pb + 0x10u;
    args.r[2] = b + 4u;
    tc_call(0x8c05d566u, &args);

    /* stack arguments: s1 = sp at @(-4), s0 = pb + 0x40 at @(-8) */
    wr32(sp - 4u, sp);
    wr32(sp - 8u, pb + 0x40u);

    args.r[0] = pa + 0x1cu;
    args.r[1] = pa + 0x40u;
    args.r[2] = sp + 0xcu;
    args.r[3] = pb + 0x1cu;
    args.s[0] = pb + 0x40u;
    args.s[1] = sp;
    ret = tc_call(0x8c07d854, &args);

    if (ret == 0) {
        return 1;
    }
    return 0;
}
