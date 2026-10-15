#include "tc_rt.h"

void fn_8c015e54(u32 param_r4, s32 param_r5, f32 param_fr4, f32 param_fr5)
{
    TcArgs args = { 0 };
    u32 v;
    u32 w;
    u32 pushed;
    s32 ret;

    /* tst r5,r5 / bt/s: r5 == 0 skips everything (the frame spills are only reloaded on this path) */
    if (param_r5 == 0) {
        return;
    }

    /* mov.l @(0x10c,r5) -> r2; mov.l @(0x124,r2) -> r2; mov.l @(0x8c0a40ac + r2*4) -> r3 */
    v = rd32((u32)param_r5 + 0x10c);
    w = rd32(v + 0x124);
    pushed = rd32(0x8c0a40ac + (w << 2));

    /* jsr 0x8c040e98 with r4 = original r4 (reloaded from the frame) */
    args.r[0] = param_r4;
    ret = (s32)tc_call(0x8c040e98, &args);

    /* bra 0x8c01569c with r4 = 0x8c0c6c5c, r5 = callee r0, r6 = pushed r3, fr4/fr5 = originals, fr6 = literal */
    args.r[0] = 0x8c0c6c5c;
    args.r[1] = (u32)ret;
    args.r[2] = pushed;
    args.fr[0] = param_fr4;
    args.fr[1] = param_fr5;
    args.fr[2] = rdf32(0x8c015f68);
    (void)tc_call(0x8c01569c, &args);
}
