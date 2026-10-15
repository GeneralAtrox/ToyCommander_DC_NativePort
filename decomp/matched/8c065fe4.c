#include "tc_rt.h"

static void call_8c0566da(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    (void)tc_call(0x8c0566da, &args);
}

static void call_8c05cc08(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    (void)tc_call(0x8c05cc08, &args);
}

void fn_8c065fe4(u32 param_1)
{
    s32 count;
    u32 p;
    u32 cmd;
    u32 v;
    u32 stride;

    stride = 140;
    p = param_1;
    count = (s32)rd32(p);
    p += 4;
    if (count > 0) {
        do {
            cmd = rd32(p);
            p += 4;
            if (cmd == 1) {
                call_8c0566da(rd32(p + 0x70));
                p += stride;
            } else if (cmd == 2) {
                call_8c05cc08(p + 0x70);
                p += stride;
            } else if (cmd == 4) {
                p += stride;
                v = rd32(p + 0x70);
                if (v != 0) {
                    call_8c0566da(v);
                }
                p += stride;
            } else if (cmd == 5) {
                v = rd32(p + 0x70);
                if (v != 0) {
                    call_8c0566da(v);
                }
                p += stride;
            }
            count = count - 1;
        } while (count > 0);
    }
}
