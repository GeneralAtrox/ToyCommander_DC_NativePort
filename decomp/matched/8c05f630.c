#include "tc_rt.h"

u32 fn_8c05f630(u32 param_1, u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 5 pushes (20) - 152-byte frame */
    u32 frame = 0x8cffdf54u;
    TcArgs args = {0};
    u32 a;
    u32 b;
    u32 ret;
    f32 fr2;

    wr32(frame, param_1);
    a = rd32(param_1);
    b = rd32(param_2);

    /* 8c05d566(frame+0x10, a+4, param_1+4) */
    args.r[0] = frame + 0x10u;
    args.r[1] = a + 4u;
    args.r[2] = param_1 + 4u;
    (void)tc_call(0x8c05d566u, &args);

    /* 8c05d566(frame+4, b+4, param_2+4) */
    args.r[0] = frame + 4u;
    args.r[1] = b + 4u;
    args.r[2] = param_2 + 4u;
    (void)tc_call(0x8c05d566u, &args);

    /* 8c07eadc(frame+0x10, frame+4, fr4=[a+0x10], fr5=[b+0x10]) */
    args.r[0] = frame + 0x10u;
    args.r[1] = frame + 4u;
    args.fr[0] = rdf32(a + 0x10u);
    args.fr[1] = rdf32(b + 0x10u);
    ret = tc_call(0x8c07eadc, &args);
    if (ret == 0u) {
        return 0u;
    }

    /* 8c05d7b8(frame+0x1c, b+0x14, param_2+4) */
    args.r[0] = frame + 0x1cu;
    args.r[1] = b + 0x14u;
    (void)tc_call(0x8c05d7b8u, &args);

    /* 8c07eb14(frame+0x7c, frame+0x10, frame+0x1c, b+0x74, fr4=[a+0x10]) */
    args.r[0] = frame + 0x7cu;
    args.r[1] = frame + 0x10u;
    args.r[2] = frame + 0x1cu;
    args.r[3] = b + 0x74u;
    args.fr[0] = rdf32(a + 0x10u);
    (void)tc_call(0x8c07eb14u, &args);

    /* fcmp/gt fr2,fr3 with fr3 = 0.0: T = (0.0 > fr2); bf -> return 1 */
    fr2 = rdf32(frame + 0x94u);
    return (0.0f > fr2) ? 0u : 1u;
}
