#include "game.h"

/* FPSCR.DN=1: a denormal operand or result is a signed zero. */
static f32 dn_u2f(u32 b)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.u = b;
    return v.f;
}

static u32 dn_f2u(f32 x)
{
    union {
        u32 u;
        f32 f;
    } v;
    v.f = x;
    return v.u;
}

static f32 dn(f32 x)
{
    u32 b = dn_f2u(x);
    if ((b & 0x7f800000u) == 0u) {
        b &= 0x80000000u;
    }
    return dn_u2f(b);
}

static f32 fadd_dn(f32 a, f32 b)
{
    return dn(dn(a) + dn(b));
}

static f32 fmul_dn(f32 a, f32 b)
{
    return dn(dn(a) * dn(b));
}

/* Lights the vertex into two colours. out[LIB_LIGHT_OUT_BASE] is ambient plus diffuse. out[LIB_LIGHT_OUT_OFFSET]
 * is the specular light times the material's color2, and stays zero when the material has no MATERIAL_COLOR2. */
void Lib_MeshLightTexVertex(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    ColorRgbF shade[LIB_LIGHT_OUT_COUNT] = {0};
    ColorRgbF ambient = LIB_AMBIENT_LIGHT;
    Material *material;

    Lights_ShadeVertex(shade, pos, normal);

    out[LIB_LIGHT_OUT_BASE].r = fadd_dn(ambient.r, shade[LIB_LIGHT_DIFFUSE].r);
    out[LIB_LIGHT_OUT_BASE].g = fadd_dn(ambient.g, shade[LIB_LIGHT_DIFFUSE].g);
    out[LIB_LIGHT_OUT_BASE].b = fadd_dn(ambient.b, shade[LIB_LIGHT_DIFFUSE].b);

    out[LIB_LIGHT_OUT_OFFSET].r = 0.0f;
    out[LIB_LIGHT_OUT_OFFSET].g = 0.0f;
    out[LIB_LIGHT_OUT_OFFSET].b = 0.0f;

    material = g_curMaterial;
    if ((material->flags & MATERIAL_COLOR2) == 0u) {
        return;
    }

    out[LIB_LIGHT_OUT_OFFSET].r = fmul_dn(shade[LIB_LIGHT_SPECULAR].r, material->color2.r);
    out[LIB_LIGHT_OUT_OFFSET].g = fmul_dn(shade[LIB_LIGHT_SPECULAR].g, material->color2.g);
    out[LIB_LIGHT_OUT_OFFSET].b = fmul_dn(shade[LIB_LIGHT_SPECULAR].b, material->color2.b);
}
