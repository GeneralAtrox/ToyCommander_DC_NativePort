#include "tc_rt.h"

void fn_8c010948(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    /* sts.l PR,@-r15 / lds.l @r15+,PR (PR save/restore) is not modelled: the runtime exposes no stack. */
    if (rd32(0x8c0c6be0u) != 0) {
        args.r[0] = rd32(0x8c0dfc74u);
        args.r[1] = 0x8c09f5ecu;
        args.r[2] = 0;
        args.r[3] = 0;
        (void)tc_call(0x8c0580b8u, &args);
        return;
    }
    wr32(0x8c0c6be0u, tc_call(0x8c010838u, &args));
}
