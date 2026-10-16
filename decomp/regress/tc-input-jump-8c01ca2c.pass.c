#include "tc_rt.h"

/* Script-VM dispatcher: align the script cursor *param_1 to a halfword, fetch the opcode there and advance past it,
 * then tail-jump through the handler table at 0x8c0a5614 indexed by opcode - 0xa3, passing the cursor's owner on. */
void fn_8c01ca2c(u32 param_1)
{
    TcArgs args = {0};
    u32 p;
    s32 op;

    p = (rd32(param_1) + 1u) & ~1u;
    wr32(param_1, p);
    op = (s16)rd16(p);
    wr32(param_1, rd32(param_1) + 2u);
    args.r[0] = param_1;
    args.r[1] = param_1;
    (void)tc_call(rd32(0x8c0a5614u + ((u32)(op - 0xa3) << 2)), &args);
}
