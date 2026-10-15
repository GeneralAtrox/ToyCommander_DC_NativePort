#include "tc_rt.h"

void fn_8c037c12(s32 param_1, u32 param_2)
{
    u32 self = (u32)param_1;            /* r13 */
    u32 src = param_2;                  /* r11 */
    u32 frame = 0x8cffe000u - 0x34u;    /* r15 after prologue */
    u32 p;                              /* r4 = pcVar2 */
    u32 q;                              /* r12 = pcVar2 + 4 */
    u32 type;
    f32 x;
    u32 r2;
    u32 r3;
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};

    p = rd32(self + 0x3cu);
    type = rd8(p);
    q = p + 4u;

    if (type == 0u) {
        /* 8c037c34 */
        a.r[0] = frame;
        a.r[1] = q + 0x1cu;
        a.r[2] = q + 0x40u;
        tc_call(0x8c062696u, &a);

        a.r[0] = self;
        a.r[1] = frame;
        tc_call(0x8c0377b8u, &a);

        r3 = rd32(src);
        r2 = rd32(src + 4u);
        wr32(self + 0x24u, r3);
        wr32(self + 0x28u, r2);
        r3 = rd32(src + 8u);
        wr32(self + 0x2cu, r3);

        a.r[0] = self + 0x24u;
        a.r[1] = q + 0x10u;
        tc_call(0x8c0355deu, &a);

        a.r[0] = self + 0x24u;
        a.r[1] = frame + 0x0cu;
        tc_call(0x8c0355deu, &a);
    } else if (type == 1u) {
        /* 8c037c72 */
        x = rdf32(q + 0x0cu);
        x = -x;

        a.r[0] = frame + 0x18u;
        a.fr[0] = 0.0f;
        a.fr[1] = x;
        a.fr[2] = 0.0f;
        tc_call(0x8c035558u, &a);

        a.r[0] = frame + 0x18u;
        a.r[1] = self;
        a.r[2] = frame + 0x18u;
        tc_call(0x8c062d38u, &a);

        a.r[0] = src;
        a.r[1] = q;
        tc_call(0x8c0355deu, &a);

        a.r[0] = self + 0x24u;
        a.r[1] = src;
        a.r[2] = frame + 0x18u;
        tc_call(0x8c035580u, &a);
    }
}
