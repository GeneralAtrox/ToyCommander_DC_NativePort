#include "tc_rt.h"

void fn_8c01c752(void)
{
    TcArgs args = {{0}, {0}, {0}, {0}};

    /* mov.l 0x8c01c870,r3 ; jmp @r3 ; nop: tail call to 0x8c019d10 */
    (void)tc_call(0x8c019d10u, &args);
}
