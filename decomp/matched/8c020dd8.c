#include "tc_rt.h"

void fn_8c020dd8(s32 param_1, s32 param_2)
{
    u32 r4 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r6;
    u32 r7 = 0x00200000u;
    u32 table;
    u32 node;
    u32 link;
    u32 flags;
    u32 ptr;

    if (r4 == 0) {
        return;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    r6 = rd32(0x8c0c78a0u);
    table = rd32(r6 + 456u);
    node = rd32(table + ((r4 - 1u) << 2));

    ptr = rd32(node + 256u);
    if ((s32)rd32(ptr) < 7) {
        return;
    }
    ptr = rd32(node + 256u);
    if ((s32)rd32(ptr) >= 9) {
        return;
    }

    if (r5 == 0) {
        flags = rd32(node + 100u);
        if ((flags & r7) == 0) {
            return;
        }
        wr32(node + 152u, 0u);
        flags = rd32(node + 100u);
        wr32(node + 100u, flags & 0xffdfffffu);
        return;
    }

    link = rd32(table + ((r5 - 1u) << 2));
    ptr = rd32(link + 256u);
    if ((s32)rd32(ptr) < 2) {
        return;
    }
    wr32(node + 152u, link);
    flags = rd32(node + 100u);
    wr32(node + 100u, flags | r7);
}
