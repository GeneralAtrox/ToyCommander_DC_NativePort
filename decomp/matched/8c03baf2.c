#include "tc_rt.h"

void fn_8c03baf2(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 r4 = (u32)param_1;
    u32 r9 = (u32)param_2;
    u32 r5;
    u32 r6;
    u32 r8;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r2;
    u32 r3;
    u32 uVar2;
    u32 iVar1;

    r5 = rd32(r4 + 0x10c);
    r6 = rd32(r5 + 0x20c);
    r12 = rd32(r5 + 0x210);
    r13 = rd32(r6 + 0x4c);
    r3 = rd32(r13);
    r2 = rd32(r12 + 0x1c);
    r5 = rd32(r4 + 0x108);
    r8 = r5;
    if ((s32)r2 >= (s32)r3) {
        /* LAB_8c03bb22: tail call to 8c041cfe when *(r13+0x18) > 0 */
        r3 = rd32(r13 + 0x18);
        if ((s32)r3 > 0) {
            args.r[0] = r4;
            args.r[1] = r3;
            args.r[2] = r8 + 0x24;
            (void)tc_call(0x8c041cfe, &args);
        }
        return;
    }

    /* LAB_8c03bb60 */
    r2 = rd32(r13);
    r10 = rd32(r12 + 0x24);
    r11 = 0;
    if ((s32)r2 > 0) {
        for (;;) {
            if (rd32(r10) == 0) {
                /* LAB_8c03bb70 */
                uVar2 = rd32(r9 + 0x108);
                iVar1 = rd32(r9 + 0x10c);
                r3 = rd32(r13 + 0x10);
                if ((s32)r3 > 0) {
                    args.r[0] = r4;
                    args.r[1] = r3;
                    args.r[2] = r8 + 0x24;
                    (void)tc_call(0x8c041cfe, &args);
                }
                wr32(iVar1 + 0x118, 1u);
                args.r[0] = uVar2;
                (void)tc_call(0x8c0347c8, &args);
                wr32(r10, r9);
                r2 = rd32(r12 + 0x1c) + 1u;
                wr32(r12 + 0x1c, r2);
                wr32(r12 + 0x20, r11);
                return;
            }
            r11 = r11 + 1u;
            r2 = rd32(r13);
            if ((s32)r11 >= (s32)r2) {
                break;
            }
            r10 = r10 + 4u;
        }
    }
    return;
}
