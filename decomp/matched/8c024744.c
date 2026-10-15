#include "tc_rt.h"

s32 fn_8c024744(s32 param_1)
{
    u32 r11 = 0x8c0a5bd8;
    u32 r12 = 10;
    u32 r13;
    u32 r1;
    u32 r6;
    u32 p;
    u32 end;

    if (param_1 == 0) {
        TcArgs a = {0};

        r1 = tc_call(0x8c068220, &a);

        a.rlo[0] = r12;
        a.rlo[1] = r1;
        a.rlo[2] = 0x8c067dc0;
        a.rlo[3] = 0x8c068220;
        r13 = tc_call(0x8c067dc0, &a);

        /* find a free slot (zero word) in the table, scanning cyclically from r13 */
        if (rd32(r11 + (r13 << 2)) != 0) {
            do {
                r13 = r13 + 1;
                if ((s32)r13 >= 10) {
                    r13 = 0;
                }
            } while (rd32(r11 + (r13 << 2)) != 0);
        }

        wr32(r11 + (r13 << 2), 1);

        /* count the non-zero words of the table (10 entries); the loop runs at least once */
        p = r11;
        end = r11 + 0x28;
        r6 = 0;
        do {
            if (rd32(p) != 0) {
                r6 = r6 + 1;
            }
            p = p + 4;
        } while (p < end);

        if ((s32)r6 >= 10) {
            TcArgs c = {0};

            c.r[0] = r11;
            c.r[1] = 0x28;
            c.r[2] = r6;
            (void)tc_call(0x8c04eed8, &c);
        }
        return (s32)r13;
    } else if (param_1 == 1) {
        u32 cnt = rd32(0x8c0a5c00);

        wr32(0x8c0a5c00, cnt + 1);
        if ((s32)(cnt + 1) >= 10) {
            wr32(0x8c0a5c00, 0);
        }
        return (s32)cnt;
    }
    return (s32)((u32)param_1 - 2);
}
