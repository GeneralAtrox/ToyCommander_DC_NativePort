#include "tc_rt.h"

void fn_8c04307c(s32 param_1)
{
    TcArgs args;
    u32 table;
    u32 entry;
    u32 rec;
    u32 idx;
    u32 tmp;
    s32 count;

    table = rd32(0x8c0c73d4u);
    entry = rd32(table) + (u32)param_1 * 0x2cu;
    tmp = rd32(entry + 0x4u);
    if (tmp == 0u) {
        return;
    }

    count = (s32)rd32(table + 0x10u);
    if (count <= 0) {
        return;
    }

    rec = rd32(table);
    idx = 0u;
    do {
        if (rd32(rec) != 0u) {
            tmp = rd32(rec + 0x14u);
            if (tmp == rd32(entry + 0xcu)) {
                args.r[0] = rd32(rec + 0x24u);
                args.r[1] = idx;
                args.r[2] = 0u;
                args.r[3] = 0u;
                (void)tc_call(0x8c01e97cu, &args);
            }
        }
        idx = idx + 1u;
        count = (s32)rd32(rd32(0x8c0c73d4u) + 0x10u);
        rec = rec + 0x2cu;
    } while ((s32)idx < count);
}
