#include "tc_rt.h"

void fn_8c05dd10(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    TcArgs args;
    u32 frame;
    u32 ret;
    u8 kind;

    /* Frame slots: local_20 at frame, uStack_1c at frame + 4.
     * The frame sits 0x20 below the entry stack pointer 0x8cffe000. */
    frame = 0x8cffdfe0;

    args.r[0] = param_2;
    args.r[1] = param_3;
    args.r[2] = param_4 + 4;
    args.r[3] = frame;
    args.s[0] = frame + 4;
    ret = tc_call(0x8c05dc42, &args);
    if (ret == 0) {
        (void)rdf32(0x8c0a0ee4);
        return;
    }

    kind = rd8(param_4);
    switch (kind) {
    case 0:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        (void)tc_call(0x8c05dff0, &args);
        break;
    case 1:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.fr[0] = rdf32(frame);
        args.fr[1] = rdf32(frame + 4);
        (void)tc_callf(0x8c05dcc0, &args);
        break;
    case 2:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        (void)tc_callf(0x8c05e074, &args);
        break;
    default:
        args.r[0] = param_1;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4 + 4;
        (void)tc_callf(0x8c05ddee, &args);
        break;
    }
}
