#include "tc_rt.h"

void fn_8c01f722(s32 param_1, f32 param_fr4)
{
    u32 r0;
    u32 r2;
    u32 r4;
    u32 r13;
    TcArgs args = {0};

    r4 = (u32)param_1;
    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bc);
    }
    r13 = (r4 - 1) << 2;
    r0 = rd32(0x8c0c78a0);
    r0 = rd32(r0 + 456);
    r13 = rd32(r0 + r13);
    r0 = rd32(r13 + 256);
    r0 = rd32(r0);
    if (r0 != 3) {
        return;
    }

    /* jsr 0x8c053efc: stack arg at @r15 (r15 = 0x8cffe000 - 12), r4 = r2, fr4 = param_fr4 */
    r2 = rd32(r13 + 264);
    wr32(0x8cffdff4u, r2);
    args.r[0] = r2;
    args.fr[0] = param_fr4;
    args.s[0] = r2;
    (void)tc_call(0x8c053efcu, &args);

    /* jsr 0x8c0446e4: r4 = r13 + 164 */
    {
        TcArgs args2 = {0};
        args2.r[0] = r13 + 164;
        (void)tc_call(0x8c0446e4u, &args2);
    }

    /* mov.l @(100,r13),r2; or #0x400 ; mov.l r2,@(100,r13) */
    r2 = rd32(r13 + 100);
    r2 = r2 | 0x400u;
    wr32(r13 + 100, r2);
}
