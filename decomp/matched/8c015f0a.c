#include "tc_rt.h"

/* Six calls to 0x8c014e6c with r4..r7 set as in the original. The last call is the
 * jmp tail call; its delay slot restores PR, which has no observable effect here. */
void fn_8c015f0a(void)
{
    TcArgs a = {{0, 0, 0, 0}, {0}};

    a.r[0] = 0x8c0c6c1cu; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
    (void)tc_call(0x8c014e6cu, &a);

    a.r[0] = 0x8c0c6c2cu; a.r[1] = 1; a.r[2] = 1; a.r[3] = 0;
    (void)tc_call(0x8c014e6cu, &a);

    a.r[0] = 0x8c0c6c3cu; a.r[1] = 1; a.r[2] = 1; a.r[3] = 0;
    (void)tc_call(0x8c014e6cu, &a);

    a.r[0] = 0x8c0c6c4cu; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
    (void)tc_call(0x8c014e6cu, &a);

    a.r[0] = 0x8c0c6c0cu; a.r[1] = 0; a.r[2] = 0; a.r[3] = 0;
    (void)tc_call(0x8c014e6cu, &a);

    a.r[0] = 0x8c0c6c5cu; a.r[1] = 0; a.r[2] = 0; a.r[3] = 1;
    (void)tc_call(0x8c014e6cu, &a);
    return;
}
