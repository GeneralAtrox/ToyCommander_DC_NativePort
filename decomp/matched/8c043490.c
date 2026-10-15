#include "tc_rt.h"

/* fabs: clears the sign bit, exactly like the SH-4 fabs instruction. */
static f32 fabs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

u32 fn_8c043490(u32 param_2, u32 param_3, u32 param_4)
{
    /* frame: r15 after the prologue. The original stores param_3 at frame+0
       and passes frame+0x10 to 0x8c062696 as its output block. */
    u32 frame = 0x8cffdfbcu;
    u32 r13;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}};

    wr32(frame, param_3);
    if (rd8(param_2) == 0) {
        r13 = param_2 + 4;
        fr7 = rdf32(param_2 + 0x14);
        fr8 = rdf32(param_3);
        fr6 = rdf32(param_2 + 0x18);
        fr9 = rdf32(param_3 + 4);
        fr8 = fr8 + fr7;
        fr4 = rdf32(param_2 + 0x1c);
        fr5 = rdf32(param_3 + 8);
        fr9 = fr9 + fr6;
        fr5 = fr5 + fr4;
        wrf32(param_4 + 0x14, fr5);
        wrf32(param_4 + 0x10, fr9);
        wrf32(param_4 + 0xc, fr8);
        args.r[0] = frame + 0x10;
        args.r[1] = r13 + 0x1c;
        args.r[2] = r13 + 0x40;
        args.r[3] = param_4 + 0xc;
        tc_call(0x8c062696u, &args);

        fr3 = rdf32(frame + 0x18);
        fr2 = rdf32(frame + 0x24);
        fr3 = fabs_f32(fr3);
        fr2 = fabs_f32(fr2);
        fr3 = fr3 + fr2;
        fr2 = rdf32(frame + 0x30);
        fr2 = fabs_f32(fr2);
        fr5 = fr3;
        fr5 = fr5 + fr2;
        fr3 = rdf32(frame + 0x14);
        fr2 = rdf32(frame + 0x20);
        fr3 = fabs_f32(fr3);
        fr2 = fabs_f32(fr2);
        fr3 = fr3 + fr2;
        fr2 = rdf32(frame + 0x2c);
        fr2 = fabs_f32(fr2);
        fr4 = fr3;
        fr4 = fr4 + fr2;
        fr3 = rdf32(frame + 0x10);
        fr2 = rdf32(frame + 0x1c);
        fr3 = fabs_f32(fr3);
        fr2 = fabs_f32(fr2);
        fr3 = fr3 + fr2;
        fr2 = rdf32(frame + 0x28);
        fr6 = fr3;
        fr2 = fabs_f32(fr2);
        fr6 = fr6 + fr2;
        wrf32(frame + 0xc, fr5);
        wrf32(frame + 8, fr4);
        wrf32(frame + 4, fr6);

        fr7 = rdf32(frame + 4);
        fr9 = rdf32(param_4 + 0xc);
        fr6 = rdf32(frame + 8);
        fr8 = rdf32(param_4 + 0x10);
        fr9 = fr9 - fr7;
        fr4 = rdf32(frame + 0xc);
        fr5 = rdf32(param_4 + 0x14);
        fr8 = fr8 - fr6;
        fr5 = fr5 - fr4;
        wrf32(param_4 + 8, fr5);
        wrf32(param_4 + 4, fr8);
        wrf32(param_4, fr9);

        fr8 = rdf32(frame + 4);
        fr6 = rdf32(param_4 + 0xc);
        fr9 = rdf32(frame + 8);
        fr5 = rdf32(param_4 + 0x10);
        fr6 = fr6 + fr8;
        fr4 = rdf32(frame + 0xc);
        fr7 = rdf32(param_4 + 0x14);
        fr5 = fr5 + fr9;
        fr7 = fr7 + fr4;
        wrf32(param_4 + 0x14, fr7);
        wrf32(param_4 + 0x10, fr5);
        wrf32(param_4 + 0xc, fr6);
        return 1;
    } else {
        if (rd8(param_2) != 1) {
            return 0;
        }
        r13 = param_2 + 4;
        fr4 = rdf32(r13 + 0xc);
        fr4 = -fr4;
        args.fr[0] = fr4;
        tc_call(0x8c063578u, &args);

        args.r[0] = rd32(frame);
        tc_call(0x8c0635e8u, &args);
        args.r[0] = r13;
        tc_call(0x8c0635e8u, &args);
        args.r[0] = param_4;
        tc_call(0x8c0635b8u, &args);

        fr3 = 1.0f;
        fr3 = fr3 + fr3;
        fr4 = rdf32(r13 + 0xc);
        fr4 = fr4 * fr3;
        args.fr[0] = fr4;
        tc_call(0x8c063578u, &args);

        args.r[0] = param_4;
        tc_call(0x8c0635e8u, &args);
        args.r[0] = param_4 + 0xc;
        tc_call(0x8c0635b8u, &args);
        return 1;
    }
}
