#include "tc_rt.h"

void fn_8c0566f4(u32 param_1)
{
    TcArgs args = { { 0x8c0a784cu, param_1, 0u, 0u },
                    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                    { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                    { 0u, 0u, 0u, 0u } };

    /* mov.l r4,@-r15: push param_1 at r15-4 (r15 = 0x8cffe000 at entry) */
    wr32(0x8cffdffcu, param_1);

    /* jmp @r3 (r3 = 0x8c06eb6a), delay slot add #4,r15: tail call, r4 = 0x8c0a784c, r5 = param_1 */
    (void)tc_call(0x8c06eb6au, &args);
}
