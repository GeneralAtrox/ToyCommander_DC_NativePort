#include "tc_rt.h"

/* One table slot: idx is the table index (r13 in the original), table entry 0x8c0da2b4[idx]. */
static void slot_8c04ab72(u32 idx)
{
    u32 v;
    u32 ret;
    TcArgs args = {0};

    v = rd32(0x8c0da2b4u + idx * 4u);
    if (v != 0xFFFFFFFFu) {
        args.r[0] = idx;
        ret = tc_call(0x8c04a628u, &args);
        if (ret == 0) {
            TcArgs args2 = {0};
            args2.r[0] = v;
            tc_call(0x8c04ad00u, &args2);
        }
    }
}

void fn_8c04ab72(void)
{
    TcArgs args = {0};
    u32 base;

    tc_call(0x8c04a268u, &args);
    for (base = 0; base < 0x40u; base += 4) {
        slot_8c04ab72(base);
        slot_8c04ab72(base + 1);
        slot_8c04ab72(base + 2);
        slot_8c04ab72(base + 3);
    }
}
