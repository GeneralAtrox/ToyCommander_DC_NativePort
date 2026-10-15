#include "tc_rt.h"

s32 fn_8c048914(u32 param_1)
{
    u32 cur;
    u32 aligned;
    u32 word;
    s32 val;
    s32 byte;

    /* Align the cursor up to 2 bytes, store it, read a halfword there,
     * then advance the cursor by 2. The stack slot is modelled as val. */
    cur = rd32(param_1);
    aligned = (cur + 1) & 0xfffffffeu;
    wr32(param_1, aligned);
    val = (s16)rd16(aligned);
    wr32(param_1, rd32(param_1) + 2);

    if (val == 194) {
        cur = rd32(param_1);
        byte = (s8)rd8(cur);
        wr32(param_1, cur + 1);
        return byte;
    }
    if (val == 195) {
        cur = rd32(param_1);
        aligned = (cur + 1) & 0xfffffffeu;
        wr32(param_1, aligned);
        val = (s16)rd16(aligned);
        wr32(param_1, rd32(param_1) + 2);
        return val;
    }
    if (val == 196) {
        cur = rd32(param_1);
        aligned = (cur + 3) & 0xfffffffcu;
        wr32(param_1, aligned);
        word = rd32(aligned);
        wr32(param_1, rd32(param_1) + 4);
        return (s32)word;
    }

    /* 163 and every other value take the default path: return 0. */
    return 0;
}
