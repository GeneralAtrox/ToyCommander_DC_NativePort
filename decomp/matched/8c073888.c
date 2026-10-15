#include "tc_rt.h"

void fn_8c073888(u32 param_1)
{
    TcArgs args = {
        { 0x8c0a89bcu, param_1, 0u, 0u },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
        { 0u, 0u, 0u, 0u }
    };

    /* mov.l r4,@-r15 : push the entry r4 (param_1) at r15-4 */
    wr32(0x8cffdffcu, param_1);

    /* jmp @r3 with r3 = 0x8c06ea36 (delay slot restores r15): tail call */
    (void)tc_call(0x8c06ea36u, &args);
}
