#include "tc_rt.h"

u32 fn_8c0423b4(s32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 base;
    f32 x;
    f32 k;
    f32 y;
    f32 r;
    f32 p;
    f32 z;

    base = (u32)param_2;

    /* jsr 0x8c063588 with r4 = param_3 */
    args.r[0] = param_3;
    (void)tc_call(0x8c063588u, &args);

    /* jsr 0x8c063606 with r4 = param_2 + 0x24 */
    args.r[0] = base + 0x24u;
    (void)tc_call(0x8c063606u, &args);

    /* x = jsr 0x8c061208 (no arguments); k = literal-pool float */
    x = tc_callf(0x8c061208u, &args);
    k = rdf32(0x8c0425c8u);

    /* fcmp/gt fr3,fr0 then bf: T = (x > k); T == 0 returns 1 */
    if (!(x > k)) {
        return 1u;
    }

    /* fr6 = @(0x20), fr5 = @(0x14), fr4 = @(0x8), then jsr 0x8c061260 */
    args.fr[2] = rdf32(base + 0x20u);
    args.fr[1] = rdf32(base + 0x14u);
    args.fr[0] = rdf32(base + 0x8u);
    y = tc_callf(0x8c061260u, &args);

    /* fsrra on x, then fmul: p = y * (1 / sqrt(x)) */
    r = sh4_fsrra(x);
    p = y * r;

    /* r4 = param_4 >> 1 (arithmetic, from delay slot), then jsr 0x8c0611c8 */
    args.r[0] = (u32)(((s32)param_4) >> 1);
    z = tc_callf(0x8c0611c8u, &args);

    /* fcmp/gt fr0,fr3: T = (p > z); movt */
    return (p > z) ? 1u : 0u;
}
