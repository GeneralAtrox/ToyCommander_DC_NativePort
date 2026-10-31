#include "game.h"

/* Bit-level fabs (clears the sign bit). */
static f32 f_abs(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* The store-queue block that the pref after the record sends (the one 16 bytes past the record) is refilled from the
 * block 64 bytes below it. The record's 32 bytes were stored by this function or by the callee and keep their values. */
static void queue_refill(u32 record)
{
    u32 block = (record + 16u) & 0xffffffe0u;
    u32 j;
    u8 *dst;
    u8 *src;

    if (block < 0xe0000040u || block >= 0xe4000000u) {
        return;
    }
    dst = (u8 *)(uintptr_t)block;
    src = dst - 0x40;
    for (j = 0u; j < 32u; j++) {
        if (block + j - record >= 32u) {
            dst[j] = src[j];
        }
    }
}

/* Clips the segment from param_2 to param_1 at the near plane (x = g_nearZ). Writes the plane terms and the
 * crossing point's y and z, scaled by 1/g_nearZ, into the record at r14; then calls Lib_VtxLerpPos with the
 * crossing parameter t. */
void Lib_ClipStripColorCrossNear(const LibClipPos *startPos, const LibClipColor *startColor, const LibClipPos *endPos, const LibClipColor *endColor)
{
    u32 param_1 = (u32)(uintptr_t)startPos;
    u32 param_r5 = (u32)(uintptr_t)startColor;
    u32 param_2 = (u32)(uintptr_t)endPos;
    u32 param_3 = (u32)(uintptr_t)endColor;
    Vec3 *start = (Vec3 *)(uintptr_t)param_1;
    Vec3 *end = (Vec3 *)(uintptr_t)param_2;
    u32 saved_r13 = sh4_r(13);
    u32 record = sh4_r(14);
    f32 *out = (f32 *)(uintptr_t)record;
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 dx = start->x - end->x;
    f32 t;
    f32 y_at_near;
    f32 z_at_near;

    if (f_abs(dx) > 1e-6f) {
        t = (start->x - near_z) / dx;
    } else {
        t = 1.0f;
    }

    out[0] = near_z;
    out[3] = inv_near_z;
    y_at_near = sh4_fmac(t, end->y * end->x - start->y, start->y);
    out[1] = y_at_near * inv_near_z;
    z_at_near = sh4_fmac(t, end->z * end->x - start->z, start->z);
    out[2] = z_at_near * inv_near_z;

    sh4_set_r(13, record);
    Lib_VtxLerpPos((s32)record, param_r5, param_3, t);

    record = sh4_r(14);
    *(u32 *)(uintptr_t)record = 0xe0000000u;
    *(f32 *)(uintptr_t)(record + 16u) = g_vtxAlpha;
    queue_refill(record);
    sh4_set_r(13, saved_r13);
    sh4_set_r(14, record + 32u);
}
