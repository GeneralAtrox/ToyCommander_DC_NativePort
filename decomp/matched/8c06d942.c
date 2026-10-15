#include "tc_rt.h"

u32 fn_8c06d942(s32 param_1)
{
    u32 p = (u32)param_1;
    TcArgs a = {0};
    u32 v;

    /* 8c06d94a..8c06d950 */
    if (rd32(p + 0x14) != 0) {
        a.r[0] = p;
        (void)tc_call(0x8c06da24, &a);
    }

    /* 8c06d954..8c06d97e (first block of 0x1c) */
    v = rd32(p + 0x1c);
    if (v != 0) {
        a.r[0] = v;
        (void)tc_call(0x8c08e1c4, &a);
        wr32(p + 0x1c, 0);
    }

    /* 8c06d964..8c06d97e (offset 0x23c) */
    if (rd32(p + 0x23c) != 0) {
        a.r[0] = (u32)(s32)(s8)rd8(p + 0x238);
        (void)tc_call(0x8c04a6c6, &a);
        a.r[0] = rd32(p + 0x23c);
        (void)tc_call(0x8c069e74, &a);
        wr32(p + 0x23c, 0);
    }

    /* 8c06d980..8c06d990 (offset 0x240) */
    if (rd32(p + 0x240) != 0) {
        a.r[0] = (u32)(s32)(s8)rd8(p + 0x239);
        (void)tc_call(0x8c04a6c6, &a);
        wr32(p + 0x240, 0);
    }

    /* 8c06d994..8c06d99c */
    return 0;
}
