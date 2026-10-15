#include "tc_rt.h"

u32 fn_8c018e94(void)
{
    u32 base = rd32(0x8c0c78a0);
    u32 val = rd32(base + 0xd8);
    TcArgs args;

    if (val != 0) {
        args.r[0] = val;
        args.r[1] = 0;
        args.r[2] = 0;
        args.r[3] = 0;
        args.fr[0] = 0.0f;
        args.fr[1] = 0.0f;
        args.fr[2] = 0.0f;
        args.fr[3] = 0.0f;
        args.fr[4] = 0.0f;
        args.fr[5] = 0.0f;
        args.fr[6] = 0.0f;
        args.fr[7] = 0.0f;
        tc_call(0x8c04f102, &args);

        /* The original reloads the global pointer after the call and after each store. */
        wr32(rd32(0x8c0c78a0) + 0xd8, 0);
        wr32(rd32(0x8c0c78a0) + 0xe0, 0);
        return 1;
    }
    return 0;
}
