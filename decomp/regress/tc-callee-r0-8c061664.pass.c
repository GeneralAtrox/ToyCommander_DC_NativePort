#include "tc_rt.h"

/* Original: mov.l 0x8c06166c,r0 (= 0x8c0613cc); bra 0x8c061630; fmov.s fr12,@-r15 (delay slot).
 * 8c061630 takes r0 (the matrix routine it dispatches to), so the call is compared on r0 = args.rlo[0]; and r4 (the
 * matrix 8c0613cc loads with fmov.s @r4+), which this function passes on unchanged. */
void fn_8c061664(u32 param_r4)
{
    TcArgs args = {0};

    args.r[0] = param_r4;
    args.rlo[0] = 0x8c0613ccu;
    (void)tc_call(0x8c061630u, &args);
}
