#include "tc_rt.h"

void fn_8c03bbc0(s32 param_1)
{
    u32 self;
    u32 obj;
    u32 hdr;
    u32 st;
    u32 cfg;
    u32 slotp;
    u32 item;
    u32 aux;
    u32 slot;
    u32 ret;
    u32 idx;
    u32 cur;
    u32 i;
    u32 n;
    TcArgs args = { { 0 }, { 0.0f } };

    self = (u32)param_1;
    obj = rd32(self + 0x10c);
    hdr = rd32(obj + 0x20c);
    st = rd32(obj + 0x210);
    cfg = rd32(hdr + 0x4c);
    if (rd32(st + 0x1c) == 0) {
        return;
    }

    idx = rd32(st + 0x20);
    slotp = rd32(st + 0x24) + (idx << 2);
    item = rd32(slotp);
    aux = rd32(self + 0x108);
    slot = rd32(item + 0x10c);

    args.r[0] = self;
    args.r[1] = item;
    ret = tc_call(0x8c037cd8, &args);
    if (ret == 0) {
        if ((s32)rd32(cfg + 0x18) > 0) {
            args.r[0] = self;
            args.r[1] = rd32(cfg + 0x18);
            args.r[2] = aux + 0x24;
            tc_call(0x8c041cfe, &args);
        }
        return;
    }

    if ((s32)rd32(cfg + 0x10) > 0) {
        args.r[0] = self;
        args.r[1] = rd32(cfg + 0x14);
        args.r[2] = aux + 0x24;
        tc_call(0x8c041cfe, &args);
    }

    wr32(slot + 0x118, 0);
    wr32(slotp, 0);
    wr32(st + 0x20, 0xffffffffu);
    wr32(st + 0x1c, rd32(st + 0x1c) - 1);

    n = rd32(cfg);
    if ((s32)n > 0) {
        i = 0;
        cur = rd32(st + 0x24);
        do {
            if (rd32(cur) != 0) {
                wr32(st + 0x20, i);
                return;
            }
            i += 1;
            cur += 4;
        } while ((s32)i < (s32)rd32(cfg));
    }
}
