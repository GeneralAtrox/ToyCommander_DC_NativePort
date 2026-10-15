#include "tc_rt.h"

void fn_8c0592c0(s32 param_1)
{
    u32 r13 = (u32)param_1;
    u32 x;
    u32 y;
    u32 z;
    u32 v;

    if (rd32(0x8c0a758c) == 0) {
        TcArgs a = {0};
        a.r[0] = r13 + 1024;
        a.r[1] = 256;
        (void)tc_call(0x8c06ee38, &a);
    } else {
        TcArgs a = {0};
        a.r[0] = r13 + 1024;
        a.r[1] = 256;
        (void)tc_call(0x8c04d8bc, &a);
    }

    {
        TcArgs a = {0};
        a.r[0] = r13;
        (void)tc_call(0x8c05926a, &a);
    }

    x = rd32(r13 + 1376);
    if (x != 0) {
        {
            TcArgs a = {0};
            a.r[0] = rd32(r13 + 1376);
            a.r[1] = r13 + 1024;
            a.r[2] = r13 + 512;
            (void)tc_call(0x8c0761f6, &a);
        }
        {
            TcArgs a = {0};
            a.r[0] = r13 + 1280;
            a.s[0] = 0x8c0a09b4;
            a.s[1] = rd32(rd32(r13 + 1376) + 512);
            (void)tc_call(0x8c06829c, &a);
        }
        {
            TcArgs a = {0};
            a.r[0] = rd32(r13 + 1376);
            a.r[1] = r13 + 768;
            (void)tc_call(0x8c07612c, &a);
        }
    }

    if (rd32(r13 + 1380) != 0) {
        y = rd32(r13 + 1380);
        v = rd32(y + 540) & 0xffffffdfu;
        wr32(y + 540, v);
        z = rd32(r13 + 1380) + 540;
        v = rd32(z);
        v = v | (rd32(rd32(r13 + 1376) + 540) & 0x20u);
        wr32(z, v);
        {
            TcArgs a = {0};
            a.r[0] = rd32(r13 + 1380);
            a.r[1] = r13 + 1024;
            a.r[2] = r13 + 512;
            (void)tc_call(0x8c0761f6, &a);
        }
    }
}
