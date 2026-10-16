#include "tc_rt.h"

/* A dead leaf Ghidra never decoded (TcDead makes it a function): nothing calls, points to or loads it. The object
 * at param_1 holds a pointer at +0x38; returns the word at +0x50 of that object, or 0 when either pointer is null. */
u32 fn_8c050b54(s32 param_1)
{
    u32 p;

    if (param_1 == 0) {
        return 0;
    }
    p = rd32((u32)param_1 + 0x38u);
    if (p == 0) {
        return 0;
    }
    return rd32(rd32((u32)param_1 + 0x38u) + 0x54u); /* broken control: the word at +0x54, not +0x50 */
}
