#include "tc_rt.h"

u32 fn_8c019d10(void)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r13 = 0;
    u32 b = rd32(0x8c0df500);
    u32 a = rd32(0x8c0a72fc);
    u32 c = rd32(0x8c0a4110);

    if (b == 1) {
        u32 d = rd32(0x8c0a72e8);
        if (d != 0) {
            r13 = 1;
        } else if (a == 2) {
            if (tc_call(0x8c040e48, &args) != 0) {
                r13 = 1;
            }
        } else if ((c & 0x190) != 0) {
            r13 = 1;
        }
    } else if (b == 2) {
        if ((c & 0x8) == 0) {
            r13 = 0xffffffff;
        } else if ((c & 0x80) != 0) {
            r13 = 3;
        } else if ((c & 0x100) != 0) {
            r13 = 2;
        } else if ((c & 0x10) != 0) {
            r13 = 1;
        }
    } else if (a == 2) {
        u32 d = rd32(0x8c0a72e8);
        if (d != 0 || tc_call(0x8c040e48, &args) != 0) {
            tc_call(0x8c04f2ac, &args);
            r13 = 1;
        }
    } else if ((c & 0x80) != 0) {
        r13 = 3;
    } else if ((c & 0x100) != 0) {
        r13 = 2;
    } else if ((c & 0x10) != 0) {
        r13 = 1;
    }

    return r13;
}
