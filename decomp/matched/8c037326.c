#include "tc_rt.h"

void fn_8c037326(void)
{
    /* r15 at entry is 0x8cffe000; 7 pushes and the 0x30 frame put the locals at 0x8cffdfb4. */
    u32 frame = 0x8cffdfb4u;
    u32 glob_a = 0x8c0c78a0u;
    u32 glob_b = 0x8c0fd58cu;
    u32 off;
    u32 p2;
    u32 cur;
    u32 q;
    u32 x;
    u32 flags;
    TcArgs args = {0};

    if (rd32(rd32(glob_a) + 500u) == 0u) {
        return;
    }

    for (off = 0u; off < 48u; off += 4u) {
        wr32(frame + off, rd32(glob_b + off));
    }

    args.r[0] = glob_b;
    args.fr[0] = 1.0f;
    tc_call(0x8c0622f6u, &args);

    p2 = rd32(glob_a);
    cur = rd32(p2 + 492u);
    q = rd32(p2 + 204u);
    wr32(q, rd32(q) + 1u);

    if (cur != 0u) {
        do {
            x = rd32(cur + 268u);
            flags = rd32(cur + 100u);
            if ((flags & 0x400u) != 0u) {
                wr32(cur + 100u, flags & 0xfffffbffu);
                args.r[0] = cur + 164u;
                tc_call(0x8c0474dcu, &args);
            }
            cur = rd32(x + 120u);
        } while (cur != 0u);
    }

    for (off = 0u; off < 48u; off += 4u) {
        wr32(glob_b + off, rd32(frame + off));
    }
}
