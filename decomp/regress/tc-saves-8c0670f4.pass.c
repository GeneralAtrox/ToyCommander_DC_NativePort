#include "tc_rt.h"

/* buInit's caller: no float inputs. buInit (8c0b0780) reaches a context save (8c09cdcc stores the registers
 * with r15 and PR, as setjmp does); before batch 14 the live-in analysis counted those stores as reads, which
 * gave this function and its callers eight f32 parameters fr4..fr11 they never use. */
u32 fn_8c0670f4(void)
{
    TcArgs args = {0};
    u32 saved_r13 = sh4_r(13);
    u32 g1 = 0x8c0fd894;
    u32 g2 = 0x8c0ff0e4;
    u32 g3 = 0x8c0ff3c4;
    u32 ret;

    /* mov.l r13,@-r15 (sts.l PR,@-r15 is not modelled: PR is not readable here) */
    wr32(0x8cffdffc, saved_r13);

    /* jsr 8c04eed8(g1, 0x1850) */
    args.r[0] = g1;
    args.r[1] = 0x1850;
    (void)tc_call(0x8c04eed8, &args);

    wr32(g1 + 0x4, 1);
    wr32(g1 + 0x8, 2);
    wr32(g1 + 0x614 + 0x4, 7);
    wr32(g1 + 0x614 + 0x8, 8);
    wr32(g1 + 0xc28 + 0x4, 0xd);
    wr32(g1 + 0xc28 + 0x8, 0xe);
    wr32(g1 + 0x123c + 0x4, 0x13);
    wr32(g1 + 0x123c + 0x8, 0x14);

    /* jsr 8c04eed8(g2, 0x2e0) */
    args.r[0] = g2;
    args.r[1] = 0x2e0;
    (void)tc_call(0x8c04eed8, &args);

    wr32(g2, 0);
    wr32(g2 + 0x5c, 1);
    wr32(g2 + 0xb8, 2);
    wr32(g2 + 0x114, 3);
    wr32(g2 + 0x170, 4);
    wr32(g2 + 0x1cc, 5);
    wr32(g2 + 0x228, 6);
    wr32(g2 + 0x284, 7);

    /* jsr 8c0b0780(0xf, 0xff, g3, 8c0670c0) */
    args.r[0] = 0xf;
    args.r[1] = 0xff;
    args.r[2] = g3;
    args.r[3] = 0x8c0670c0;
    ret = tc_call(0x8c0b0780, &args);

    /* tst r0,r0 / movt r0 */
    return (ret == 0) ? 1u : 0u;
}
