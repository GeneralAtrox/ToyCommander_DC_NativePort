#include "tc_rt.h"

/* Callees: the argument registers are set as the original sets them before each jsr. */

static void call_8c0553fc(u32 r4v)
{
    TcArgs args = {0};

    args.r[0] = r4v;
    (void)tc_call(0x8c0553fcu, &args);
}

static f32 call_8c068140(f32 fr4v)
{
    TcArgs args = {0};

    args.fr[0] = fr4v;
    return tc_callf(0x8c068140u, &args);
}

/* r15v is r15 at the call, after the pushed s0 word; s[] are the words at r15v. */
static void call_8c0583a6(u32 r15v, u32 r4v, u32 r5v, u32 r6v, u32 r7v)
{
    TcArgs args = {0};
    u32 i;

    args.r[0] = r4v;
    args.r[1] = r5v;
    args.r[2] = r6v;
    args.r[3] = r7v;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(r15v + 4u * i);
    }
    (void)tc_call(0x8c0583a6u, &args);
}

void fn_8c051b14(s32 param_r4, u32 param_s0, u32 param_s1, u32 param_s2, u32 param_s3, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7, f32 param_fr8, f32 param_fr9, f32 param_fr10, f32 param_fr11)
{
    u32 r4 = (u32)param_r4;
    /* r15 after the prologue: entry r15 is 0x8cffe000 and the frame is 0x90 bytes below it.
     * The stack params s0..s3 are read from memory through r15 (as the original does), so the
     * param_s* values are not used directly. The saved-register pushes at entry are not reproduced. */
    u32 r15 = 0x8cffdf70u;
    u32 r6;
    u32 a;
    u32 vec;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;

    (void)param_s0;
    (void)param_s1;
    (void)param_s2;
    (void)param_s3;

    /* Spill fr4..fr11 into the frame. */
    wrf32(r15 + 0x48u, param_fr4);
    wrf32(r15 + 0x4cu, param_fr5);
    wrf32(r15 + 0x50u, param_fr6);
    wrf32(r15 + 0x58u, param_fr7);
    wrf32(r15 + 0x60u, param_fr8);
    wrf32(r15 + 0x5cu, param_fr9);
    wrf32(r15 + 0x44u, param_fr10);
    wrf32(r15 + 0x54u, param_fr11);

    if (r4 == 0) {
        return;
    }

    r6 = rd32(r4 + 0x34u);
    if (r6 != 0u) {
        wr32(0x8c0fc5c8u, r4);
        call_8c0553fc(0x8c0fc5bcu);
        a = 0x8c0a77a4u;
    } else {
        wr32(0x8c0fc548u, r4);
        call_8c0553fc(0x8c0fc53cu);
        a = 0x8c0a77a0u;
    }

    f3 = rdf32(a);
    wrf32(r15 + 0x0u, f3);

    /* Four calls to 8c068140: each argument is a spilled fr value + the literal-pool float at 0x8c051d50. */
    f3 = rdf32(0x8c051d50u);
    f4 = rdf32(r15 + 0x48u);
    f4 = f4 + f3;
    wrf32(r15 + 0x34u, call_8c068140(f4));

    f3 = rdf32(0x8c051d50u);
    f4 = rdf32(r15 + 0x4cu);
    f4 = f4 + f3;
    wrf32(r15 + 0x38u, call_8c068140(f4));

    f3 = rdf32(0x8c051d50u);
    f4 = rdf32(r15 + 0x50u);
    f4 = f4 + f3;
    wrf32(r15 + 0x3cu, call_8c068140(f4));

    f3 = rdf32(0x8c051d50u);
    f4 = rdf32(r15 + 0x58u);
    f4 = f4 + f3;
    wrf32(r15 + 0x40u, call_8c068140(f4));

    /* Build the two vectors in the frame and call 8c0583a6 with pointers into it. */
    f4 = rdf32(r15 + 0x5cu);
    f5 = rdf32(r15 + 0x60u);
    f3 = rdf32(r15 + 0x0u);
    vec = r15 + 0x6cu;
    wrf32(r15 + 0x1cu, f3);
    f3 = rdf32(r15 + 0x38u);
    wrf32(r15 + 0x20u, f3);
    f3 = rdf32(r15 + 0x34u);
    wrf32(r15 + 0x24u, f3);
    f3 = 0.0f;
    wrf32(vec, f3);
    f2 = rdf32(r15 + 0x24u);
    wrf32(vec + 0x4u, f2);
    f3 = rdf32(r15 + 0x20u);
    wrf32(vec + 0x8u, f3);
    f3 = rdf32(r15 + 0x1cu);
    wrf32(vec + 0xcu, f3);
    wrf32(r15 + 0x64u, f5);
    wrf32(r15 + 0x68u, f4);

    /* push r10 (0xe0000000) as stack arg s0, then call 8c0583a6 */
    r15 = r15 - 0x4u;
    wr32(r15, 0xe0000000u);
    call_8c0583a6(r15, r15 + 0x70u, r15 + 0x68u, 0xffffffffu, 0xff000000u);

    f4 = rdf32(r15 + 0x58u);
    f5 = rdf32(r15 + 0x48u);
    f3 = rdf32(r15 + 0x4u);
    wrf32(r15 + 0xcu, f3);
    f3 = rdf32(r15 + 0x3cu);
    wrf32(r15 + 0x34u, f3);
    f3 = rdf32(r15 + 0x40u);
    wrf32(r15 + 0x8u, f3);
    f3 = 0.0f;
    wrf32(vec, f3);
    f2 = rdf32(r15 + 0x8u);
    wrf32(vec + 0x4u, f2);
    f3 = rdf32(r15 + 0x34u);
    wrf32(vec + 0x8u, f3);
    f3 = rdf32(r15 + 0xcu);
    wrf32(vec + 0xcu, f3);
    wrf32(r15 + 0x68u, f5);
    wrf32(r15 + 0x6cu, f4);

    r15 = r15 - 0x4u;
    wr32(r15, 0xe0000000u);
    call_8c0583a6(r15, r15 + 0x74u, r15 + 0x6cu, 0xffffffffu, 0xff000000u);

    f5 = rdf32(r15 + 0xa4u);
    f4 = rdf32(r15 + 0xa0u);
    f3 = rdf32(r15 + 0x8u);
    wrf32(r15 + 0x20u, f3);
    f3 = rdf32(r15 + 0x48u);
    wrf32(r15 + 0x30u, f3);
    f3 = rdf32(r15 + 0x3cu);
    wrf32(r15 + 0x34u, f3);
    f3 = 0.0f;
    wrf32(vec, f3);
    f2 = rdf32(r15 + 0x34u);
    wrf32(vec + 0x4u, f2);
    f3 = rdf32(r15 + 0x30u);
    wrf32(vec + 0x8u, f3);
    f3 = rdf32(r15 + 0x20u);
    wrf32(vec + 0xcu, f3);
    wrf32(r15 + 0x6cu, f4);
    wrf32(r15 + 0x70u, f5);

    r15 = r15 - 0x4u;
    wr32(r15, 0xe0000000u);
    call_8c0583a6(r15, r15 + 0x78u, r15 + 0x70u, 0xffffffffu, 0xff000000u);

    f5 = rdf32(r15 + 0xa0u);
    f4 = rdf32(r15 + 0x9cu);
    f3 = rdf32(r15 + 0xcu);
    wrf32(r15 + 0x20u, f3);
    f3 = rdf32(r15 + 0x4cu);
    wrf32(r15 + 0x1cu, f3);
    f3 = rdf32(r15 + 0x48u);
    wrf32(r15 + 0x18u, f3);
    f3 = 0.0f;
    wrf32(vec, f3);
    f2 = rdf32(r15 + 0x18u);
    wrf32(vec + 0x4u, f2);
    f3 = rdf32(r15 + 0x1cu);
    wrf32(vec + 0x8u, f3);
    f3 = rdf32(r15 + 0x20u);
    wrf32(vec + 0xcu, f3);
    wrf32(r15 + 0x70u, f4);
    wrf32(r15 + 0x74u, f5);

    r15 = r15 - 0x4u;
    wr32(r15, 0xf0000000u);
    call_8c0583a6(r15, r15 + 0x7cu, r15 + 0x74u, 0xffffffffu, 0xff000000u);
}
