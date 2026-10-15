#include "tc_rt.h"

u32 fn_8c05f198(u32 param_1, u32 param_2)
{
    /* Original keeps its locals at r15 (frame + 0..220). Base is the harness's stack pointer. */
    u32 frame = 0x8cffdf0cu;
    u32 a;
    u32 b;
    u32 x;
    u32 y;
    f32 fr2;
    f32 fr3;
    TcArgs args = { 0 };

    wr32(frame, param_2);
    a = rd32(param_1);
    b = rd32(param_2);

    args.r[0] = frame + 16u;
    args.r[1] = b + 4u;
    args.r[2] = param_2 + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = frame + 4u;
    args.r[1] = a + 4u;
    args.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = frame + 16u;
    args.r[1] = frame + 4u;
    args.fr[0] = rdf32(b + 16u);
    args.fr[1] = rdf32(a + 16u);
    if (tc_call(0x8c07eadcu, &args) == 0u) {
        return 0u;
    }

    args.r[0] = frame + 4u;
    args.r[1] = a + 20u;
    args.r[2] = param_1 + 4u;
    tc_call(0x8c05d566u, &args);

    args.r[0] = frame + 100u;
    args.r[1] = a + 0x20u;
    args.r[2] = a + 0x44u;
    args.r[3] = frame + 4u;
    tc_call(0x8c05d814u, &args);

    x = rd32(a + 0x38u);
    y = rd32(a + 0x3Cu);
    wr32(frame + 28u, x);
    wr32(frame + 32u, y);
    wr32(frame + 36u, rd32(a + 0x40u));

    args.r[0] = frame + 40u;
    args.r[1] = a + 0x20u;
    tc_call(0x8c05d532u, &args);

    args.r[0] = frame + 52u;
    args.r[1] = a + 0x2Cu;
    tc_call(0x8c05d532u, &args);

    wr32(frame + 64u, rd32(a + 0x20u));
    wr32(frame + 68u, rd32(a + 0x24u));
    wr32(frame + 72u, rd32(a + 0x28u));
    wr32(frame + 76u, rd32(a + 0x2Cu));
    wr32(frame + 80u, rd32(a + 0x30u));
    wr32(frame + 84u, rd32(a + 0x34u));

    args.r[0] = frame + 88u;
    args.r[1] = a + 0x38u;
    tc_call(0x8c05d532u, &args);

    args.r[0] = frame + 196u;
    args.r[1] = frame + 16u;
    args.r[2] = frame + 100u;
    args.r[3] = frame + 28u;
    args.fr[0] = rdf32(b + 16u);
    tc_call(0x8c07eb14u, &args);

    /* Literal at 0x8c05f57c is not annotated in asm.txt; 1.0f is a guess. */
    fr3 = 1.0f;
    fr2 = rdf32(frame + 220u);
    if (fr3 > fr2) {
        return 0u;
    }
    return 1u;
}
