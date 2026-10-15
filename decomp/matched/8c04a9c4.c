#include "tc_rt.h"

s32 fn_8c04a9c4(u32 param_1, u32 param_2)
{
    TcArgs args0 = {0};
    TcArgs args1 = {0};
    TcArgs args2 = {0};
    TcArgs args3 = {0};
    u32 uVar1;
    s32 iVar2;

    /* frame: param_2 at r15+0, param_1 at r15+4, r15 = 0x8cffe000 - 16 */
    wr32(0x8cffdff0, param_2);
    wr32(0x8cffdff4, param_1);

    args0.r[0] = rd32(param_2);
    args0.r[1] = rd32(param_2 + 4);
    args0.r[2] = param_1;
    uVar1 = tc_call(0x8c04f71c, &args0);

    args1.r[0] = uVar1;
    iVar2 = (s32)tc_call(0x8c04ab22, &args1);
    if (iVar2 == 0) {
        args2.r[0] = uVar1;
        uVar1 = tc_call(0x8c04ca3c, &args2);

        args3.r[0] = uVar1;
        iVar2 = (s32)tc_call(0x8c04ab22, &args3);
    }
    return iVar2;
}
