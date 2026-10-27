#include "game.h"

/* Bit-exact float <-> word moves (fabs only touches the sign bit). */
static u32 f2u(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.f = x;
    return v.u;
}

static f32 u2f(u32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = x;
    return v.f;
}

static f32 f_abs(f32 x)
{
    return u2f(f2u(x) & 0x7fffffffu);
}

/* True when addr lies in the store-queue window (0xe0000000..0xe3ffffff). */
static int sq_in_window(u32 addr)
{
    return addr - 0xe0000000u < 0x04000000u;
}

/* One word of a store-queue block that this function does not store: the queue sends the word it held before. */
static void copy_queue_word(u32 dst, u32 src)
{
    *(u32 *)(uintptr_t)dst = *(const u32 *)(uintptr_t)src;
}

/* Clips the edge from param_1 to param_2 against the near plane, writes the clipped TA vertex at the write
 * pointer r14 with its attributes lerped between attr_a and attr_b, and advances r14 past it. */
void fn_8c0710a0(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    const Vec3 *from = (const Vec3 *)(uintptr_t)param_1;
    const Vec3 *to = (const Vec3 *)(uintptr_t)param_2;
    const LibClipTexAttr *attr_a = (const LibClipTexAttr *)(uintptr_t)param_r5;
    const LibClipTexAttr *attr_b = (const LibClipTexAttr *)(uintptr_t)param_3;
    u32 saved_r13 = sh4_r(13);
    u32 vtx_addr = sh4_r(14);
    LibPvrVertexTexF *vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    f32 near_z = g_nearZ;
    f32 inv_near_z = g_invNearZ;
    f32 dx;
    f32 s;
    f32 y_to;
    f32 z_to;
    f32 y_lerp;
    f32 z_lerp;

    dx = from->x - to->x;
    if (f_abs(dx) > 1e-6f) {
        s = (from->x - near_z) / dx;
    } else {
        s = 1.0f;
    }

    /* The clip-space near plane and inverse depth are stored before the lerp inputs are read. */
    vtx->pcw = f2u(near_z);
    vtx->z = inv_near_z;

    y_to = to->y * to->x;
    z_to = to->z * to->x;
    y_lerp = sh4_fmac(s, y_to - from->y, from->y);
    z_lerp = sh4_fmac(s, z_to - from->z, from->z);
    vtx->x = y_lerp * inv_near_z;
    vtx->y = z_lerp * inv_near_z;

    sh4_set_r(13, vtx_addr);
    Lib_VtxLerpTexAttr(vtx, attr_a, attr_b, s);

    vtx_addr = sh4_r(14);
    vtx = (LibPvrVertexTexF *)(uintptr_t)vtx_addr;
    vtx->pcw = PVR_PCW_VERTEX;

    /* Words 6 and 7 of the first 32-byte block (words 4 and 5 hold the callee's stores) are the queue's old contents. */
    if (sq_in_window(vtx_addr) && sq_in_window(vtx_addr - 0x40u)) {
        copy_queue_word(vtx_addr + 0x18u, vtx_addr - 0x28u);
        copy_queue_word(vtx_addr + 0x1cu, vtx_addr - 0x24u);
    }

    vtx->base_a = g_vtxAlpha;

    /* Word 4 of the second block (offset_a) was not stored: the queue's old contents. */
    if (sq_in_window(vtx_addr) && sq_in_window(vtx_addr - 0x20u) && sq_in_window(vtx_addr + 0x20u)) {
        copy_queue_word(vtx_addr + 0x30u, vtx_addr - 0x10u);
    }

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, vtx_addr + 0x40u);
}
