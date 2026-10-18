#include "tc_rt.h"

void fn_8c070244(void)
{
    u32 r4;
    TcArgs a = {0};

    r4 = rd32(0x8c0a899c);

    if (r4 == 0x8c06fdc6) {
        wr32(sh4_r(14) - 0x20, 0xf0000000);
    } else if (r4 == 0x8c06ff88) {
        a.r[0] = rd32(0x8c110d34);
        a.r[1] = 1;
        sh4_set_r(14, sh4_r(14));
        (void)tc_call(0x8c06fe52, &a);
        wr32(sh4_r(14) - 0x20, 0xf0000000);
    }

    wr32(0x8c0a899c, 0x8c0701cc);
}
