#include "tc_rt.h"

void fn_8c05cbbc(u32 param_1)
{
    TcArgs args = {0};
    u32 frame;
    u32 node;

    /* r15 at entry is 0x8cffe000; the prologue pushes 5 words and subtracts 0x10 */
    frame = 0x8cffdfdcu;

    wr32(frame, param_1);
    args.r[0] = frame + 4;
    args.r[1] = param_1;
    node = tc_call(0x8c080dd8u, &args);

    while (node != 0) {
        args.r[0] = rd32(node);
        (void)tc_call(0x8c073888u, &args);
        args.r[0] = rd32(node + 4);
        (void)tc_call(0x8c0566dau, &args);
        args.r[0] = frame + 4;
        node = tc_call(0x8c080e02u, &args);
    }

    args.r[0] = rd32(frame);
    (void)tc_call(0x8c04f102u, &args);
}
