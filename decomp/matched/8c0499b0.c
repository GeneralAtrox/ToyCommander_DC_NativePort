#include "tc_rt.h"

f32 fn_8c0499b0(u32 param_r4, s32 param_r5)
{
    u32 frame = 0x8cffdfc4u;
    u32 q = (u32)param_r5;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    u32 r0, r1, r2;
    u8 flag;

    wr32(frame + 8, param_r4);
    fr7 = rdf32(param_r4);
    fr9 = rdf32(q + 0x28);
    fr6 = rdf32(param_r4 + 4);
    fr8 = rdf32(q + 0x2c);
    fr9 = fr9 - fr7;
    fr4 = rdf32(param_r4 + 8);
    fr5 = rdf32(q + 0x30);
    fr8 = fr8 - fr6;
    fr5 = fr5 - fr4;
    wrf32(frame + 0x30, fr5);
    wrf32(frame + 0x2c, fr8);
    wrf32(frame + 0x28, fr9);

    args.r[0] = frame + 0x28;
    args.r[1] = frame + 0x2c;
    args.r[2] = param_r4 + 8;
    args.r[3] = frame + 0x28;
    fr0 = tc_callf(0x8c0612e4u, &args);
    wrf32(frame + 4, fr0);

    fr3 = rdf32(0x8c049b30u);
    if (fr3 > fr0) {
        return 1.0f;
    }

    flag = rd8(q + 0x4c);
    if (flag != 0 && flag != 1) {
        return 0.0f;
    }

    fr3 = rdf32(frame + 4);
    fr3 = sh4_fsrra(fr3);
    wrf32(frame, fr3);
    fr5 = rdf32(frame + 0x28);
    fr5 = fr5 * fr3;
    fr6 = rdf32(frame + 0x2c);
    fr4 = rdf32(frame + 0x30);
    fr6 = fr6 * fr3;
    fr4 = fr4 * fr3;
    wrf32(frame + 0x30, fr4);
    wrf32(frame + 0x2c, fr6);
    wrf32(frame + 0x28, fr5);

    r2 = rd32(frame + 8);
    r0 = rd32(r2 + 4);
    r1 = rd32(r2);
    wr32(frame + 0x1c, r1);
    wr32(frame + 0x20, r0);
    r1 = rd32(r2 + 8);
    wr32(frame + 0x24, r1);

    fr3 = rdf32(0x8c049b34u);
    fr2 = rdf32(q + 0x5c);
    fr2 = fr2 * fr3;
    fr9 = rdf32(frame + 0x28);
    fr7 = rdf32(frame + 0x1c);
    fr8 = rdf32(frame + 0x2c);
    fr6 = rdf32(frame + 0x20);
    fr10 = -fr2;
    fr0 = fr10;
    fr7 = fr0 * fr9 + fr7;
    fr4 = rdf32(frame + 0x30);
    fr6 = fr0 * fr8 + fr6;
    fr5 = rdf32(frame + 0x24);
    fr5 = fr0 * fr4 + fr5;
    wrf32(frame + 0x24, fr5);
    wrf32(frame + 0x20, fr6);
    wrf32(frame + 0x1c, fr7);

    fr8 = rdf32(q + 0xc);
    fr6 = rdf32(frame + 0x1c);
    fr9 = rdf32(q + 0x10);
    fr7 = rdf32(frame + 0x20);
    fr4 = rdf32(q + 0x14);
    fr5 = rdf32(frame + 0x24);
    fr5 = fr5 - fr4;
    fr6 = fr6 - fr8;
    fr7 = fr7 - fr9;
    wrf32(frame + 0x24, fr5);
    wrf32(frame + 0x20, fr7);
    wrf32(frame + 0x1c, fr6);

    args.r[0] = frame + 0x10;
    args.r[1] = frame + 0x1c;
    args.r[2] = frame + 0x28;
    args.r[3] = q + 0x4c;
    fr0 = tc_callf(0x8c05dd10u, &args);

    fr10 = fr0;
    fr7 = rdf32(frame + 0x10);
    fr8 = rdf32(q + 0xc);
    fr5 = rdf32(frame + 0x14);
    fr9 = rdf32(q + 0x10);
    fr7 = fr7 + fr8;
    fr4 = rdf32(q + 0x14);
    fr5 = fr5 + fr9;
    fr6 = rdf32(frame + 0x18);
    fr6 = fr6 + fr4;
    wrf32(frame + 0x18, fr6);
    wrf32(frame + 0x14, fr5);
    wrf32(frame + 0x10, fr7);
    fr3 = rdf32(0x8c0a0ee4u);
    if (fr10 == fr3) {
        return 0.0f;
    }

    args.r[0] = q + 0x28;
    args.r[1] = frame + 0x10;
    args.r[2] = frame + 0x10;
    args.r[3] = q + 0x4c;
    fr0 = tc_callf(0x8c061378u, &args);
    fr0 = sh4_fsrra(fr0);
    fr5 = 1.0f;
    fr4 = fr5;
    wrf32(frame + 0xc, fr0);
    fr2 = rdf32(frame + 4);
    fr3 = rdf32(frame);
    fr1 = fr0;
    fr2 = fr2 * fr3;
    fr2 = fr2 * fr1;
    fr4 = fr4 - fr2;
    if (fr4 > fr5) {
        fr4 = fr5;
    } else {
        fr2 = 0.0f;
        if (fr2 > fr4) {
            fr4 = fr2;
        }
    }
    return fr4;
}
