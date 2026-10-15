#include "tc_rt.h"

/* One call to an original function. Integer args go in r4..r7, float args in fr4 and fr5.
 * Callees that take no float argument ignore fr4 and fr5. */
static u32 call_args(u32 target, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    TcArgs args;
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    return tc_call(target, &args);
}

u32 fn_8c05e794(s32 param_1, u32 param_2, u32 param_3)
{
    /* r15 after the prologue: entry SP 0x8cffe000 minus 220 bytes of frame. */
    u32 sp = 0x8cffe000u - 220u;
    u32 base = (u32)param_1;
    u32 p = rd32(param_3);   /* r13 before "add #4": *param_3 */
    u32 q = rd32(param_2);   /* r10 before "add #4": *param_2 */
    u32 pa = p + 4;          /* r13 */
    u32 qa = q + 4;          /* r10 */
    u32 r;
    f32 lit;
    f32 x;

    wr32(sp, param_2);
    (void)call_args(0x8c05d566u, sp + 0x10, qa, param_2 + 4, 0, 0.0f, 0.0f);
    (void)call_args(0x8c05d566u, sp + 4, pa, param_3 + 4, 0, 0.0f, 0.0f);

    r = call_args(0x8c07eadcu, sp + 0x10, sp + 4, 0, 0, rdf32(qa + 0xc), rdf32(pa + 0xc));
    if (r == 0) {
        return 0;
    }

    (void)call_args(0x8c05d566u, sp + 4, pa + 0x10, param_3 + 4, 0, 0.0f, 0.0f);
    (void)call_args(0x8c05d814u, sp + 0x64, p + 0x20, p + 0x44, sp + 4, 0.0f, 0.0f);

    wr32(sp + 0x1c, rd32(p + 0x38));
    wr32(sp + 0x20, rd32(p + 0x3c));
    wr32(sp + 0x24, rd32(p + 0x40));

    (void)call_args(0x8c05d532u, sp + 0x28, p + 0x20, 0, 0, 0.0f, 0.0f);
    (void)call_args(0x8c05d532u, sp + 0x34, p + 0x2c, 0, 0, 0.0f, 0.0f);

    wr32(sp + 0x40, rd32(p + 0x20));
    wr32(sp + 0x44, rd32(p + 0x24));
    wr32(sp + 0x48, rd32(p + 0x28));
    wr32(sp + 0x4c, rd32(p + 0x2c));
    wr32(sp + 0x50, rd32(p + 0x30));
    wr32(sp + 0x54, rd32(p + 0x34));

    (void)call_args(0x8c05d532u, sp + 0x58, p + 0x38, 0, 0, 0.0f, 0.0f);

    (void)call_args(0x8c07eb14u, base, sp + 0x10, sp + 0x64, sp + 0x1c, rdf32(qa + 0xc), 0.0f);

    lit = rdf32(0x8c05e8a8u);
    x = rdf32(base + 0x18);
    if (lit > x) {
        return 0;
    }

    x = rdf32(base + 0x18);
    x = -x;
    wrf32(base + 0x18, x);
    return 1;
}
