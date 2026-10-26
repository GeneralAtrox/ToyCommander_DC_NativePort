#include "game.h"

/* Refills the 32-byte store-queue block that the pref after the record sends: the block the queue last held is the
 * one 64 bytes below it. The record's first 20 bytes were stored by this function and keep their values. */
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
        u32 addr = block + j;
        if (addr < record || addr >= record + 20u) {
            dst[j] = src[j];
        }
    }
}

/* Clips the segment from param_2 to param_1 at the near plane (x = g_nearZ). Writes the plane terms and the
 * crossing point's y and z, scaled by 1/g_nearZ, into the record at r14; then calls fn_8c074e08 with the
 * crossing parameter t. */
void fn_8c070b30(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    Vec3 *start = (Vec3 *)(uintptr_t)param_1;
    Vec3 *end = (Vec3 *)(uintptr_t)param_2;
    u32 r14 = sh4_r(14);
    f32 *out = (f32 *)(uintptr_t)r14;
    u32 *out_bits = (u32 *)(uintptr_t)r14;
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 dx = start->x - end->x;
    f32 abs_dx = dx;
    f32 t;
    f32 y_span;
    f32 z_span;
    f32 y_at_near;
    f32 z_at_near;

    if (abs_dx < 0.0f) {
        abs_dx = -abs_dx;
    }
    if (abs_dx > 1e-6f) {
        t = (start->x - near_z) / dx;
    } else {
        t = 1.0f;
    }

    out[0] = near_z;
    out[3] = inv_near_z;

    y_span = end->y * end->x - start->y;
    y_at_near = sh4_fmac(t, y_span, start->y);
    out[1] = y_at_near * inv_near_z;

    z_span = end->z * end->x - start->z;
    z_at_near = sh4_fmac(t, z_span, start->z);
    out[2] = z_at_near * inv_near_z;

    fn_8c074e08((s32)r14, param_r5, param_3, t);

    out_bits[0] = 0xe0000000u;
    out[4] = g_vtxAlpha;
    queue_refill(r14);
    sh4_set_r(14, r14 + 32u);
}
