#include "tc_rt.h"

void fn_8c03ca1a(s32 param_1, s32 param_2)
{
    TcArgs args;
    u32 base;
    u32 result;
    u32 out;
    s32 ftrc_val;
    u32 r11;
    f32 fr2;
    f32 fr3;
    s16 sub_val;
    u32 diff;
    s32 arg;

    base = rd32((u32)param_1 + 0x10c);

    args.r[0] = (u32)param_1;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    result = tc_call(0x8c0104fe, &args);
    out = result + 0x18;

    if (param_2 != 0) {
        args.r[0] = base + 0x2c0;
        args.r[1] = 0;
        args.r[2] = 0;
        args.r[3] = 0;
        result = tc_call(0x8c014aec, &args);
        wr16(out + 0x10, (u16)result);
        return;
    }

    fr3 = rdf32(0x8c03cab8);
    fr2 = rdf32(base + 0x15c);
    fr2 = fr2 * fr3;
    ftrc_val = sh4_ftrc(fr2);
    r11 = (u32)ftrc_val;

    args.r[0] = base + 0x2c0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    result = tc_call(0x8c014aec, &args);
    wr16(out + 0x10, (u16)result);

    sub_val = (s16)rd16(base + 0x2cc);
    diff = r11 - (u32)(s32)sub_val;
    arg = (s32)(s16)(u16)diff;

    args.r[0] = (u32)arg;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    result = tc_call(0x8c067f80, &args);

    args.r[0] = base + 0x2c0;
    args.r[1] = result + 0x2000;
    args.r[2] = r11;
    args.r[3] = 0;
    (void)tc_call(0x8c014a74, &args);
    return;
}
