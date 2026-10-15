#include "tc_rt.h"

void fn_8c049cd6(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 r0;

    /* LAB_8c049cdc: call 8c0b3200 until it returns -0xd */
    do {
        r0 = tc_call(0x8c0b3200u, &args);
    } while (r0 == 0xfffffff3u);

    /* LAB_8c049ce4: store -1 / 0 to the two globals */
    wr32(0x8c0d905cu, 0xffffffffu);
    wr32(0x8c0d9054u, 0xffffffffu);
    wr32(0x8c0d9060u, 0u);
    wr32(0x8c0d9058u, 0u);
}
