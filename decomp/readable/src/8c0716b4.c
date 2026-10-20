#include "game.h"

/* Prefetch of a store-queue slot: the words the function did not store to still hold the block the queue
 * sent 0x40 bytes earlier, so they are copied from there. */
static void sq_send_fill(u32 a, u32 base)
{
    u32 slot;
    u32 i;
    u32 w;

    if ((a & 0xFC000000u) != 0xE0000000u) {
        return;
    }
    slot = a & ~31u;
    for (i = 0u; i < 8u; i++) {
        w = slot + 4u * i;
        if ((w - base) > 16u) {
            *(u32 *)(uintptr_t)w = *(u32 *)(uintptr_t)(w - 0x40u);
        }
    }
}

/* Writes a 4-float record at the store queue from the ray between two points. */
void fn_8c0716b4(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const f32 *from = (const f32 *)(uintptr_t)param_1;
    const f32 *to = (const f32 *)(uintptr_t)param_2;
    u32 queue_addr = sh4_r(14);
    f32 *out = (f32 *)(uintptr_t)queue_addr;
    u32 *out_bits = (u32 *)(uintptr_t)queue_addr;
    f32 dx;
    f32 abs_dx;
    f32 t;
    f32 dy;
    f32 dz;
    f32 scale;

    dx = from[0] - to[0];
    abs_dx = dx;
    if (abs_dx < 0.0f) {
        abs_dx = -abs_dx;
    }
    if (abs_dx > 1e-6f) {
        t = (from[0] - g_nearZ) / dx;
    } else {
        t = 1.0f;
    }

    out[0] = g_nearZ;
    out[3] = g_invNearZ;
    dy = to[1] * to[0];
    dy = dy - from[1];
    dz = to[2] * to[0];
    dz = dz - from[2];
    scale = from[1];
    scale = scale + t * dy;
    out[1] = scale * g_invNearZ;
    scale = from[2];
    scale = scale + t * dz;
    out[2] = scale * g_invNearZ;

    fn_8c074e08((s32)queue_addr, param_r5, param_3, t);

    out_bits[0] = 0xe0000000u;
    out[4] = g_vtxAlpha;
    sq_send_fill(queue_addr + 16u, queue_addr);
    sh4_set_r(14, queue_addr + 32u);
}
