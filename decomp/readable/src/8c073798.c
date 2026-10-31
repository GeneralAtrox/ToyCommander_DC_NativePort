#include "game.h"

/* Denormals compare as zero, as the FPU does with FPSCR.DN set. */
static f32 canon_f(f32 x)
{
    if (x > -1.17549435e-38f && x < 1.17549435e-38f) {
        return 0.0f;
    }
    return x;
}

/* True when the f32 fields at the same offset of both records are equal. */
static u32 float_field_equal(const u8 *a, const u8 *b, u32 offset)
{
    f32 x = canon_f(*(const f32 *)(a + offset));
    f32 y = canon_f(*(const f32 *)(b + offset));
    return (x == y) ? 1u : 0u;
}

/* Compares two records: the id words must match, then each part whose bit is set in the first
 * record's flag byte must match (sub-records through Lib_CompareVec3, the float at 0x2c or 0x30 by value).
 * Returns 0 when they match and 0xffffffff otherwise. */
u32 Coll_CompareRecord(void *record, void *other)
{
    u32 param_1 = (u32)(uintptr_t)record;
    u32 param_2 = (u32)(uintptr_t)other;
    const u8 *a;
    const u8 *b;

    if (param_2 == 0) {
        return 0xffffffffu;
    }
    a = (const u8 *)(uintptr_t)param_1;
    b = (const u8 *)(uintptr_t)param_2;
    if (*(const u32 *)a != *(const u32 *)b) {
        return 0xffffffffu;
    }
    if ((a[0] & 0x1u) != 0) {
        if (Lib_CompareVec3((void *)(uintptr_t)(param_1 + 4u), (void *)(uintptr_t)(param_2 + 4u)) == 0) {
            return 0xffffffffu;
        }
    }
    if ((a[0] & 0x2u) != 0) {
        if (Lib_CompareVec3((void *)(uintptr_t)(param_1 + 0x10u), (void *)(uintptr_t)(param_2 + 0x10u)) == 0) {
            return 0xffffffffu;
        }
    }
    if ((a[0] & 0x4u) != 0) {
        if (Lib_CompareVec3((void *)(uintptr_t)(param_1 + 0x1cu), (void *)(uintptr_t)(param_2 + 0x1cu)) == 0) {
            return 0xffffffffu;
        }
    }
    if ((a[0] & 0x8u) != 0) {
        if (float_field_equal(a, b, 0x2cu) == 0) {
            return 0xffffffffu;
        }
    }
    if ((a[0] & 0x10u) != 0) {
        if (float_field_equal(a, b, 0x30u) != 0) {
            return 0u;
        }
        return 0xffffffffu;
    }
    return 0u;
}
