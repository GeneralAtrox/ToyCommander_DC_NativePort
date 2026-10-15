#include "tc_rt.h"

u32 fn_8c032610(u32 param_1, u32 param_2, s32 param_3, u32 param_4, s32 param_5)
{
    TcArgs a = {0};
    u32 frame = 0x8cffdfdc; /* r15 after the prologue: entry 0x8cffe000 - 28 - 8 */
    u32 buf;
    u32 cur;
    u32 cur1;
    u32 end;
    u32 n;
    s32 idx;
    u8 c;

    wr32(frame, (u32)param_3);

    if (param_1 == 0 || rd8(param_1) == 0 || param_2 == 0 || param_3 == 0 || param_4 == 0 || param_5 == 0)
        return 0;

    buf = rd32(param_2);
    if (buf == 0) {
        a.r[0] = param_4;
        buf = tc_call(0x8c04f0cc, &a);
        if (buf == 0)
            return 0;
        wr32(param_2, buf);
    }

    a.r[0] = buf;
    a.r[1] = param_4;
    tc_call(0x8c04eed8, &a);

    a.r[0] = (u32)param_3;
    a.r[1] = (u32)param_5 << 2;
    tc_call(0x8c04eed8, &a);

    sh4_set_r(8, param_4);
    a.r[0] = param_1;
    n = tc_call(0x8c04d07a, &a);
    if (n == 0)
        return 0;
    if (n > param_4)
        return 0;

    sh4_set_r(8, param_4);
    a.r[0] = param_1;
    a.r[1] = buf;
    if (tc_call(0x8c04ec28, &a) != n)
        return 0;

    end = buf + 3;
    wr32(frame + 4, end);

    cur = buf;
    for (;;) {
        if (rd8(cur) == 0xa3) {
            wr8(cur, 0);
            cur1 = cur + 1;
            if (rd8(cur1) == 0xa3)
                return 1;
            if (rd8(cur + 4) != 0x3a)
                return 0;

            if (cur1 > end) {
                c = rd8(cur1 - 2);
                if (c == 0x0a || c == 0x0d)
                    wr8(cur1 - 2, 0);
                c = rd8(cur1 - 3);
                if (c == 0x0a || c == 0x0d)
                    wr8(cur1 - 3, 0);
            }

            wr8(cur + 4, 0);
            a.r[0] = cur1;
            idx = (s32)tc_call(0x8c068030, &a);
            wr32(0x8c0d3f3c, (u32)idx);
            if (idx >= param_5)
                return 0;
            if (idx < 0)
                return 0;
            wr32((u32)param_3 + ((u32)idx << 2), cur + 5);
            cur = cur + 5;
        }
        cur = cur + 1;
        if (cur - buf >= param_4)
            return 1;
    }
}
