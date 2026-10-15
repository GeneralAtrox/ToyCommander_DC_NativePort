#include "tc_rt.h"

/* Copies 12 words (0x30 bytes) of guest memory from src to dst, two words at a time as the original does. */
static void copy_48(u32 dst, u32 src)
{
    u32 k;
    u32 lo;
    u32 hi;

    for (k = 0; k < 0x30u; k += 8u) {
        hi = rd32(src + k + 4u);
        lo = rd32(src + k);
        wr32(dst + k, lo);
        wr32(dst + k + 4u, hi);
    }
}

/* Sets r4..r7, clears fr4..fr11, and loads the stack words @(0..28,r15) from frame. */
static void set_args(TcArgs *args, u32 frame, u32 a0, u32 a1, u32 a2, u32 a3)
{
    u32 i;

    args->r[0] = a0;
    args->r[1] = a1;
    args->r[2] = a2;
    args->r[3] = a3;
    for (i = 0; i < 8u; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(frame + 4u * i);
    }
}

s32 fn_8c03b938(s32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 0x1c (7 pushes) - 0x78 (locals). */
    u32 frame = 0x8cffdf6cu;
    u32 p = (u32)param_2;
    u32 r9 = 0u;
    u32 r8;
    u32 r10;
    u32 r11;
    u32 r13;
    u32 p2;
    u32 iret;
    f32 fret;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    TcArgs args;

    if (rd32(rd32(0x8c0c78a0u) + 0x224u) == 0u) {
        return 0;
    }
    r13 = rd32(rd32(p + 0x10cu) + 0x20cu);
    if (r13 == 0u) {
        return 0;
    }

    copy_48(frame + 0x48u, rd32(p + 0x108u));
    r11 = rd32(rd32(p + 0x100u));

    if (r11 == 0xbu || r11 == 0xcu) {
        copy_48(frame + 0x18u, frame + 0x48u);
        set_args(&args, frame, frame + 0x18u, 0x4000u, 0u, 0u);
        (void)tc_call(0x8c062c48u, &args);
    }

    fr4 = rdf32(rd32(r13 + 0x4cu) + 4u);
    fr3 = fr4;
    fr3 = fr3 * fr4;
    wrf32(frame + 8u, fr3);
    r10 = rd32(rd32(0x8c0c78a0u) + 0x21cu);

    while (r10 != 0u) {
        r8 = rd32(r10 + 0x10cu);
        if ((rd32(r10 + 0x64u) & 2u) == 0u && rd32(r8 + 0x114u) != 0u && rd32(r8 + 0x118u) == 0u) {
            p2 = rd32(r10 + 0x108u);
            wr32(frame, p2);
            fr9 = rdf32(p2 + 0x24u);
            fr7 = rdf32(frame + 0x6cu);
            fr8 = rdf32(p2 + 0x28u);
            fr6 = rdf32(frame + 0x70u);
            fr9 = fr9 - fr7;
            fr5 = rdf32(p2 + 0x2cu);
            fr4 = rdf32(frame + 0x74u);
            fr8 = fr8 - fr6;
            fr5 = fr5 - fr4;
            wrf32(frame + 0x14u, fr5);
            wrf32(frame + 0x10u, fr8);
            wrf32(frame + 0xcu, fr9);

            set_args(&args, frame, frame + 0xcu, frame + 0x10u, frame + 0x74u, frame + 0xcu);
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            args.fr[3] = fr7;
            args.fr[4] = fr8;
            args.fr[5] = fr9;
            fret = tc_callf(0x8c0612e4u, &args);
            wrf32(frame + 4u, fret);
            fr3 = rdf32(frame + 8u);

            if (fr3 > fret) {
                set_args(&args, frame, frame + 0x48u, rd32(frame) + 0x24u, 0x2aaau, 0u);
                iret = tc_call(0x8c0423b4u, &args);
                if (iret != 0u) {
                    wrf32(frame + 8u, rdf32(frame + 4u));
                    r9 = r10;
                } else if (r11 == 0xbu || r11 == 0xcu) {
                    set_args(&args, frame, frame + 0x18u, rd32(frame) + 0x24u, 0x3333u, 0u);
                    iret = tc_call(0x8c0423b4u, &args);
                    if (iret != 0u) {
                        r9 = r10;
                        wrf32(frame + 8u, rdf32(frame + 4u));
                    }
                }
            }
        }
        r10 = rd32(r8 + 0x120u);
    }

    return (s32)r9;
}
