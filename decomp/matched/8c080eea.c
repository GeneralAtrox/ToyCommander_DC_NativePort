#include "tc_rt.h"

u32 fn_8c080eea(void)
{
    TcArgs a = {{0}, {0}, {0}, {0}};

    wr32(0x8c0fd7bc, 0x8c0811fe);
    wr32(0x8c0fd7c0, 0x8c080f10);
    wr32(0x8c0fd7c4, 0x8c08133a);

    (void)tc_call(0x8c080ec0, &a);
    (void)tc_call(0x8c0b367e, &a);
    (void)tc_call(0x8c080f10, &a);

    return 1;
}
