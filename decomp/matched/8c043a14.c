#include "tc_rt.h"

void fn_8c043a14(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 7*4 (pushed regs) - 0x18 (frame).
     * Locals: sp+0 accumulator, sp+4 outer index, sp+8 base, sp+0xc index,
     * sp+0x10 row stride, sp+0x14 column offset. */
    u32 sp = 0x8cffdfcc;
    TcArgs args = {0};
    TcArgs noArgs = {0};
    u32 a;
    u32 s5;
    u32 w;
    u32 y;
    u32 r8;
    u32 ro;
    u32 j;
    u32 k;
    u32 r1;
    u32 idx;
    u32 b;
    u32 addr;
    u32 e;

    a = rd32(rd32(0x8c0c78a0) + 0xcc);
    wr32(sp + 0x8, a + 0xac);

    args.r[0] = param_2 + 8;
    args.r[1] = param_1;
    args.r[2] = 0x18;
    (void)tc_call(0x8c04efa8, &args);

    s5 = rd32(a + 0x3c);
    w = rd32(a + 0x40) * s5;
    wr32(sp + 0x10, w);
    r8 = rd32(param_1 + 0x8);
    wr32(sp, r8 * w);
    y = rd32(param_1 + 0x4) * s5;
    wr32(sp + 0x14, y);
    wr32(sp + 0x4, r8);

    if ((s32)r8 < (s32)rd32(param_1 + 0x14)) {
        do {
            ro = rd32(sp + 0x14);
            j = rd32(param_1 + 0x4);
            if ((s32)j < (s32)rd32(param_1 + 0x10)) {
                do {
                    k = rd32(param_1);
                    if ((s32)k < (s32)rd32(param_1 + 0xc)) {
                        do {
                            wr32(a + 0x58, rd32(a + 0x58) + 1);
                            wr32(sp + 0xc, rd32(sp) + k + ro);
                            e = tc_call(0x8c04362c, &noArgs);
                            idx = rd32(sp + 0xc);
                            b = rd32(sp + 0x8);
                            k = k + 1;
                            addr = b + idx * 12;
                            wr32(e, rd32(addr));
                            wr32(e + 4, rd32(param_2 + 4));
                            wr32(e + 8, rd32(param_2));
                            wr32(addr, e);
                        } while ((s32)k < (s32)rd32(param_1 + 0xc));
                    }
                    j = j + 1;
                    ro = ro + rd32(a + 0x3c);
                } while ((s32)j < (s32)rd32(param_1 + 0x10));
            }
            r1 = rd32(sp + 0x4) + 1;
            wr32(sp + 0x4, r1);
            wr32(sp, rd32(sp) + rd32(sp + 0x10));
        } while ((s32)r1 < (s32)rd32(param_1 + 0x14));
    }
}
