#include "tc_rt.h"

u32 fn_8c01a50c(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 out = ((u32)param_2 + 3U) & 0xfffffffcU;
    u32 dst = out;
    u32 slot = base + 0x3c0U;
    s32 outer = (s32)rd32(rd32(base + 0x100U) + 0xcU);
    s32 inner;
    u32 entry;
    u32 cells;
    u32 a;
    u32 sum;
    u32 cell;
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};

    wr32(base + 0x88U, 0U);
    wr32(base + 0x8cU, out);

    while (outer > 0) {
        entry = rd32(slot);
        if (rd32(entry + 0xcU) != 0U) {
            a = rd32(entry + 0x8U);
            sum = rd32(base + 0x110U);
            sum = sum + a;
            cells = entry + 0x20U;
            inner = (s32)rd32(entry + 0xcU);

            while (inner > 0) {
                cell = rd32(cells);
                cell = cell + sum;
                cells += 4U;

                wr32(cell, 0U);

                args.r[0] = cell + 0x1cU;
                args.r[1] = 0U;
                args.r[2] = 0U;
                args.r[3] = 0U;
                (void)tc_call(0x8c014a9aU, &args);

                args.r[0] = cell + 0x44U;
                args.r[1] = 0U;
                args.r[2] = 0U;
                args.r[3] = 0U;
                (void)tc_call(0x8c014a9aU, &args);

                inner = inner - 1;
                wr32(dst, cell);
                dst += 4U;
                wr32(base + 0x88U, rd32(base + 0x88U) + 1U);
            }
        }

        slot += 0x10U;
        outer = outer - 1;
    }

    return dst;
}
