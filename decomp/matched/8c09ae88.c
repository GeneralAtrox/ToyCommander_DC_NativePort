#include "tc_rt.h"

void fn_8c09ae88(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    s32 mac;

    r4 = (u32)param_1;
    r5 = param_2;
    r6 = param_3;
    r7 = param_4;

    r10 = (u32)(s32)(s16)rd16(param_5);
    r3 = (u32)(s32)(s16)rd16(param_6);
    r12 = (u32)(s32)(s16)rd16(param_7);
    r9 = 0x8c0b0240u;

    do {
        if (r7 == 0) {
            /* branch B: reuse r12 as the table index */
            r13 = r12;
            r7 = 1;
        } else {
            /* branch A: fetch a packed byte from the input stream */
            r12 = (u32)(s32)(s8)rd8(r5);
            r5 = r5 + 1;
            r13 = (u32)(u8)r12;
            r12 = r12 << 2;
            r13 = r13 >> 2;
            r12 = r12 & 0x3cu;
            r13 = r13 & 0x3cu;
            r7 = 0;
        }

        r13 = r13 + r9;
        r0 = r3;
        r1 = (u32)(s32)(s8)rd8(r13);
        r13 = r13 + 1;
        r0 = r0 << 1;
        r0 = r0 + 0x40u;
        r2 = (u32)(s32)(s16)rd16(r9 + r0);
        mac = (s32)(s16)(u16)r2 * (s32)(s8)(u8)r1;
        r0 = (u32)(s32)(s8)rd8(r13);
        r13 = r13 + 1;
        r2 = (u32)mac;
        r2 = r2 + r0;
        r2 = (u32)(((s32)r2) >> 3);
        r10 = r10 + r2;
        r1 = 0x8000u + r10;
        r1 = r1 >> 16;

        r0 = (u32)(s32)(s8)rd8(r13);

        if (r1 == 0) {
            wr16(r6, (u16)r10);
        } else {
            s16 sr1 = (s16)(u16)r1;
            if (sr1 >= 0) {
                r10 = 0x00007fffu;
            } else {
                r10 = 0xffff8000u;
            }
            wr16(r6, (u16)r10);
        }

        r3 = r3 + r0;
        r6 = r6 + 2;
        {
            s32 sr3 = (s32)r3;
            if (sr3 < 0) {
                r3 = 0;
            } else {
                if (sr3 > 0x58) {
                    r3 = 0x58;
                }
            }
        }

        r4 = r4 - 1;
    } while (r4 != 0);

    wr16(param_5, (u16)r10);
    wr16(param_6, (u16)r3);
    wr16(param_7, (u16)r12);
}
