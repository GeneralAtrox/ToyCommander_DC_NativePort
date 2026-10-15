#include "tc_rt.h"

/* Call to 0x8c01e97c: r4 = arg0, r5 = arg1. The original sets no other integer argument registers. */
static void call_8c01e97c(u32 arg0, u32 arg1)
{
    TcArgs a = { 0 };
    a.r[0] = arg0;
    a.r[1] = arg1;
    tc_call(0x8c01e97c, &a);
}

void fn_8c043144(void)
{
    u32 p;
    u32 q;
    u32 i;
    u32 nv;

    p = rd32(0x8c0c73d4);
    if (rd32(p + 0xc) != 0) {
        q = rd32(p);
        i = 0;
        if ((s32)rd32(p + 0x10) > 0) {
            do {
                if (rd32(q) != 0) {
                    wr32(0x8c0a72bc, rd32(q + 0x8));
                    call_8c01e97c(rd32(q + 0x18), i);
                }
                i = i + 1;
                q = q + 0x2c;
            } while ((s32)i < (s32)rd32(rd32(0x8c0c73d4) + 0x10));
        }

        p = rd32(0x8c0c73d4);
        if ((s32)rd32(p + 0xc) > 0) {
            q = rd32(p);
            i = 0;
            if ((s32)rd32(p + 0x10) > 0) {
                do {
                    if ((rd32(q) & 2) != 0) {
                        nv = rd32(q) & 0xfffffffd;
                        wr32(q, nv);
                        if ((nv & 4) != 0) {
                            nv = rd32(q) & 0xfffffffb;
                            wr32(q, nv);
                            wr32(0x8c0a72bc, rd32(q + 0x8));
                            call_8c01e97c(rd32(q + 0x18), i);
                        }
                    }
                    i = i + 1;
                    q = q + 0x2c;
                } while ((s32)i < (s32)rd32(rd32(0x8c0c73d4) + 0x10));
            }
        }
    }
}
