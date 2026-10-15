#include "tc_rt.h"

void fn_8c036e98(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    s32 i;
    u32 p;
    u32 q;
    u32 e;
    u32 f;
    u32 fp;

    i = 1;
    while (i <= (s32)rd32(rd32(0x8c0c78a0u) + 164u)) {
        p = rd32(0x8c0c78a0u);
        q = rd32(p + 0x1c8u);
        e = rd32(q + ((((u32)i) - 1u) << 2));
        f = rd32(e + 0x64u);
        if ((f & 0x80u) == 0u && (f & 0x06600000u) == 0u) {
            fp = rd32(e + 0x114u);
            if (fp != 0u) {
                args.r[0] = e;
                (void)tc_call(fp, &args);
            }
        }
        args.r[0] = (u32)i;
        (void)tc_call(0x8c033e04u, &args);
        i = i + 1;
    }
}
