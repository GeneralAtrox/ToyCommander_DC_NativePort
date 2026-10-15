#include "tc_rt.h"

static f32 scale_if_negative(f32 x)
{
    if (0.0f > x) {
        x = x * rdf32(0x8c03652c);
    }
    return x;
}

void fn_8c036434(s32 param_1, f32 param_fr4)
{
    TcArgs args = {0};
    u32 r12 = (u32)param_1;
    u32 r15 = 0x8cffdfcc; /* 0x8cffe000 - 16 (4 pushes) - 0x24 (frame) */
    u32 r11 = rd32(r12 + 0x108);
    u32 r13 = rd32(r12 + 0x10c);
    f32 fr4 = param_fr4;

    args.r[0] = r15;
    args.r[1] = r11;
    tc_call(0x8c062e1e, &args);

    args.r[0] = r11 + 0xa8;
    args.r[1] = r15 + 0x18;
    tc_call(0x8c0612cc, &args);

    if ((s32)rd32(r13 + 0x144) > 0 || rdf32(r13 + 0x17c) != 0.0f) {
        args.r[0] = r13 + 0x174;
        fr4 = scale_if_negative(tc_callf(0x8c01491e, &args));
    }

    args.r[0] = r12;
    args.fr[0] = fr4;
    tc_call(0x8c039c0e, &args);
}
