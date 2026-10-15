#include "tc_rt.h"

u32 fn_8c06d9d0(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 sp = 0x8cffe000u - 12u; /* r15 after the prologue pushes and add #-4 */
    u32 r1;
    u32 addr;
    u32 v;
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };

    /* mov.l r13,@-r15 */
    wr32(0x8cffe000u - 4u, r13);

    /* tst #0x40,@(0xba,r13) ; bf -> epilogue */
    if ((rd8(r13 + 0xbau) & 0x40u) == 0u) {
        /* clear two longs at 0x218 and 0x21c */
        wr32(r13 + 0x218u, 0u);
        wr32(r13 + 0x21cu, 0u);

        /* bsr 0x8c06da5a with r4 = r13, r5 = 0x1000 */
        a.r[0] = r13;
        a.r[1] = 0x1000u;
        (void)tc_call(0x8c06da5au, &a);

        /* second flag test */
        if ((rd8(r13 + 0xbau) & 0x40u) == 0u) {
            r1 = rd32(r13 + 0x14u);
            if (r1 != 0u) {
                /* mov.l r5,@r15 : local at sp holds r13 + 0x238 */
                addr = r13 + 0x238u;
                wr32(sp, addr);
                v = (u32)(s32)(s8)rd8(addr + 1u);   /* mov.b @(0x1,r5),r0 */
                a.r[0] = (u32)(s32)(s8)rd8(addr);   /* mov.b @r3,r4 (delay slot) */
                a.r[1] = v;                          /* mov r0,r5 */
                a.r[2] = 0u;                         /* mov #0x0,r6 */
                (void)tc_call(0x8c04a806u, &a);
            }
        }

        /* 0x8c06da12: bsr 0x8c06da5a with r4 = r13, r5 = [r13 + 0x58] */
        a.r[0] = r13;
        a.r[1] = rd32(r13 + 0x58u);
        (void)tc_call(0x8c06da5au, &a);
    }

    /* 0x8c06da1a: mov #0,r0; restore PR and r13 from the stack */
    return 0u;
}
