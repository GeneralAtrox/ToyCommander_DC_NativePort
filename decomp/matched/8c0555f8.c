#include "tc_rt.h"

/* Fills every TcArgs field. fr[2..7] are not used by any call here, so they are zero. */
static void set_args(TcArgs *a, u32 r4, u32 r5, f32 fr4, f32 fr5)
{
    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = 0;
    a->r[3] = 0;
    a->fr[0] = fr4;
    a->fr[1] = fr5;
    a->fr[2] = 0.0f;
    a->fr[3] = 0.0f;
    a->fr[4] = 0.0f;
    a->fr[5] = 0.0f;
    a->fr[6] = 0.0f;
    a->fr[7] = 0.0f;
}

u32 fn_8c0555f8(u32 param_r5, f32 param_fr4, f32 param_fr5, u32 param_r4)
{
    /* r15 after the prologue: the original 0x20-byte frame, kept in guest memory.
     * The stack pointer is not an input; this is the fixed value the original runs with. */
    u32 sp = 0x8cffdfd8u;
    u32 r13;
    u32 r4;
    u32 r5;
    u32 ret;
    u32 slot;
    TcArgs args;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    wrf32(sp + 4, param_fr4);
    wrf32(sp, param_fr5);

    if (param_r5 != 0) {
        r13 = param_r5;
    } else {
        r13 = 0x8c0fc5dcu;
    }

    fr3 = rdf32(sp + 4);
    wrf32(r13 + 0x81c, fr3);
    fr3 = rdf32(sp);
    wrf32(r13 + 0x820, fr3);

    set_args(&args, param_r4, 1, 0.0f, 0.0f);
    ret = tc_call(0x8c05650e, &args);
    wr32(r13, ret);
    if (ret == 0) {
        return 0;
    }

    r4 = rd32(r13);
    if (r4 != 0) {
        r5 = rd32(r4 + 0x34);
    } else {
        r5 = 0;
    }

    if (r5 != 0) {
        r5 = rd32(r13);
        set_args(&args, r13 + 4, r5, 0.0f, 0.0f);
        (void)tc_call(0x8c0552ec, &args);
        wr8(r13 + 0xe, (u8)(rd8(r13 + 0xe) & 0xef));
    } else {
        r5 = rd32(r13);
        set_args(&args, r13 + 4, r5, 0.0f, 0.0f);
        (void)tc_call(0x8c05518e, &args);
    }

    wr8(r13 + 0xd, (u8)(rd8(r13 + 0xd) & 0x9f));

    r4 = rd32(r13);
    if (r4 != 0) {
        fr5 = rdf32(r4 + 0x2c);
    } else {
        fr5 = 0.0f;
    }
    r4 = rd32(r13);
    if (r4 != 0) {
        fr4 = rdf32(r4 + 0x28);
    } else {
        fr4 = 0.0f;
    }

    set_args(&args, sp + 8, r5, fr4, fr5);
    (void)tc_call(0x8c056268, &args);

    fr3 = rdf32(sp + 0x18);
    fr2 = rdf32(sp + 4);
    fr2 = fr2 * fr3;
    wrf32(r13 + 0x814, fr2);

    fr2 = rdf32(sp);
    fr3 = rdf32(sp + 0x1c);
    fr2 = fr2 * fr3;
    wrf32(r13 + 0x818, fr2);

    fr4 = rdf32(sp + 8);
    fr5 = rdf32(sp + 0xc);
    fr6 = 1.0f;
    r4 = 0;
    r5 = 256;

    for (;;) {
        slot = r13 + 0x14 + (r4 << 3);
        wrf32(slot, fr4);
        wrf32(slot + 4, fr5);

        fr7 = rdf32(r13 + 0x814);
        fr2 = rdf32(sp + 0x18);
        fr4 = fr4 + fr7;
        fr2 = fr2 + fr6;
        fr3 = fr4;
        fr3 = fr3 + fr7;

        if (fr3 > fr2) {
            fr4 = rdf32(sp + 8);
            fr7 = rdf32(r13 + 0x818);
            fr5 = fr5 + fr7;

            /* r6 = 255 is the bound here. */
            if (!((s32)r4 >= 255)) {
                fr3 = fr5;
                fr3 = fr3 + fr7;
                fr2 = rdf32(sp + 0x14);
                if (fr3 > fr2) {
                    return 0;
                }
            }
        }

        r4 = r4 + 1;
        if ((s32)r4 >= (s32)r5) {
            return 1;
        }
    }
}
