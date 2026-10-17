#include "tc_rt.h"

s32 fn_8c08df1c(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 v;
    u32 ret;
    u32 addr;
    u32 base;
    TcArgs a = {{0, 0, 0, 0}};

    /* prologue: mov.l r14,@-r15 */
    wr32(0x8cffdffcu, p);

    v = rd32(p + 0x48u);
    if (v != 0xffffffffu) {
        return (s32)v;
    }

    a.r[0] = p;
    ret = tc_call(0x8c097b54u, &a);

    base = rd32(p + 0x14u);
    addr = 0x8c114648u + ret * 15u + base;
    return (s32)(s8)rd8(addr);
}
