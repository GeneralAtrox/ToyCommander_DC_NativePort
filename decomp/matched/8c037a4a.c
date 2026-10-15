#include "tc_rt.h"

void fn_8c037a4a(s32 param_2, u32 param_3)
{
    TcArgs a = {{0}, {0}, {0}};
    /* r13 = param_2; r15 = 0x8cffe000 - 0x10 (pushes) - 0x24 (frame) */
    u32 r13 = (u32)param_2;
    u32 sp = 0x8cffe000u - 0x34u;
    u32 p = rd32(r13 + 0x3cu);
    /* r4 = p + 4 after the bt/s delay slot, whichever way the branch goes */
    u32 q = p + 4u;
    u8 kind = rd8(p);

    if (kind == 0) {
        a.r[0] = sp;
        a.r[1] = q + 0x1cu;
        a.r[2] = q + 0x40u;
        tc_call(0x8c062696u, &a);

        a.r[0] = r13;
        a.r[1] = sp;
        tc_call(0x8c0377b8u, &a);

        a.r[0] = param_3;
        a.r[1] = r13 + 0x24u;
        a.r[2] = q + 0x10u;
        tc_call(0x8c035580u, &a);

        a.r[0] = sp + 0x0cu;
        a.r[1] = sp + 0x0cu;
        a.fr[0] = rdf32(0x8c037ac8u);
        tc_call(0x8c035566u, &a);

        a.r[0] = param_3;
        a.r[1] = sp + 0x0cu;
        tc_call(0x8c0355deu, &a);
    } else if (kind == 1) {
        f32 t = rdf32(q + 0x0cu);
        t = t * rdf32(0x8c037cb8u);

        a.r[0] = sp + 0x18u;
        a.fr[0] = 0.0f;
        a.fr[1] = -t;
        a.fr[2] = 0.0f;
        tc_call(0x8c035558u, &a);

        a.r[0] = param_3;
        a.r[1] = r13;
        a.r[2] = sp + 0x18u;
        tc_call(0x8c062d38u, &a);

        a.r[0] = param_3;
        a.r[1] = q;
        tc_call(0x8c0355a0u, &a);

        a.r[0] = param_3;
        a.r[1] = r13 + 0x24u;
        tc_call(0x8c0355a0u, &a);
    }
}
