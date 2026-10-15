#include "tc_rt.h"

void fn_8c050b6c(s32 param_1)
{
    u32 obj;
    u32 child;
    u32 cur;
    u32 val;
    u32 limit;
    u32 best;
    TcArgs args = {0};

    obj = (u32)param_1;
    if (obj == 0) {
        return;
    }
    cur = rd32(obj + 0x38);
    if (cur == 0) {
        return;
    }
    child = rd32(obj + 0x34);
    if (child == 0) {
        val = rd32(cur + 0x2f0);
        wr32(cur + 0x2ec, val);
    } else {
        val = rd32(cur + 0x2f0);
        limit = rd32(child + 0x18);
        if (val < limit) {
            best = val;
        } else {
            best = limit;
        }
        wr32(cur + 0x2ec, best);
    }
    args.r[0] = cur;
    tc_call(0x8c06fc8e, &args);
}
