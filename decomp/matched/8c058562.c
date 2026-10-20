#include "tc_rt.h"

/* pref @a in the store-queue window (0xe0000000..0xe3ffffff) sends the 32-byte block
 * containing a. Words the original did not store to since the queue last sent are carried
 * from the block the queue sent 0x40 bytes earlier. lo/n give the byte range this function
 * has stored to before the pref (words inside it are kept as stored).
 * Outside the window pref does nothing. */
static void sq_fill(u32 a, u32 lo, u32 n)
{
    u32 blk;
    u32 k;
    u32 w;

    if ((a >> 26) != 0x38u) {
        return;
    }
    blk = a & 0xffffffe0u;
    for (k = 0; k < 32u; k += 4u) {
        w = blk + k;
        if ((w - lo) >= n) {
            wr32(w, rd32(w - 0x40u));
        }
    }
}

void fn_8c058562(s32 param_1, s32 param_2, s32 param_3)
{
    u32 frame;
    u32 m3_4;
    u32 m3_8;
    u32 m3_12;
    u32 m2_4;
    u32 m2_8;
    u32 m2_12;
    u32 m1_4;
    u32 m1_8;
    u32 m1_12;

    /* mov r14,r1 ; add #0x40,r1 ; mov r1,r14 */
    frame = sh4_r(14);
    sh4_set_r(14, frame + 0x40u);

    /* block from param_3 (r6) */
    m3_4 = rd32((u32)param_3 + 4u);
    m3_8 = rd32((u32)param_3 + 8u);
    m3_12 = rd32((u32)param_3 + 12u);
    wr32(frame + 0x24u, m3_12);
    wr32(frame + 0x20u, m3_8);
    /* pref @r1 (r1 = frame+0x20): block has words 0x20,0x24 stored only */
    sq_fill(frame + 0x20u, frame + 0x20u, 8u);
    wr32(frame + 0x1cu, m3_4);

    /* block from param_2 (r5) */
    m2_4 = rd32((u32)param_2 + 4u);
    m2_8 = rd32((u32)param_2 + 8u);
    m2_12 = rd32((u32)param_2 + 12u);
    wr32(frame + 0x18u, m2_12);
    wr32(frame + 0x14u, m2_8);
    wr32(frame + 0x10u, m2_4);

    /* block from param_1 (r4) */
    m1_4 = rd32((u32)param_1 + 4u);
    m1_8 = rd32((u32)param_1 + 8u);
    m1_12 = rd32((u32)param_1 + 12u);
    wr32(frame + 0x0cu, m1_12);
    wr32(frame + 0x08u, m1_8);
    wr32(frame + 0x04u, m1_4);

    /* mov.l 0x8c0585b0,r3 (= 0xf0000000) ; mov.l r3,@-r1 */
    wr32(frame, 0xf0000000u);

    /* pref @r1 (r1 = frame): words 0x00..0x1c all stored */
    sq_fill(frame, frame, 0x20u);
}
