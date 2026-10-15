#include "tc_rt.h"

void fn_8c0364ae(s32 param_1)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_1;
    u32 sp = 0x8cffdfccu; /* r15 after the prologue: 0x8cffe000 - 0x34 */
    u32 r12;
    u32 r3;
    u32 r2;
    f32 fr0;
    f32 fr4;
    f32 fr5;

    r12 = rd32(r13 + 0x108u);
    r3 = rd32(r13 + 0x10cu);
    wr32(sp, r3);

    args.r[0] = sp + 4u;
    args.r[1] = r12;
    (void)tc_call(0x8c062e1eu, &args);

    args.r[0] = r12 + 0xa8u;
    args.r[1] = sp + 0x1cu;
    fr0 = tc_callf(0x8c0612ccu, &args);
    fr4 = fr0;

    r3 = rd32(sp);
    r2 = rd32(r3 + 0x144u);
    fr5 = 0.0f;

    if ((s32)r2 > 0) {
        if (0.0f > fr4) {
            fr4 = fr5;
        } else {
            args.r[0] = r12 + 0xa8u;
            fr0 = tc_callf(0x8c0612e4u, &args);
            fr0 = sh4_fsqrt_rm(fr0);
            fr5 = fr0;
            fr4 = fr5;
        }
    } else {
        if (fr4 == 0.0f) {
            args.r[0] = r13;
            (void)tc_call(0x8c039bd8u, &args);
            return;
        }
        if (0.0f > fr4) {
            fr4 = fr5;
        } else {
            fr4 = rdf32(0x8c036640u);
        }
    }

    args.r[0] = r13;
    args.fr[0] = fr4;
    (void)tc_call(0x8c039c0eu, &args);
}
