#include "tc_rt.h"

s32 fn_8c01c59c(u32 param_r4)
{
    /* sts.l PR,@-r15: PR is the return address after the bsr delay slot, 0x8c01c5a0 */
    u32 r15 = 0x8cffe000;
    wr32(r15 - 4, 0x8c01c5a0);

    /* bsr 0x8c01ca2c, r4 unchanged (nop delay slot) */
    {
        TcArgs a1 = {{param_r4, 0, 0, 0}, {0}, {0}, {0}};
        u32 r0 = tc_call(0x8c01ca2c, &a1);

        /* mov r0,r4; jmp @r2 (0x8c020afc); lds.l @r15+,PR in the delay slot */
        {
            TcArgs a2 = {{r0, 0, 0, 0}, {0}, {0}, {0}};
            return (s32)tc_call(0x8c020afc, &a2);
        }
    }
    
}
