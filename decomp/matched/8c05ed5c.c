#include "tc_rt.h"

static TcArgs int_args(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    return a;
}

static u32 call_int(u32 target, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = int_args(r4, r5, r6, r7);
    return tc_call(target, &a);
}

/* Copies seven words from src to dst. Reads and writes happen in the original's pair order. */
static void copy_out(u32 src, u32 dst)
{
    u32 i;
    u32 lo;
    u32 hi;

    for (i = 0; i < 6; i += 2) {
        lo = rd32(src + i * 4);
        hi = rd32(src + i * 4 + 4);
        wr32(dst + i * 4, lo);
        wr32(dst + i * 4 + 4, hi);
    }
    wr32(dst + 0x18, rd32(src + 0x18));
}

/* Shared exit path, asm LAB_8c05ef16 .. LAB_8c05f068. Returns the value at sp+0x54. */
static u32 tail(u32 sp, u32 r7)
{
    TcArgs a;
    u32 g;
    u32 t;
    u32 ret;
    u32 idx;
    u32 target;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    if (rd32(sp + 0x4c) != 0) {
        t = rd32(sp + 0x68);
        wr32(sp + 0x68, call_int(0x8c05b424u, t, 0, 0, 0));
    } else {
        wr32(sp + 0x4c, rd32(sp + 0x4c) + 1);
    }

    if (rd32(sp + 0x48) != 0) {
        t = rd32(sp + 0x58);
        wr32(sp + 0x58, call_int(0x8c05b424u, t, 0, 0, 0));
    } else {
        wr32(sp + 0x48, rd32(sp + 0x48) + 1);
    }

    wr32(sp + 0x50, rd32(sp + 0x58));
    fr3 = rdf32(0x8c0a0ee4u);
    wrf32(rd32(sp + 0x80) + 0x18, fr3);

    while ((s32)rd32(sp + 0x4c) > 0) {
        wr32(sp + 0x3c, (u32)rd8(rd32(sp + 0x68)) << 2);
        wr32(sp + 0x58, rd32(sp + 0x50));
        wr32(sp + 0x40, rd32(sp + 0x48));

        while ((s32)rd32(sp + 0x40) > 0) {
            t = rd32(sp + 0x58);
            idx = ((u32)rd8(t) | rd32(sp + 0x3c)) << 2;
            target = rd32(0x8c0a7c30u + idx);
            wr32(sp + 0x1c, target);
            ret = call_int(target, sp + 0x20, sp + 0x68, sp + 0x58, r7);
            if (ret != 0) {
                wr32(sp + 0x54, 1);
                fr3 = rdf32(rd32(sp + 0x80) + 0x18);
                fr2 = rdf32(sp + 0x38);
                if (fr3 > fr2) {
                    copy_out(sp + 0x20, rd32(sp + 0x80));
                }
            }
            t = rd32(sp + 0x58);
            wr32(sp + 0x58, call_int(0x8c05b424u, t, 0, 0, 0));
            wr32(sp + 0x40, rd32(sp + 0x40) - 1);
        }

        t = rd32(sp + 0x68);
        wr32(sp + 0x68, call_int(0x8c05b424u, t, 0, 0, 0));
        wr32(sp + 0x4c, rd32(sp + 0x4c) - 1);
    }

    g = rd32(sp + 0x44);
    if (g != 0) {
        fr3 = (f32)(s32)g;
        fr4 = 1.0f;
        fr4 = fr4 / fr3;
        a = int_args(rd32(sp + 0x80), rd32(sp + 0x80), 0, 0);
        a.fr[0] = fr4;
        tc_call(0x8c05d54cu, &a);
    }

    return rd32(sp + 0x54);
}

