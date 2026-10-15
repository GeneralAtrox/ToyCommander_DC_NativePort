#include "tc_rt.h"

/* Calls a callee whose arguments are in r4..r6. */
static u32 call_args(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    return tc_call(target, &args);
}

/* Calls a callee that takes its inputs in r0..r3 (SHC-style helper or register-argument routine). */
static u32 call_regs(u32 target, u32 r0, u32 r1, u32 r2, u32 r3)
{
    TcArgs args = {0};
    args.rlo[0] = r0;
    args.rlo[1] = r1;
    args.rlo[2] = r2;
    args.rlo[3] = r3;
    return tc_call(target, &args);
}

u32 fn_8c03280e(void)
{
    /* r15 after the prologue: 0x8cffe000 - 0x38. The original's locals live at fp+0 .. fp+0x18. */
    u32 fp = 0x8cffdfc8u;
    u32 i;
    u32 j;
    u32 m;
    u32 a;
    u32 off;
    u32 src;
    u32 t;
    u32 dst;
    u32 v;
    u32 ret;

    wr32(0x8c0a72acu, 0u);
    if ((s32)rd32(0x8c0a7298u) < 0) {
        return 1u;
    }

    (void)call_args(0x8c04eed8u, 0x8c0d4d18u, 0x580u, 0u);

    wr8(0x8c0d4d18u, rd8(0x8c0a6020u));
    wr8(0x8c0d4d18u + 1u, rd8(0x8c0a6030u));
    (void)call_regs(0x8c067e88u, 0x8c0d4d1cu, 0x8c0a72a4u, 0x8c067e88u, 0x8c0a6020u);
    wr8(0x8c0d4d18u + 2u, rd8(0x8c0a5ff8u));
    wr8(0x8c0d4d18u + 3u, rd8(0x8c0a5ffcu));
    wr32(fp + 4u, 0u);

    for (i = 0u; i < 7u; i++) {
        wr32(fp + 0x18u, (i + 1u) * 8u);
        wr32(fp + 8u, i * 7u);
        for (j = 0u; j < 7u; j++) {
            wr32(fp, 0u);
            off = (i * 7u + j) * 10u;
            src = 0x8c0c902cu + ((i + 1u) * 8u + j) * 80u;
            t = (i * 7u + j) * 15u;
            wr32(fp + 0x10u, off);
            wr32(fp + 0xcu, src);
            wr32(fp + 0x14u, t);
            for (m = 0u; m < 5u; m++) {
                dst = 0x8c0d4d18u + 8u + off + 2u * m;
                v = rd32(src + 0x24u + 4u * m);
                ret = call_regs(0x8c067d18u, 10u, v, dst, 0x8c067d18u);
                wr16(dst, (u16)ret);
                (void)call_args(0x8c04efa8u, 0x8c0d4d18u + 0x206u + t + 3u * m, src + 0x38u + 4u * m, 3u);
                wr32(fp, 3u * (m + 1u));
            }
        }
        wr32(fp + 4u, i + 1u);
    }

    wr32(fp, 0u);
    wr32(fp + 0x14u, 64u);
    wr32(fp + 0x10u, 49u);
    for (a = 0u; a < 2u; a++) {
        off = (49u + a) * 10u;
        src = 0x8c0c902cu + (64u + a) * 80u;
        t = (49u + a) * 15u;
        wr32(fp + 0xcu, off);
        wr32(fp + 4u, src);
        wr32(fp + 8u, t);
        for (m = 0u; m < 5u; m++) {
            dst = 0x8c0d4d18u + 8u + off + 2u * m;
            v = rd32(src + 0x24u + 4u * m);
            ret = call_regs(0x8c067d18u, 10u, v, dst, 0x8c067d18u);
            wr16(dst, (u16)ret);
            (void)call_args(0x8c04efa8u, 0x8c0d4d18u + 0x206u + t + 3u * m, src + 0x38u + 4u * m, 3u);
        }
        wr32(fp, a + 1u);
    }

    wr8(0x8c0d4d18u + 0x514u, rd8(0x8c0a5b14u));
    wr8(0x8c0d4d18u + 0x515u, rd8(0x8c0a600cu));
    wr32(0x8c0d4d18u + 0x504u, rd32(0x8c0a5e68u));
    wr32(0x8c0d4d18u + 0x508u, rd32(0x8c0a5e6cu));
    wr32(0x8c0d4d18u + 0x50cu, rd32(0x8c0a5e70u));
    wr32(0x8c0d4d18u + 0x510u, rd32(0x8c0a5e74u));
    ret = call_args(0x8c068190u, 0x8c0d4d18u, 0x8c0d45a0u, 0x580u);
    if (ret != 0u) {
        return 0u;
    }
    wr32(0x8c0a72acu, 1u);
    return 1u;
}
