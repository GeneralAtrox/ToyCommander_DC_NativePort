#include "tc_rt.h"

/* Calls the callback at target with r4..r6 set; r7 is never written by the original. */
static u32 call_cb(u32 target, u32 a0, u32 a1, u32 a2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    return tc_call(target, &args);
}

s32 fn_8c060cc4(u32 param_1, u32 param_2)
{
    u32 r13;
    s32 cnt;
    u32 n;
    u32 r9;
    u32 r8;

    r13 = rd32(param_1) + 0x14;
    if ((rd8(rd32(param_1) + 8) & 1) != 0) {
        cnt = (s32)rd16(rd32(param_1) + 0xa);
        while (cnt > 0) {
            call_cb(param_2, r13, r13 + 0xc, 3);
            cnt--;
            r13 += 0x24;
        }
        cnt = (s32)rd16(rd32(param_1) + 0xc);
        while (cnt > 0) {
            call_cb(param_2, r13, r13 + 0x10, 4);
            cnt--;
            r13 += 0x30;
        }
        cnt = (s32)rd16(rd32(param_1) + 0xe);
        while (cnt > 0) {
            n = rd16(r13);
            r9 = r13 + 4 + 4 * n;
            call_cb(param_2, r13 + 4, r9, n);
            r13 = r9 + 8 * n;
            cnt--;
        }
    } else {
        cnt = (s32)rd16(rd32(param_1) + 0xa);
        while (cnt > 0) {
            call_cb(param_2, r13, 0, 3);
            cnt--;
            r13 += 0xc;
        }
        cnt = (s32)rd16(rd32(param_1) + 0xc);
        while (cnt > 0) {
            call_cb(param_2, r13, 0, 4);
            cnt--;
            r13 += 0x10;
        }
        cnt = (s32)rd16(rd32(param_1) + 0xe);
        while (cnt > 0) {
            n = rd16(r13);
            r8 = r13 + 4;
            call_cb(param_2, r8, 0, n);
            cnt--;
            r13 = r8 + 4 * n;
        }
    }

    {
        u32 q = rd32(param_1);
        u32 sum = rd16(q + 0xa);
        sum += rd16(q + 0xc);
        sum += rd16(q + 0xe);
        wr32(param_1 + 4, rd32(param_1 + 4) - sum);
    }
    wr32(param_1, r13);
    return (s32)rd32(param_1 + 4);
}
