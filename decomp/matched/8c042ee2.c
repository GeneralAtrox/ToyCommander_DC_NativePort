#include "tc_rt.h"

void fn_8c042ee2(void)
{
    u32 base;
    u32 r2;
    u32 prod;
    TcArgs args = { { 0u } };

    /* mov.l @r13,r3 ; mov.l r4,@(0x4,r3) with r4 = 0 */
    base = rd32(0x8c0c73d4u);
    wr32(base + 0x4u, 0u);

    /* mov.l @r13,r2 ; mov r2,r3 ; mov.l @r3,r1 ; mov.l r1,@(0x8,r2) */
    base = rd32(0x8c0c73d4u);
    wr32(base + 0x8u, rd32(base));

    /* mov.l @r13,r3 ; mov.l r4,@(0xc,r3) */
    base = rd32(0x8c0c73d4u);
    wr32(base + 0xcu, 0u);

    /* mov.l @r13,r2 ; mov.l r4,@(0x14,r2) */
    base = rd32(0x8c0c73d4u);
    wr32(base + 0x14u, 0u);

    /* mov.l @r13,r5 ; mov.l @r13,r4 ; mov.l @(0x10,r5),r2 ; mov.l @r4,r4 ; mul.l r3,r2 (r3 = 0x2c) ; sts MACL,r5 */
    base = rd32(0x8c0c73d4u);
    r2 = rd32(base + 0x10u);
    args.r[0] = rd32(base);
    prod = 0x2cu * r2;
    args.r[1] = prod;

    /* jmp @r2 with r2 = 0x8c04eed8 (tail call, r4 and r5 set) */
    tc_call(0x8c04eed8u, &args);
}
