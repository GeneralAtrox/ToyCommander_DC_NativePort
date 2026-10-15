#include "tc_rt.h"

void fn_8c036558(s32 param_2)
{
    TcArgs args = {0};
    u32 base = (u32)param_2;
    u32 sp = 0x8cffe000u;
    u32 r11;
    u32 r12;
    s32 r3;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* mov.l r13,@-r15 */
    wr32(sp - 4u, base);

    /* sp -= 0x34 after the pushes: frame buffers are sp+0 and sp+0x18 */
    sp = sp - 0x10u - 0x24u;

    r11 = rd32(base + 0x108u);
    r12 = rd32(base + 0x10cu);

    args.r[0] = sp;
    args.r[1] = r11;
    tc_call(0x8c062e1eu, &args);

    args.r[0] = 0xa8u + r11;
    args.r[1] = sp + 0x18u;
    fr0 = tc_callf(0x8c0612ccu, &args);

    r3 = (s32)rd32(r12 + 0x144u);
    fr4 = fr0;
    if (r3 <= 0) {
        fr3 = 0.0f;
        if (fr4 == fr3) {
            args.r[0] = base;
            tc_call(0x8c039bd8u, &args);
            return;
        }
        if (fr3 > fr4) {
            fr4 = rdf32(0x8c03665cu);
        } else {
            fr4 = rdf32(0x8c036640u);
        }
    } else {
        args.r[0] = 0x174u + r12;
        fr0 = tc_callf(0x8c01491eu, &args);
        fr4 = fr0;
        fr3 = 0.0f;
        if (fr3 > fr4) {
            fr2 = rdf32(0x8c036654u);
            fr4 = fr4 * fr2;
        }
    }

    args.r[0] = base;
    args.fr[0] = fr4;
    tc_call(0x8c039c0eu, &args);
}
