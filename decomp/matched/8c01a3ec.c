#include "tc_rt.h"

/* Calls a guest function that takes its only argument in r4 and returns r0. */
static u32 call_r4(u32 target, u32 r4)
{
    TcArgs args;

    args.r[0] = r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    return tc_call(target, &args);
}

void fn_8c01a3ec(s32 param_1, u32 param_2)
{
    u32 base;
    u32 flags_ptr;
    u32 tbl;
    u32 idx_addr;
    u32 idx;
    u32 rec;
    u32 ret;
    u32 v;

    base = (u32)param_1;
    flags_ptr = param_2;
    if ((rd32(flags_ptr) & 3) == 0) {
        return;
    }

    tbl = call_r4(0x8c0104feU, base);

    if ((rd32(flags_ptr) & 2) != 0) {
        idx_addr = flags_ptr + 0x30;
        idx = rd32(idx_addr);
        rec = idx * 24u + tbl + 0x24u;
        ret = call_r4(0x8c014aecU, idx_addr + 0x14);
        if ((s32)(s16)rd16(rec + 2) != (s32)(s16)ret) {
            v = rd32(base + 0x68);
            v |= 0x40u;
            wr32(base + 0x68, v);
            ret = call_r4(0x8c014aecU, idx_addr + 0x14);
            wr16(rec + 2, (u16)ret);
        }
    }

    if ((rd32(flags_ptr) & 1) != 0) {
        flags_ptr += 8;
        idx = rd32(flags_ptr);
        rec = idx * 24u + tbl + 0x24u;
        ret = call_r4(0x8c014aecU, flags_ptr + 0x14);
        if ((s32)(s16)rd16(rec) != (s32)(s16)ret) {
            v = rd32(base + 0x68);
            v |= 0x40u;
            wr32(base + 0x68, v);
            ret = call_r4(0x8c014aecU, flags_ptr + 0x14);
            wr16(rec, (u16)ret);
        }
    }
}
