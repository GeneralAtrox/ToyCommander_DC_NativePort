#include "tc_rt.h"

static void load_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

f32 fn_8c0143ba(f32 param_fr4, f32 param_fr5)
{
    /* r15 = 0x8cffe000 at entry; the prologue pushes 28 bytes and adds -0x108,
     * so the frame base used by the body is 0x8cffdedc. */
    u32 sp = 0x8cffdedc;
    u32 ptr;
    u32 key;
    u32 chosen;
    u32 w0;
    u32 w1;
    f32 fr2;
    f32 fr3;
    TcArgs args = { 0 };

    wrf32(sp + 4, param_fr4);
    wrf32(sp, param_fr5);

    wr32(sp - 4, rd32(0x8c0c6c08));
    wr32(sp - 8, 0x8c09f624);

    args.fr[0] = rdf32(sp + 4);
    args.fr[1] = rdf32(sp);
    load_stack_args(&args, sp - 8);
    (void)tc_call(0x8c0531c4, &args);

    fr2 = rdf32(sp);
    fr3 = rdf32(0x8c0fcdfc);
    fr2 = fr2 + fr3;
    wrf32(sp, fr2);

    w0 = rd32(0x8c09f63c);
    w1 = rd32(0x8c09f640);
    wr32(sp + 8, w0);
    wr32(sp + 12, w1);
    wr8(sp + 16, 0);

    for (ptr = 0x8c0c6bf0; ptr < 0x8c0c6c08; ptr += 4) {
        key = rd32(ptr);
        if (key == 4) {
            chosen = 0x8c09f648;
        } else if (key == 2) {
            chosen = 0x8c09f64c;
        } else if (key == 0x400) {
            chosen = 0x8c09f650;
        } else if (key == 0x200) {
            chosen = 0x8c09f654;
        } else if (key == 0) {
            chosen = 0x8c09f658;
        } else {
            chosen = 0x8c09f65c;
        }
        args.r[0] = sp + 8;
        args.r[1] = chosen;
        load_stack_args(&args, sp);
        (void)tc_call(0x8c0682e4, &args);
    }

    wr32(sp - 4, sp + 8);
    wr32(sp - 8, 0x8c09f660);

    args.fr[0] = rdf32(sp + 4);
    args.fr[1] = rdf32(sp);
    load_stack_args(&args, sp - 8);
    (void)tc_call(0x8c0531c4, &args);

    fr2 = rdf32(sp);
    fr3 = rdf32(0x8c0fcdfc);
    fr2 = fr2 + fr3;
    wrf32(sp, fr2);
    return fr2;
}
