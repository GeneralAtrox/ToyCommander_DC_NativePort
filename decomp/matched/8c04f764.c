#include "tc_rt.h"

u32 fn_8c04f764(f32 param_fr4)
{
    TcArgs args = { 0 };
    u32 r15 = 0x8cffe000;
    u32 i;

    /* sts.l PR,@-r15: PR is not visible from C, so its word is not written here */
    r15 -= 4;
    /* fmov.s fr4,@-r15 */
    r15 -= 4;
    wrf32(r15, param_fr4);
    /* mov.l r3,@-r15 (delay slot of the jsr: the store happens before the call) */
    r15 -= 4;
    wr32(r15, 0x8c0a0534);

    args.r[0] = 0x8c0fc104;
    args.fr[0] = param_fr4;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(r15 + 4 * i);
    }
    tc_call(0x8c06829c, &args);
    return 0x8c0fc104;
}
