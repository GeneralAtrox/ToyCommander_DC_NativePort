#include "tc_rt.h"

/* Fills the callee's stack words s[0..7] from the words at @(0..28,sp) at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

f32 fn_8c015470(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    /* r15 at entry is 0x8cffe000; the frame is 0x40 bytes below it.
     * The entry saves of r13 and PR at sp-4 and sp-8 are not reproduced:
     * their values are caller state that this signature does not carry. */
    u32 sp = 0x8cffe000u;
    u32 fp = sp - 0x40u;
    u32 p = (u32)param_r4;
    u32 gp = 0x8c0c6c4cu;
    u32 r6;
    u32 r5;
    u8 b;
    u8 x;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    TcArgs args = {{0}, {0}, {0}};

    if (p == 0) {
        fr0 = 0.0f;
        return fr0;
    }

    fr3 = rdf32(p + 0x28u);
    wrf32(fp + 0x0cu, fr3);
    r6 = rd32(p + 0x34u);

    if (r6 != 0) {
        fr6 = rdf32(0x8c0a77a4u);
    } else {
        fr6 = rdf32(0x8c0a77a0u);
    }

    fr1 = param_fr5;
    fr3 = rdf32(0x8c015540u);
    fr6 = fr6 - fr3;
    fr3 = param_fr4;
    wrf32(fp + 0x00u, fr6);
    fr2 = rdf32(fp + 0x0cu);
    fr1 = fr1 + fr2;
    fr3 = fr3 + fr2;
    wrf32(fp + 0x10u, fr1);
    wrf32(fp + 0x14u, fr3);
    wrf32(fp + 0x04u, param_fr5);
    wrf32(fp + 0x08u, param_fr4);

    b = rd8(gp);
    wr8(gp, (u8)(b | 0x08u));
    wr32(gp + 0x0cu, p);
    r5 = rd32(p + 0x34u);

    if (r5 != 0) {
        x = (u8)(rd8(gp + 0x0au) & 0xf7u);
    } else {
        x = (u8)(rd8(gp + 0x0au) | 0x08u);
    }
    wr8(gp + 0x0au, x);

    fr4 = 1.0f;
    fr5 = 1.0f;
    fr4 = fr4 + fr4;

    if ((x & 0x04u) == 0) {
        wrf32(fp + 0x1cu, fr5);
    } else {
        wrf32(fp + 0x1cu, fr4);
    }

    if ((x & 0x02u) == 0) {
        wrf32(fp + 0x18u, fr5);
    } else {
        wrf32(fp + 0x18u, fr4);
    }

    /* jsr 0x8c0553fc with r4 = gp */
    args.r[0] = gp;
    set_stack_args(&args, fp);
    tc_call(0x8c0553fcu, &args);

    wrf32(fp + 0x28u, 0.0f);
    fr2 = rdf32(fp + 0x08u);
    wrf32(fp + 0x2cu, fr2);
    fr5 = 0.0f;
    fr3 = rdf32(fp + 0x04u);
    wrf32(fp + 0x30u, fr3);
    fr3 = rdf32(fp + 0x00u);
    fr4 = 0.0f;
    wrf32(fp + 0x34u, fr3);
    wrf32(fp + 0x20u, fr5);
    wrf32(fp + 0x24u, fr4);

    /* push 0xe0000000 as the 5th argument, then jsr 0x8c0583a6 */
    wr32(fp - 4u, 0xe0000000u);
    args.r[0] = fp + 0x28u;
    args.r[1] = fp + 0x20u;
    args.r[2] = 0xffffffffu;
    args.r[3] = 0xff000000u;
    set_stack_args(&args, fp - 4u);
    tc_call(0x8c0583a6u, &args);

    fr6 = rdf32(fp + 0x00u);
    fr7 = rdf32(fp + 0x1cu);
    fr5 = rdf32(fp + 0x04u);
    fr8 = 0.0f;
    fr4 = rdf32(fp + 0x14u);
    args.r[0] = 0xffffffffu;
    args.r[1] = 0xff000000u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    set_stack_args(&args, fp);
    tc_call(0x8c014d84u, &args);

    fr6 = rdf32(fp + 0x00u);
    fr8 = rdf32(fp + 0x18u);
    fr5 = rdf32(fp + 0x10u);
    fr7 = 0.0f;
    fr4 = rdf32(fp + 0x08u);
    args.r[0] = 0xffffffffu;
    args.r[1] = 0xff000000u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    set_stack_args(&args, fp);
    tc_call(0x8c014d84u, &args);

    fr6 = rdf32(fp + 0x00u);
    fr8 = rdf32(fp + 0x18u);
    fr7 = rdf32(fp + 0x1cu);
    fr5 = rdf32(fp + 0x10u);
    fr4 = rdf32(fp + 0x14u);
    args.r[0] = 0xffffffffu;
    args.r[1] = 0xff000000u;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    set_stack_args(&args, fp);
    tc_call(0x8c014dc4u, &args);

    fr3 = rdf32(0x8c015804u);
    fr0 = rdf32(fp + 0x0cu);
    fr0 = fr0 + fr3;
    return fr0;
}
