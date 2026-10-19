#include "tc_rt.h"

f32 fn_8c05dd10(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 frame;
    u32 ret;
    u8 kind;

    /* The frame sits 0x20 below the entry stack pointer 0x8cffe000.
     * Frame words: frame+8 holds param_4 (stored r7), frame-4 holds frame+4
     * (the stack argument of the first call), frame and frame+4 are filled by the first callee. */
    frame = 0x8cffdfe0;

    wr32(frame + 8, param_4);
    wr32(frame - 4, frame + 4);

    args.r[0] = param_2;
    args.r[1] = param_3;
    args.r[2] = param_4 + 4;
    args.r[3] = frame;
    args.s[0] = frame + 4;
    ret = tc_call(0x8c05dc42, &args);
    if (ret == 0) {
        return rdf32(0x8c0a0ee4);
    }

    kind = rd8(rd32(frame + 8));
    switch (kind) {
    case 0:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        return tc_callf(0x8c05dff0, &args);
    case 1:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.fr[0] = rdf32(frame);
        args.fr[1] = rdf32(frame + 4);
        return tc_callf(0x8c05dcc0, &args);
    case 2:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        return tc_callf(0x8c05e074, &args);
    default:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        return tc_callf(0x8c05ddee, &args);
    }
}
