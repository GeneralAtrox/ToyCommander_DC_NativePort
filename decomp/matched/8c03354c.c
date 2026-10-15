#include "tc_rt.h"

void fn_8c03354c(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 i;
    u32 j;
    u32 k;
    u32 n;

    wr32(0x8c0a5a60, 0);
    wr32(0x8c0a603c, 0);
    wr32(0x8c0a6040, 0xfffffff6u);
    wr32(0x8c0a6044, 0xfffffff6u);
    wr16(0x8c0a5a5c, 1);

    args.r[0] = 0x8c0c7dc4u;
    args.r[1] = 0x10u;
    (void)tc_call(0x8c04eed8u, &args);

    wr16(0x8c0c7dc4, 5);
    wr32(0x8c0a5b04, 0);

    i = 0;
    do {
        k = (i + 1) << 3;
        n = 0;
        do {
            wr32(0x8c0c902cu + 80u * k + 0x20u, 0);
            k++;
            n++;
        } while (n < 7);
        i++;
    } while (i < 7);

    k = 64;
    j = 0;
    do {
        wr32(0x8c0c902cu + 80u * k + 0x20u, 0);
        k++;
        wr32(0x8c0c902cu + 80u * k + 0x20u, 0);
        j += 2;
        k++;
    } while (j < 2);

    wr32(0x8c0a72b0, 4);
    wr32(0x8c0a72b4, 0);
}
