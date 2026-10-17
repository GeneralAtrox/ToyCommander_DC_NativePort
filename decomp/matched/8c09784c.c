#include "tc_rt.h"

static s32 sext16(u32 x)
{
    return (s32)(s16)(u16)(x & 0xffffu);
}

s32 fn_8c09784c(u32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    /* r15 after the prologue: 0x8cffe000 - 0x20 (saved registers) - 0x18 */
    const u32 F = 0x8cffdfc8u;
    u32 r14 = param_1;
    u32 r13 = (u32)param_4;
    u32 r8 = (u32)param_4;
    u32 r7 = (u32)param_4;
    u32 r9 = 0u;
    u32 r12 = 0u;
    s32 r4 = 0;
    u32 v = 0u;
    u32 ret = 0u;
    TcArgs args = { {0u, 0u, 0u, 0u},
                    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                    {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                    {0u, 0u, 0u, 0u} };

    wr32(F + 0x8u, (u32)param_2);
    wr32(F + 0x4u, (u32)param_3);

    for (;;) {
        /* LAB_8c09786c */
        if (rd32(r14 + 0x2cu) != 0u) {
            /* LAB_8c097872 */
            u32 r3 = rd32(r14 + 0x4u) + 0x10u;
            u32 r2;
            wr32(r14 + 0x4u, r3);
            r2 = rd32(r14 + 0x8u);
            if ((s32)r3 > (s32)r2) {
                return (s32)(r8 - r13);
            }

            /* LAB_8c097888 */
            args.r[0] = F + 0xcu;
            args.r[1] = rd32(r14) + 6u;
            args.r[2] = 0xcu;
            args.r[3] = r7;
            (void)tc_call(0x8c094850u, &args);

            {
                u16 f10 = rd16(F + 0x10u);
                wr16(r14 + 0x38u, f10);
                wr16(r14 + 0x24u, f10);
            }
            {
                u16 f12 = rd16(F + 0x12u);
                wr16(r14 + 0x3cu, f12);
                wr16(r14 + 0x3au, f12);
                wr16(r14 + 0x26u, f12);
            }
            wr16(r14 + 0x28u, (u16)rd8(F + 0x14u));
            wr16(r14 + 0x2au, (u16)rd8(F + 0x15u));
            wr32(r14 + 0x20u, rd32(F + 0xcu));
            wr32(r14, rd32(r14) + 0x10u);
            wr16(r14 + 0x34u, 1u);
            wr32(r14 + 0x2cu, 0u);
            wr32(r14 + 0x30u, 0u);
        }

        /* LAB_8c0978e0 */
        v = rd32(r14 + 0x30u);
        wr32(F, v);
        r12 = rd32(r14 + 0x20u) - v;
        if ((s32)r13 >= sext16(r12)) {
            /* LAB_8c0978f2 */
            wr32(r14 + 0x2cu, 1u);
        } else {
            r12 = r13;
        }

        /* LAB_8c0978f4 */
        r4 = sext16(r12);
        wr32(r14 + 0x30u, rd32(r14 + 0x30u) + (u32)r4);
        r9 = rd32(r14);
        r13 = r13 - (u32)r4;

        /* stack pushes for the 8c09acc4 stack arguments */
        wr32(F - 0x4u, r14 + 0x3au);
        wr32(F - 0x8u, r14);
        wr32(F - 0xcu, rd32(F));
        wr32(F - 0x10u, (u32)sext16(rd16(r14 + 0x34u)));
        wr32(F - 0x14u, r14 + 0x36u);
        wr32(F - 0x18u, r14 + 0x28u);
        wr32(F - 0x1cu, r14 + 0x24u);

        args.r[0] = (u32)r4;
        args.r[1] = r9;
        args.r[2] = rd32(F + 0x8u);
        args.r[3] = rd32(F + 0x4u);
        args.s[0] = r14 + 0x24u;
        args.s[1] = r14 + 0x28u;
        args.s[2] = r14 + 0x36u;
        args.s[3] = (u32)sext16(rd16(r14 + 0x34u));
        args.s[4] = v;
        args.s[5] = r14;
        args.s[6] = r14 + 0x3au;
        args.s[7] = rd32(F);
        ret = tc_call(0x8c09acc4u, &args);
        r7 = args.r[3];

        /* after the call: r15 = F again */
        r4 = (s32)((u32)sext16(r12) << 1);
        wr16(r14 + 0x34u, (u16)ret);
        wr32(F + 0x8u, rd32(F + 0x8u) + (u32)r4);
        wr32(F + 0x4u, rd32(F + 0x4u) + (u32)r4);

        {
            u32 x = rd32(r14);
            u32 y = rd32(r14 + 0x4u);
            wr32(r14 + 0x4u, y + (x - r9));
        }
        if (rd32(r14 + 0x2cu) != 0u) {
            wr32(r14 + 0x4u, rd32(r14 + 0x4u) + 1u);
            wr32(r14, rd32(r14) + 1u);
        }
        if ((s32)r13 > 0) {
            continue;
        }
        return (s32)r8;
    }
}
