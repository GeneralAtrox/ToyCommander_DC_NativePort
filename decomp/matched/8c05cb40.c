#include "tc_rt.h"

/* Entry r15 is 0x8cffe000. The prologue pushes r13, r12, r11, r10 and PR (20 bytes)
 * and then subtracts 0x10, so the frame base is 0x8cffdfdc. */
void fn_8c05cb40(u32 param_1)
{
    u32 frame = 0x8cffdfdc;
    TcArgs a = {0};
    u32 node;

    wr32(frame, param_1);
    a.r[0] = frame + 4;
    a.r[1] = param_1;
    node = tc_call(0x8c080dd8, &a);
    while (node != 0) {
        a.r[0] = rd32(node);
        tc_call(0x8c073888, &a);
        a.r[0] = rd32(node + 4);
        tc_call(0x8c0566da, &a);
        a.r[0] = frame + 4;
        node = tc_call(0x8c080e02, &a);
    }
}
