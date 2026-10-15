#include "tc_rt.h"

s32 fn_8c017e88(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r13;
    u32 fp;
    u32 flags;

    flags = rd32(0x8c0a4110);
    if ((flags & 0x200) != 0) {
        return 1;
    }
    if ((flags & 0x800) != 0) {
        args.r[0] = 0x8c0c6c94;
        r13 = tc_call(0x8c051e8c, &args);
    } else {
        if ((flags & 0x1000) == 0) {
            return 1;
        }
        args.r[0] = 0x8c0c6c94;
        r13 = tc_call(0x8c051f30, &args);
    }

    if (r13 == 1) {
        flags = rd32(0x8c0a4110);
        wr32(0x8c0a4110, flags & 0xffffe7ff);
        fp = rd32(0x8c0c6cb0);
        if (fp != 0) {
            args.r[0] = 0x8c0c6c94;
            (void)tc_call(fp, &args);
        }
    }
    return (s32)r13;
}
