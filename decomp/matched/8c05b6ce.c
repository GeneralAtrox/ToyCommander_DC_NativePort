#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + i * 4);
    }
}

static u32 call_int(u32 target, TcArgs *args, u32 sp)
{
    fill_stack_args(args, sp);
    return tc_call(target, args);
}

static f32 call_float(u32 target, TcArgs *args, u32 sp)
{
    fill_stack_args(args, sp);
    return tc_callf(target, args);
}

u32 fn_8c05b6ce(s32 param_2, s32 param_3)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 sp = 0x8cffe000 - 36;
    u32 r11 = (u32)param_2;
    u32 r8 = (u32)param_3;
    u32 r13 = 0;
    u32 r12;
    u32 r10;
    u32 r9;
    u32 r4;
    u32 addr;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    r12 = rd32(0x8c0fcfe0);
    wr32(r11 + 0x48, r12);
    if (r12 == 0 || rd32(r11 + 0x34) == 0) {
        return 0;
    }
    if (r8 != 0) {
        r13 = r8 + 0x18;
    }
    r4 = r11;
    args.r[0] = r4;
    call_float(0x8c0613cc, &args, sp);
    if ((rd8(r11 + 0x30) & 1) != 0) {
        r4 = rd32(r11 + 0x34) + 0xc;
        args.r[0] = r4;
        call_float(0x8c061c58, &args, sp);
    }
    fr0 = call_float(0x8c061ba4, &args, sp);
    fr0 = sh4_fsqrt_rm(fr0);
    wrf32(sp, fr0);
    fr4 = 1.0f / fr0;
    args.r[0] = r4;
    args.fr[0] = fr4;
    call_int(0x8c061af8, &args, sp);
    r4 = rd32(r11 + 0x34);
    r10 = rd32(r4 + 0x1c) + r4;
    r9 = rd32(r4 + 0x18);

    for (;;) {
        if (r8 != 0) {
            r4 = r13;
            args.r[0] = r4;
            call_float(0x8c061bec, &args, sp);
            args.r[0] = (u32)(s32)(s16)rd16(r13 + 0xc);
            args.r[1] = (u32)(s32)(s16)rd16(r13 + 0xe);
            args.r[2] = (u32)(s32)(s16)rd16(r13 + 0x10);
            call_int(0x8c061a98, &args, sp);
            fr2 = rdf32(sp);
            fr3 = rdf32(r13 + 0x14);
            r13 += 0x18;
            fr2 = fr2 * fr3;
            wrf32(sp, fr2);
        }
        r4 = r12;
        args.r[0] = r4;
        call_int(0x8c0614e0, &args, sp);
        fr3 = rdf32(sp);
        wrf32(r12 + 0x30, fr3);
        r9 -= 1;
        r12 += 0x34;
        if ((s32)r9 <= 0) {
            break;
        }

        r10 += 0x24;
        addr = rd32(r10 + 4) * 0x34 + rd32(r11 + 0x48);
        wr32(sp + 4, addr);
        fr3 = rdf32(addr + 0x30);
        wrf32(sp, fr3);
        r4 = rd32(sp + 4);
        args.r[0] = r4;
        call_float(0x8c061498, &args, sp);
        r4 = r10 + 8;
        args.r[0] = r4;
        call_int(0x8c063588, &args, sp);
        args.fr[0] = rdf32(sp);
        call_int(0x8c0635e0, &args, sp);
        call_int(0x8c061bdc, &args, sp);
    }

    wr32(0x8c0fcfe0, r12);
    return 1;
}