u32 fn_8c05ed5c(u32 param_r4, u32 param_r5, u32 param_r6)
{
    /* Frame base: r15 after the prologue (entry r15 - 136). */
    u32 sp = 0x8cffdf78u;
    /* r7 is only written on the 0x8c07d854 path, so it stays 0 until then. */
    u32 r7 = 0;
    TcArgs a;
    u32 b1;
    u32 b2;
    u32 i;
    u32 ret;
    f32 fr4;
    f32 fr5;

    wr32(sp + 0x80, param_r4);
    wr32(sp + 0x7c, param_r5);
    wr32(sp + 0x54, 0);
    wr32(sp + 0x78, param_r6);
    wr32(sp + 0x4c, rd32(rd32(rd32(sp + 0x7c) + 0x34) + 0x38));
    wr32(sp + 0x48, rd32(rd32(rd32(sp + 0x78) + 0x34) + 0x38));
    wr32(sp + 0x44, 0);
    wr32(sp + 0x68, rd32(rd32(sp + 0x7c) + 0x3c));
    wr32(sp + 0x58, rd32(rd32(sp + 0x78) + 0x3c));
    wr32(sp + 0x6c, rd32(rd32(sp + 0x7c) + 0x24));
    wr32(sp + 0x70, rd32(rd32(sp + 0x7c) + 0x28));
    wr32(sp + 0x74, rd32(rd32(sp + 0x7c) + 0x2c));
    wr32(sp + 0x5c, rd32(rd32(sp + 0x78) + 0x24));
    wr32(sp + 0x60, rd32(rd32(sp + 0x78) + 0x28));
    wr32(sp + 0x64, rd32(rd32(sp + 0x78) + 0x2c));

    if ((rd32(sp + 0x4c) | rd32(sp + 0x48)) == 0) {
        return tail(sp, r7);
    }

    wr32(sp + 0x24, rd32(rd32(sp + 0x7c) + 0x3c) + 4);
    wr32(sp + 0x20, rd32(rd32(sp + 0x78) + 0x3c) + 4);

    call_int(0x8c05d566u, sp + 0x14, rd32(sp + 0x24), rd32(sp + 0x7c) + 0x24, 0);
    call_int(0x8c05d566u, sp + 8, rd32(sp + 0x20), rd32(sp + 0x78) + 0x24, 0);

    fr5 = rdf32(rd32(sp + 0x20) + 0xc);
    fr4 = rdf32(rd32(sp + 0x24) + 0xc);
    a = int_args(sp + 0x14, sp + 8, 0, 0);
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    ret = tc_call(0x8c07eadcu, &a);
    if (ret == 0) {
        return 0;
    }

    b1 = rd8(rd32(rd32(sp + 0x7c) + 0x3c));
    if (b1 == 1) {
        b2 = rd8(rd32(rd32(sp + 0x78) + 0x3c));
        if (b2 != 0) {
            return tail(sp, r7);
        }
        ret = call_int(0x8c05e794u, sp + 0x28, sp + 0x68, sp + 0x58, 0);
        if (ret != 0) {
            return tail(sp, r7);
        }
        return 0;
    }
    if (b1 != 0) {
        return tail(sp, r7);
    }

    b2 = rd8(rd32(rd32(sp + 0x78) + 0x3c));
    if (b2 == 1) {
        a = int_args(sp + 0x28, sp + 0x68, sp + 0x58, 0);
        a.fr[1] = fr5;
        ret = tc_call(0x8c05d768u, &a);
        if (ret != 0) {
            return tail(sp, r7);
        }
        return 0;
    }
    if (b2 != 0) {
        return tail(sp, r7);
    }

    wr32(sp + 4, rd32(sp + 0x24));
    wr32(sp + 0, rd32(sp + 0x20));
    call_int(0x8c05d566u, sp + 0x14, rd32(sp + 4) + 0x10, rd32(sp + 0x7c) + 0x24, 0);
    call_int(0x8c05d566u, sp + 8, rd32(sp + 0) + 0x10, rd32(sp + 0x78) + 0x24, 0);
    wr32(sp - 4, sp + 8);
    wr32(sp - 8, rd32(sp + 0) + 0x40);
    r7 = rd32(sp + 0) + 0x1c;
    a = int_args(rd32(sp + 4) + 0x1c, rd32(sp + 4) + 0x40, sp + 0x14, r7);
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp - 8 + i * 4);
    }
    ret = tc_call(0x8c07d854u, &a);
    if (ret == 0) {
        return tail(sp, r7);
    }
    return 0;
}
