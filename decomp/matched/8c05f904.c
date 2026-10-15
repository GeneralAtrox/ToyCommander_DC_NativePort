#include "tc_rt.h"

u32 fn_8c05f904(u32 param_1, u32 param_2)
{
    TcArgs a = {0};
    /* r15 at entry 0x8cffe000, minus 7 saved registers (28 bytes), minus the 216-byte frame */
    u32 frame = 0x8cffe000u - 28u - 216u;
    u32 r12;
    u32 r13;
    u32 t;

    r12 = rd32(param_2) + 4u;
    r13 = rd32(param_1) + 4u;

    /* fn_8c05d566(frame + 12, *p1 + 4, p1 + 4) */
    a.r[0] = frame + 12u;
    a.r[1] = r13;
    a.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &a);

    /* fn_8c05d566(frame, *p2 + 4, p2 + 4) */
    a.r[0] = frame;
    a.r[1] = r12;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d566u, &a);

    /* fn_8c07eadc(frame + 12, frame, *(f32 *)(*p1 + 16), *(f32 *)(*p2 + 16)) */
    a.r[0] = frame + 12u;
    a.r[1] = frame;
    a.fr[0] = rdf32(r13 + 12u);
    a.fr[1] = rdf32(r12 + 12u);
    t = tc_call(0x8c07eadc, &a);
    if (t == 0) {
        return 0;
    }

    /* fn_8c05d7b8(frame + 120, *p1 + 20, p1 + 4) */
    a.r[0] = frame + 120u;
    a.r[1] = r13 + 16u;
    a.r[2] = param_1 + 4u;
    tc_call(0x8c05d7b8u, &a);

    /* fn_8c05d7b8(frame + 24, *p2 + 20, p2 + 4) */
    a.r[0] = frame + 24u;
    a.r[1] = r12 + 16u;
    a.r[2] = param_2 + 4u;
    tc_call(0x8c05d7b8u, &a);

    /* fn_8c07dcca(frame + 120, frame + 24, *p1 + 116, *p2 + 116) */
    a.r[0] = frame + 120u;
    a.r[1] = frame + 24u;
    a.r[2] = r13 + 112u;
    a.r[3] = r12 + 112u;
    t = tc_call(0x8c07dccau, &a);
    return (t != 0) ? 1u : 0u;
}
