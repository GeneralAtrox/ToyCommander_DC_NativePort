#include "tc_rt.h"

static void copy_block(u32 dst, u32 src)
{
    u32 off;
    u32 hi;
    u32 lo;

    for (off = 0; off < 48; off += 8) {
        hi = rd32(src + off + 4);
        lo = rd32(src + off);
        wr32(dst + off, lo);
        wr32(dst + off + 4, hi);
    }
}

void fn_8c03ec88(s32 param_1)
{
    TcArgs args = {{0}};
    u32 rec;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 g3;
    u32 src;
    u32 q;
    u32 r;
    u32 v;
    s32 s;

    rec = 0x8c0d5904u + (u32)param_1 * 0x26cu;

    args.r[0] = rec + 0xc;
    tc_call(0x8c060f04u, &args);

    if (rd32(0x8c0a5ac4u) != 0 && (s32)rd32(0x8c0a72f4u) > 1) {
        a = rd32(rec + 0x68);
        b = rd32(rec + 0x70);
        c = rd32(rec + 0x64);
        d = rd32(rec + 0x6c);
        args.r[0] = c;
        args.r[1] = a;
        args.r[2] = c + d;
        args.r[3] = a + b;
        tc_call(0x8c058466u, &args);
    }

    g3 = rd32(rec + 0x94);
    if (g3 != 0) {
        src = rd32(g3 + 0x108);
        copy_block(rec + 0x154, rec + 0x184);
        copy_block(rec + 0x184, src);
        args.r[0] = rec + 0x184;
        tc_call(0x8c0610f6u, &args);
        return;
    }

    q = rd32(rec + 0x84);
    if (q == 0) {
        return;
    }

    r = rd32(q + 0x10c);
    copy_block(rec + 0x154, rec + 0x184);

    s = (s32)rd32(rec + 0x23c);
    if (s > 0) {
        args.r[3] = (u32)s;
    } else {
        args.r[3] = rd32(r + 0x2b8);
    }
    args.r[0] = q;
    args.r[1] = 0u;
    args.r[2] = rd32(r + 0x2b4);
    tc_call(0x8c03af80u, &args);

    v = rd32(rd32(q + 0x100));
    args.r[0] = param_1;
    if (v == 10) {
        tc_call(0x8c0117f4u, &args);
    } else if (v == 11) {
        tc_call(0x8c011f6cu, &args);
    } else {
        tc_call(0x8c012378u, &args);
    }
}
