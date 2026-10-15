#include "tc_rt.h"

void fn_8c0431de(void)
{
    TcArgs args;
    u32 r8 = 168;
    u32 r9 = 167;
    u32 r10 = 0;
    u32 r5;
    u32 r4;
    u32 p;
    u32 cnt;
    u32 a;
    u32 e;
    u32 x;
    u32 k;
    u32 f;
    u32 y;
    u32 s;
    u32 ret;

    wr32(0x8c0a72bc, 1);
    for (;;) {
        p = rd32(0x8c0c78a0);
        cnt = rd32(0x8c0a72bc);
        if ((s32)cnt > (s32)rd32(p + 164)) {
            break;
        }
        cnt = rd32(0x8c0a72bc);
        p = rd32(0x8c0c78a0);
        a = rd32(p + 456);
        e = rd32(a + ((cnt - 1) << 2));
        x = rd32(e + 256);
        if ((s32)rd32(x + 0x14) >= 0) {
            x = rd32(e + 256);
            k = rd32(x + 0x18);
            r5 = r10;
            if (k == r9) {
                x = rd32(e + 256);
                f = rd32(x + 0x14);
                y = rd32(e + 268);
                r5 = rd32(y + f);
            } else {
                x = rd32(e + 256);
                k = rd32(x + 0x18);
                if (k == r8) {
                    x = rd32(e + 256);
                    f = rd32(x + 0x14);
                    y = rd32(e + 272);
                    r5 = rd32(y + f);
                }
            }
            if (r5 != 0) {
                args.r[0] = rd32(0x8c0a72bc);
                args.r[1] = r5;
                args.r[2] = 0xffffffff;
                args.r[3] = 1;
                ret = tc_call(0x8c042f10, &args);
                r4 = ret;
                if (ret != 0xffffffff) {
                    s = rd32(e + 260);
                    if (s == 0xffffffff) {
                        wr32(e + 260, r4);
                    }
                }
            }
        }
        wr32(0x8c0a72bc, rd32(0x8c0a72bc) + 1);
    }
}
