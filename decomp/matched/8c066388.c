#include "tc_rt.h"

/* The global at 0x8c0fd67c holds a pointer to the working block (mov.l @r11,rN). */
static u32 load_base(void)
{
    return rd32(0x8c0fd67cu);
}

void fn_8c066388(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    /* The original parks r5, r6 and fr6 in its stack frame and reloads them before the tail call.
       r15 is not a parameter, so those slots are kept in locals. */
    u32 slot_r5 = param_r5;
    u32 slot_r6 = param_r6;
    f32 slot_fr6 = param_fr6;

    u32 in_addr = (u32)param_r4;
    u32 base = 0;
    s32 count;
    u32 p;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    TcArgs args;

    /* 8c066390..8c0663ae: scale the first two floats of the block by the input value at +0xc */
    fr3 = rdf32(in_addr + 0xcu);
    fr4 = fr4 * fr3;
    fr3 = rdf32(0x8c0664f4u);
    base = load_base();
    fr4 = fr4 * fr3;
    wrf32(base + 4u, fr4);
    wrf32(base, fr4);

    /* 8c0663b0..8c0663c8: scale block[0] and block[1] by the two globals */
    base = load_base();
    fr1 = rdf32(base);
    fr2 = rdf32(0x8c0fd604u);
    fr1 = fr1 * fr2;
    wrf32(base, fr1);
    base = load_base();
    fr2 = rdf32(0x8c0fd608u);
    fr1 = rdf32(base + 4u);
    fr1 = fr1 * fr2;
    wrf32(base + 4u, fr1);

    /* 8c0663ca..8c0663d8: fsca of FPUL = 0x2000 into block[6] (sin) and block[7] (cos) */
    base = load_base();
    sh4_fsca(0x2000u, &fr0, &fr1);
    wrf32(base + 0x1cu, fr0);
    wrf32(base + 0x18u, fr1);

    /* 8c0663da..8c0663e4: block[3] = block[6] */
    base = load_base();
    fr3 = rdf32(base + 0x18u);
    wrf32(base + 0xcu, fr3);

    /* 8c0663e6..8c0663f2: block[2] = -block[7] */
    base = load_base();
    fr3 = rdf32(base + 0x1cu);
    fr3 = -fr3;
    wrf32(base + 8u, fr3);

    /* 8c0663f4..8c066410: block[6] *= block[0]; block[7] *= block[1] */
    base = load_base();
    fr7 = rdf32(base);
    fr8 = rdf32(base + 0x18u);
    fr4 = rdf32(base + 4u);
    fr6 = rdf32(base + 0x1cu);
    fr8 = fr8 * fr7;
    fr6 = fr6 * fr4;
    wrf32(base + 0x18u, fr8);
    wrf32(base + 0x1cu, fr6);

    /* 8c066412..8c066430: block[2] *= block[0]; block[3] *= block[1] */
    base = load_base();
    fr7 = rdf32(base);
    fr8 = rdf32(base + 8u);
    fr4 = rdf32(base + 4u);
    fr6 = rdf32(base + 0xcu);
    fr8 = fr8 * fr7;
    fr6 = fr6 * fr4;
    wrf32(base + 8u, fr8);
    wrf32(base + 0xcu, fr6);

    /* 8c066432..8c06644c: block[0] = in[1] - block[6]; block[1] = in[2] - block[7] */
    base = load_base();
    fr8 = rdf32(in_addr + 4u);
    fr7 = rdf32(base + 0x18u);
    fr6 = rdf32(in_addr + 8u);
    fr4 = rdf32(base + 0x1cu);
    fr8 = fr8 - fr7;
    fr6 = fr6 - fr4;
    wrf32(base, fr8);
    wrf32(base + 4u, fr6);

    /* 8c06644e..8c066464: block[6] += in[1]; block[7] += in[2] */
    base = load_base();
    fr7 = rdf32(base + 0x18u);
    fr6 = rdf32(base + 0x1cu);
    fr8 = rdf32(in_addr + 4u);
    fr4 = rdf32(in_addr + 8u);
    fr7 = fr7 + fr8;
    fr6 = fr6 + fr4;
    wrf32(base + 0x18u, fr7);
    wrf32(base + 0x1cu, fr6);

    /* 8c066466..8c066482: block[4] = in[1] - block[2]; block[5] = in[2] - block[3] */
    base = load_base();
    fr8 = rdf32(in_addr + 4u);
    fr7 = rdf32(base + 8u);
    fr6 = rdf32(in_addr + 8u);
    fr4 = rdf32(base + 0xcu);
    fr8 = fr8 - fr7;
    fr6 = fr6 - fr4;
    wrf32(base + 0x10u, fr8);
    wrf32(base + 0x14u, fr6);

    /* 8c066484..8c066496: block[2] = block[2] + in[1]; block[3] += in[2] */
    base = load_base();
    fr8 = rdf32(in_addr + 4u);
    fr6 = rdf32(base + 8u);
    fr4 = rdf32(in_addr + 8u);
    fr7 = rdf32(base + 0xcu);
    fr6 = fr6 + fr8;
    fr7 = fr7 + fr4;
    wrf32(base + 8u, fr6);

    /* 8c06649e..8c0664ac: store block[3], then load the four range limits */
    wrf32(base + 0xcu, fr7);
    fr8 = rdf32(0x8c110dfcu);
    fr6 = rdf32(0x8c110e04u);
    fr9 = rdf32(0x8c110e08u);
    fr7 = rdf32(0x8c110e00u);

    /* 8c0664aa..8c0664c8: scan four 12-byte records starting at the block */
    count = 4;
    p = load_base();
    for (;;) {
        fr4 = rdf32(p);
        p = p + 4u;
        if (!(fr8 > fr4)) {
            if (!(fr4 > fr6)) {
                fr4 = rdf32(p);
                if (!(fr7 > fr4)) {
                    if (!(fr4 > fr9)) {
                        /* 8c0664d0..8c0664e4: record the matching value, then tail call */
                        wrf32(0x8c0fc3b0u, param_fr5);
                        fr4 = slot_fr6;
                        base = load_base();
                        args.r[0] = base;
                        args.r[1] = slot_r6;
                        args.r[2] = slot_r5;
                        args.r[3] = base + 0x10u;
                        args.fr[0] = fr4;
                        args.fr[1] = param_fr5;
                        args.fr[2] = fr6;
                        args.fr[3] = fr7;
                        args.fr[4] = fr8;
                        args.fr[5] = fr9;
                        args.fr[6] = 0.0f;
                        args.fr[7] = 0.0f;
                        (void)tc_call(0x8c075898u, &args);
                        return;
                    }
                }
            }
        }
        count = count - 1;
        p = p + 8u;
        if (!(count > 0)) {
            return;
        }
    }
}
