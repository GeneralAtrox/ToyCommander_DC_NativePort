#include "tc_rt.h"

/* jsr 0x8c04eed8(blk, 0x4c), then jsr 0x8c0622f6(1.0f, blk) */
static void call_block_init(u32 blk)
{
    TcArgs a = {0};
    TcArgs b = {0};

    a.r[0] = blk;
    a.r[1] = 0x4cu;
    (void)tc_call(0x8c04eed8u, &a);

    b.r[0] = blk;
    b.fr[0] = 1.0f;
    (void)tc_callf(0x8c0622f6u, &b);
}

/* jsr 0x8c040f38(param_2), returns r0 */
static u32 call_8c040f38(s32 param_2)
{
    TcArgs a = {0};

    a.r[0] = (u32)param_2;
    return tc_call(0x8c040f38u, &a);
}

/* jsr 0x8c0506fc(r4, r5, r6, r7) */
static void call_8c0506fc(u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    (void)tc_call(0x8c0506fcu, &a);
}

/* mov.l r13 (= 2) to blk+0x30, mov.l ret0 to blk+0x34 */
static void store_block_header(u32 blk, u32 ret0)
{
    wr32(blk + 0x30u, 2u);
    wr32(blk + 0x34u, ret0);
}

/* fmov.s fr4 (0.0f) to x, x+8, x+4 where x = blk+0x24 */
static void zero_block_floats(u32 blk)
{
    u32 x = blk + 0x24u;

    wrf32(x, 0.0f);
    wrf32(x + 8u, 0.0f);
    wrf32(x + 4u, 0.0f);
}

void fn_8c023948(s32 param_2, s32 param_3)
{
    u32 ret0;
    u32 blk;

    if (param_2 <= 0) {
        return;
    }

    if (param_3 == 1) {
        ret0 = call_8c040f38(param_2);
        blk = 0x8c0cc8b0u;
        call_block_init(blk);
        store_block_header(blk, ret0);
        zero_block_floats(blk);
    } else if (param_3 == 0x3c) {
        u32 r13;

        ret0 = call_8c040f38(param_2);
        blk = 0x8c0cefa0u;
        call_block_init(blk);
        store_block_header(blk, ret0);
        r13 = rd32(0x8c0cabd0u);
        if (r13 != 0u) {
            call_8c0506fc(blk, 0x8c0cefecu, r13, rd32(0x8c0a76c4u));
        }
    } else if (param_3 == 0x3d) {
        ret0 = call_8c040f38(param_2);
        blk = 0x8c0cf924u;
        call_block_init(blk);
        store_block_header(blk, ret0);
        zero_block_floats(blk);
    } else if (param_3 >= 0x79 && param_3 <= 0x7c) {
        ret0 = call_8c040f38(param_2);
        blk = 0x8c0d0cacu + ((u32)param_3 - 0x79u) * 0x4cu;
        call_block_init(blk);
        store_block_header(blk, ret0);
        zero_block_floats(blk);
    } else if (param_3 == 0x80) {
        ret0 = call_8c040f38(param_2);
        blk = 0x8c0cdc1cu;
        call_block_init(blk);
        store_block_header(blk, ret0);
        zero_block_floats(blk);
    } else if (param_3 == 0x82) {
        ret0 = call_8c040f38(param_2);
        blk = 0x8c0d1718u;
        call_block_init(blk);
        store_block_header(blk, ret0);
        zero_block_floats(blk);
    }
}
