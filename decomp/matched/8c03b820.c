#include "tc_rt.h"

void fn_8c03b820(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p5;
    u32 p4;
    u32 p8;
    u32 p13;
    s32 cnt;
    s32 p2_14;
    u32 iVar1;
    u32 flag;
    u32 uVar3 = 1u;

    p5 = rd32(p1 + 0x10c);
    p4 = rd32(p5 + 0x20c);
    if (p4 == 0) {
        return;
    }
    if (rd32(p4 + 0x30) == 0) {
        return;
    }
    cnt = (s32)rd32(p4 + 0x30);
    p8 = rd32(p5 + 0x210);
    p13 = rd32(p4 + 0x34);
    while (cnt > 0) {
        args.rlo[0] = rd32(p13 + 4);
        args.rlo[1] = rd32(p8 + 0x3c);
        iVar1 = tc_call(0x8c067dc0u, &args);
        if (iVar1 == rd32(p13 + 8)) {
            p2_14 = (s32)rd32(p2 + 0x14);
            flag = rd32(p1 + 0x64) & 0x08000000u;
            if (p2_14 > 0 || flag != 0) {
                if (flag == 0) {
                    wr32(p2 + 0x14, (u32)p2_14 - 1u);
                }
                args.r[0] = p1;
                args.r[1] = rd32(p13);
                args.r[2] = p2;
                args.r[3] = param_3;
                args.s[0] = uVar3;
                (void)tc_call(0x8c016980u, &args);
                uVar3 = 0u;
            }
        }
        cnt--;
        p13 += 12u;
    }
    wr32(p8 + 0x3c, rd32(p8 + 0x3c) + 1u);
}
