#include "tc_rt.h"

void fn_8c017040(s32 param_r4)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    u32 base = (u32)param_r4;
    u32 flags;
    u32 ret;
    u32 global_val;
    u32 save0 = 0;
    u32 save1 = 0;
    u32 save2 = 0;
    f32 fr0_ret;
    f32 fr3_const;
    f32 scale;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 p0;
    f32 p1;
    f32 p2;
    f32 t0;
    f32 t1;
    f32 t2;

    flags = rd32(base + 0x1b4);
    if ((flags & 0x8) != 0) {
        return;
    }

    args.r[0] = base;
    args.r[1] = base + 0x154;
    tc_call(0x8c039320, &args);

    args.r[0] = base;
    ret = tc_call(0x8c060578, &args);
    if (ret == 0) {
        return;
    }

    args.r[0] = base + 0x154;
    ret = tc_call(0x8c038e72, &args);
    if (ret == 0) {
        return;
    }

    args.r[0] = 0;
    tc_call(0x8c053f54, &args);

    flags = rd32(base + 0x1b4);
    if ((flags & 0x2) == 0) {
        tc_call(0x8c025ca0, &args);
        args.r[0] = base + 0xf8;
        tc_call(0x8c045d54, &args);
    }

    flags = rd32(base + 0x1b4);
    if ((flags & 0x100) != 0) {
        save0 = rd32(base + 0x24);
        save1 = rd32(base + 0x28);
        save2 = rd32(base + 0x2c);

        global_val = rd32(0x8c0a76c4);
        args.r[0] = (rd32(base + 0x1b8) << 12) + global_val * 0x28;
        fr0_ret = tc_callf(0x8c0611c8, &args);

        fr3_const = rdf32(0x8c017164);
        scale = fr0_ret * fr3_const;

        a0 = rdf32(base + 0xe8);
        a1 = rdf32(base + 0xec);
        a2 = rdf32(base + 0xf0);
        p0 = a0 * scale;
        p1 = a1 * scale;
        p2 = a2 * scale;

        t0 = rdf32(base + 0x24) + p0;
        t1 = rdf32(base + 0x28) + p1;
        t2 = rdf32(base + 0x2c) + p2;
        wrf32(base + 0x2c, t2);
        wrf32(base + 0x28, t1);
        wrf32(base + 0x24, t0);
    }

    args.r[0] = base;
    args.r[1] = 2;
    tc_call(0x8c05d42c, &args);

    flags = rd32(base + 0x1b4);
    if ((flags & 0x100) != 0) {
        wr32(base + 0x24, save0);
        wr32(base + 0x28, save1);
        wr32(base + 0x2c, save2);
    }
}
