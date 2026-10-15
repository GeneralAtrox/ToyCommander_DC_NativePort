#include "tc_rt.h"

void fn_8c0374d4(void)
{
    u32 base;
    u32 node;
    u32 next;
    u32 sub;
    u32 cnt;
    u32 ret;
    TcArgs args = { { 0 } };

    base = rd32(0x8c0c78a0);
    if (rd32(base + 572) == 0) {
        return;
    }
    node = rd32(base + 564);
    while (node != 0) {
        next = rd32(node + 268);
        if ((rd32(node + 100) & 2) == 0) {
            if ((rd32(node + 100) & 4) != 0) {
                sub = rd32(node + 264);
                if ((rd32(sub + 276) & 4) == 0) {
                    base = rd32(0x8c0c78a0);
                    cnt = rd32(base + 204);
                    wr32(cnt, rd32(cnt) + 1);
                    args.r[0] = node;
                    args.r[1] = 1;
                    ret = tc_call(0x8c0450ae, &args);
                    if (ret == 0) {
                        args.r[0] = node + 912;
                        args.r[1] = sub;
                        args.r[2] = 48;
                        (void)tc_call(0x8c04efa8, &args);
                    }
                }
            }
        }
        node = rd32(next + 700);
    }
}
