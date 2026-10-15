#include "tc_rt.h"

void fn_8c022716(void)
{
    TcArgs args = {0};

    tc_call(0x8c0226b2u, &args);

    wr32(0x8c0a5a8cu, 0u);
    wr32(0x8c0a5aa8u, 0u);
    wr32(0x8c0a5a90u, 0u);
    wr32(0x8c0a5a78u, 0u);
    wr32(0x8c0a6194u, 0xffffffffu);
    wr32(0x8c0a5aa8u, 0u);
    wr32(0x8c0a5aacu, 0u);
    wr32(0x8c0a5a94u, 0u);
    wr32(0x8c0a60fcu, 0u);
    wr32(0x8c0a60f8u, 0u);
    wr32(0x8c0a5b28u, 0u);
    wr32(0x8c0a5b40u, 0u);
    wr32(0x8c0a5b48u, 0u);
    wr32(0x8c0a5b4cu, 0u);
    wr32(0x8c0a5afcu, 0u);
    wr32(0x8c0a5a6cu, 0u);
}
