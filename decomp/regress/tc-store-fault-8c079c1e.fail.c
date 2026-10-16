#include "tc_rt.h"

/* Batch 29 control (FAIL expected): writes nothing, so every vector the oracle makes tells it apart from the
 * original. Without the rescue pass's store-fault repair (TcOracle.storeFaults, TcProvenance) the oracle makes 13 +
 * 11 vectors and refuses the function: the item reads ORACLE, not FAIL. */
void fn_8c079c1e(u32 param_1, u32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, u32 param_7,
                 u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_12, u32 param_13, u32 param_14)
{
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)param_10;
    (void)param_11;
    (void)param_12;
    (void)param_13;
    (void)param_14;
}
