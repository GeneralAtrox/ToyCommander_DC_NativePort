#include "tc_rt.h"

s32 fn_8c042f10(u32 param_1, s32 param_2, u32 param_3, s32 param_4)
{
    const u32 entry_sp = 0x8cffe000u;
    const u32 sp = entry_sp - 0x28u; /* r15 after the prologue; locals at @(0,r15)..@(8,r15) */
    const u32 g_tab = 0x8c0c73d4u;   /* literal 0x8c042f80 */
    const u32 g_cfg = 0x8c0c78a0u;   /* literal 0x8c043070 */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4 = param_1;
    u32 r5 = (u32)param_2;
    u32 r6;
    u32 r7 = 0u;
    u32 r8 = sh4_r(8);
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r11 = sh4_r(11);
    u32 r12 = sh4_r(12);
    u32 r13 = sh4_r(13);
    u32 pr = 0u; /* entry PR is not visible to the runtime */

    /* prologue: mov.l r13..r8 and sts.l PR, @-r15 */
    wr32(entry_sp - 0x04u, r13);
    wr32(entry_sp - 0x08u, r12);
    wr32(entry_sp - 0x0cu, r11);
    wr32(entry_sp - 0x10u, r10);
    wr32(entry_sp - 0x14u, r9);
    wr32(entry_sp - 0x18u, r8);
    wr32(entry_sp - 0x1cu, pr);

    r10 = param_3;
    r11 = (u32)param_4;

    if (param_2 == 0) {
        return -1;
    }

    r9 = g_tab;
    r6 = rd32(r9);

    if (r10 == 0xffffffffu) {
        r8 = 0xffffffffu;
    } else {
        r3 = rd32(r6);
        r7 = 44u * r10 + r3;
        if (r11 == 1u) {
            r8 = rd32(r7 + 0x0cu);
        } else if (r11 == 2u || r11 == 3u) {
            r8 = rd32(r7 + 0x14u);
            r10 = rd32(r7 + 0x10u);
        }
    }

    r3 = rd32(r6 + 0x08u);
    r7 = 0u;
    if (r3 != 0u) {
        r13 = rd32(r6 + 0x08u);
        r1 = r13;
        wr32(r6 + 0x08u, r7);
        r3 = rd32(r9);
        r3 = rd32(r3);
        r1 = r1 - r3;
        {
            TcArgs args = {{r4, r5, r6, r7}, {0}, {0}, {0x2cu, r1, 0x8c067c64u, r3}};
            r12 = tc_call(0x8c067c64u, &args);
        }
    } else {
        r2 = rd32(r6 + 0x10u);
        r13 = rd32(r6);
        r12 = r7;
        if ((s32)r2 > 0) {
            for (;;) {
                if (rd32(r13) == 0u) {
                    break;
                }
                r2 = rd32(r6 + 0x10u);
                r12 = r12 + 1u;
                r13 = r13 + 0x2cu;
                if ((s32)r12 >= (s32)r2) {
                    break;
                }
            }
        }
    }

    /* 8c042faa */
    r3 = g_cfg;
    wr32(sp + 0x00u, r5);
    r6 = rd32(r3);
    (void)rd32(r6 + 376u);
    r2 = rd32(r6 + 380u);
    wr32(sp + 0x04u, r2);
    r3 = rd32(sp + 0x00u);
    r3 = (r3 - 1u) << 2;
    r3 = rd32(r2 + r3);
    r5 = r3;
    wr32(sp + 0x08u, r3);
    r3 = rd32(r5);
    r3 = r3 + r5;
    wr32(r13 + 0x20u, r3);
    r3 = 3u;
    r2 = rd32(r5 + 0x04u);
    r2 = r2 + r5;
    r5 = r5 + 0x08u;
    wr32(r13 + 0x24u, r2);
    wr32(r13 + 0x1cu, r5);
    wr32(r13, r3);
    if (r11 == 2u) {
        wr32(r13, rd32(r13) | 4u);
    }

    /* 8c042fee */
    wr32(r13 + 0x04u, r7);
    wr32(r13 + 0x08u, r4);
    r3 = rd32(r9);
    r2 = rd32(r3 + 0x14u);
    r2 = r2 + 1u;
    wr32(r3 + 0x14u, r2);
    r2 = r2 - 1u;
    wr32(r13 + 0x0cu, r2);
    wr32(r13 + 0x10u, r10);
    wr32(r13 + 0x14u, r8);
    r3 = rd32(r9);
    r2 = rd32(r3 + 0x0cu);
    r2 = r2 + 1u;
    wr32(r3 + 0x0cu, r2);

    if (r11 == 2u && r10 == 0xffffffffu) {
        TcArgs args = {{r4, r12, r6, r7}, {0}, {0}, {0}};
        (void)tc_call(0x8c026938u, &args);
    }

    /* 8c043020 */
    if (r10 != 0xffffffffu) {
        r2 = 44u;
        r3 = rd32(r9);
        r10 = r2 * r10;
        r3 = rd32(r3);
        r10 = r10 + r3;
        r1 = rd32(r10 + 0x04u);
        r1 = r1 + 1u;
        wr32(r10 + 0x04u, r1);
    }

    /* 8c04303a */
    r3 = rd32(r13 + 0x1cu);
    wr32(r13 + 0x18u, r3);
    if (r11 == 1u || r11 == 3u) {
        r5 = r12;
        r4 = rd32(r13 + 0x18u);
        TcArgs args = {{r4, r5, r6, r7}, {0}, {0}, {0}};
        (void)tc_call(0x8c01e97cu, &args);
    }

    /* 8c043056 */
    return (s32)r12;
}
