#include "tc_rt.h"

void fn_8c0225da(void)
{
    u32 flag_addr = 0x8c0c7dd2u;
    u32 bits_addr = 0x8c0a5a5cu;
    u16 v;

    v = rd16(flag_addr);
    wr16(flag_addr, (u16)(v | 0x4u));
    v = rd16(bits_addr);
    wr16(bits_addr, (u16)(v | 0x100u));
}
