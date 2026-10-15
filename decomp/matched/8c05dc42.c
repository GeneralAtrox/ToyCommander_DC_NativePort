#include "tc_rt.h"

u32 fn_8c05dc42(u32 param_1, u32 param_2, s32 param_3, u32 param_4, u32 param_5)
{
    /* r15 after the prologue; the 0x10-byte buffer at r15+0x10 is passed to the callees */
    u32 frame = 0x8cffdfd8u;
    u32 buf = frame + 0x10u;
    f32 x;
    f32 sq;
    f32 d;
    f32 f3;
    f32 f0;
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r0;

    /* fmov.s @(0xc,p3),fr4; fmov fr4,fr3; fmul fr4,fr3; store to frame+0xc */
    x = rdf32((u32)param_3 + 0xcu);
    sq = x * x;

    /* bsr 0x8c05d5a4 (r4 = buf, r5 = p3, r6 = p1, r7 = p4) */
    a.r[0] = buf;
    a.r[1] = (u32)param_3;
    a.r[2] = param_1;
    a.r[3] = param_4;
    a.fr[0] = x;
    (void)tc_call(0x8c05d5a4u, &a);

    /* jsr 0x8c0612e4 (r4 = buf) */
    a.r[0] = buf;
    d = tc_callf(0x8c0612e4u, &a);

    /* fsub fr0,fr3; store to p5; reload */
    f3 = sq - d;
    wrf32(param_5, f3);
    f3 = rdf32(param_5);

    if (0.0f > f3) {
        /* LAB_8c05dc8e: jsr 0x8c0612cc (r4 = buf, r5 = p2) */
        a.r[0] = buf;
        a.r[1] = param_2;
        a.r[2] = param_1;
        a.r[3] = param_4;
        f0 = tc_callf(0x8c0612ccu, &a);

        /* delay slot of bt/s: fmov.s fr0,@p4 always executes */
        wrf32(param_4, f0);
        if (f0 > 0.0f) {
            /* LAB_8c05dca6 */
            x = rdf32(param_4);
            d = rdf32(param_5);
            f3 = f0 * x + d;   /* fmac fr0,fr4,fr3 */
            wrf32(param_5, f3);
            r0 = (f3 > 0.0f) ? 1u : 0u;   /* movt r0 */
            return r0;
        }
        return 0u;
    }

    /* fall through: LAB_8c05dc84 */
    wrf32(param_4, rdf32(0x8c0a0ee4u));
    return 1u;
}
