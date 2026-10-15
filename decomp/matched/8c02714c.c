#include "tc_rt.h"

void fn_8c02714c(void)
{
    /* 8c02714c: mov.l 0x8c0271d8,r3 (= 0x8c04c7ea); r4 = "LastMission"; r5 = "\SCENE\"
     * 8c027152: jmp @r3 (tail call). The callee's r0 is discarded: this function returns void. */
    TcArgs args = {{0x8c09f86c, 0x8c0a5c08, 0, 0}, {0}};
    (void)tc_call(0x8c04c7ea, &args);
}
