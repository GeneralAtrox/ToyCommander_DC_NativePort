#include "tc_rt.h"

void fn_8c06ea36(u32 param_1, s32 param_2)
{
    u32 node;
    u32 prev;
    u32 count;
    u32 fp;
    TcArgs a = {0};

    if (param_2 == 0) {
        return;
    }
    prev = 0;
    node = rd32(param_1);
    if (node == 0) {
        return;
    }
    for (;;) {
        if (rd32(node + 4) == (u32)param_2) {
            break;
        }
        prev = node;
        node = rd32(node);
        if (node == 0) {
            return;
        }
    }

    count = rd32(node + 0xc) - 1;
    wr32(node + 0xc, count);
    if ((s32)count > 0) {
        return;
    }

    fp = rd32(param_1 + 0x14);
    if (fp != 0) {
        a.r[0] = rd32(node + 4);
        a.r[1] = (u32)param_2;
        (void)tc_call(fp, &a);
    }

    if (rd32(param_1) == node) {
        wr32(param_1, rd32(node));
    } else {
        wr32(prev, rd32(node));
    }

    a.r[0] = node;
    a.r[1] = (u32)param_2;
    (void)tc_call(0x8c04f102u, &a);
}
