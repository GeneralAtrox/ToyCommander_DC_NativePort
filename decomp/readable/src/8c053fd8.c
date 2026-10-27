#include "game.h"

/* Cone falloff of a spot light at the vertex. The vector accumulator holds the vertex minus the light position.
 * Returns 0 when the vertex is outside the outer cone; otherwise scales *atten by the cone falloff. */
static int Light_SpotCone(const Light *light, f32 *atten)
{
    f32 axial;
    f32 axial_sq;
    f32 offaxis_sq;
    f32 margin;

    axial = VecAcc_Dot(&light->view_dir);
    if (!(axial > 0.0009999999f)) {
        return 0;
    }
    axial_sq = axial * axial;
    offaxis_sq = VecAcc_DistSqToScaled(&light->view_dir, axial);
    margin = light->cone_outer_sq * axial_sq;
    margin = margin - offaxis_sq;
    if (!(margin > 0.0009999999f)) {
        return 0;
    }
    if (offaxis_sq > light->cone_inner_sq * axial_sq) {
        *atten = *atten * (margin / (light->cone_range * axial_sq));
    }
    return 1;
}

/* Specular term of one light, added to specular when the material has MATERIAL_COLOR2. It uses the vector
 * accumulator left by the diffuse test (the light direction, or the vertex offset from the light). */
static void Light_AddSpecular(ColorRgbF *specular, const Light *light, const Vec3 *normal, f32 atten,
                              const Material *material)
{
    f32 facing;
    f32 reflect;
    f32 lobe;
    f32 power;
    f32 denom;
    f32 scale;

    facing = Vec3_Dot(normal, &g_meshViewDir);
    reflect = VecAcc_Dot(normal);
    reflect = facing * reflect;
    reflect = reflect * 2.0f;
    reflect = reflect - VecAcc_Dot(&g_meshViewDir);
    lobe = atten * reflect;
    if (!(lobe > 0.0009999999f)) {
        return;
    }
    power = material->color2_power;
    denom = power - power * lobe;
    denom = denom + lobe;
    scale = lobe / denom;
    specular->r = sh4_fmac(scale, light->color.r, specular->r);
    specular->g = sh4_fmac(scale, light->color.g, specular->g);
    specular->b = sh4_fmac(scale, light->color.b, specular->b);
}

/* Shades a view-space vertex: out[0] receives the diffuse sum of the lights and out[1] the specular sum. */
void Lights_ShadeVertex(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    Light *light;
    const Material *material;
    f32 dist_sq = 0.0f;
    f32 atten;
    f32 nl;

    out[0].r = 0.0f;
    out[0].g = 0.0f;
    out[0].b = 0.0f;
    out[1].r = 0.0f;
    out[1].g = 0.0f;
    out[1].b = 0.0f;

    material = g_curMaterial;
    for (light = g_lightList; light != NULL; light = light->next) {
        if ((light->flags & LIGHT_ON) == 0) {
            continue;
        }
        if ((light->flags & LIGHT_DIRECTIONAL) != 0) {
            VecAcc_Load(&light->view_dir);
            nl = VecAcc_Dot(normal);
            if (g_meshTriFacing == 0) {
                nl = -nl;
            }
            if (!(nl > 0.0009999999f)) {
                continue;
            }
            atten = 1.0f;
        } else {
            VecAcc_Load(pos);
            VecAcc_Sub(&light->view_pos);
            dist_sq = VecAcc_LengthSq();
            if (!(light->far_sq > dist_sq)) {
                continue;
            }
            atten = sh4_fsrra(dist_sq);
            nl = VecAcc_Dot(normal);
            if (g_meshTriFacing == 0) {
                nl = -nl;
            }
            if (!(nl > 0.0009999999f)) {
                continue;
            }
            if ((light->flags & LIGHT_SPOT) != 0) {
                if (!Light_SpotCone(light, &atten)) {
                    continue;
                }
            }
            if (dist_sq > light->near_sq) {
                atten = atten * ((light->far_sq - dist_sq) * light->inv_depth_range);
            }
        }

        nl = nl * atten;
        if (nl > 0.0009999999f) {
            out[0].r = sh4_fmac(nl, light->color.r, out[0].r);
            out[0].g = sh4_fmac(nl, light->color.g, out[0].g);
            out[0].b = sh4_fmac(nl, light->color.b, out[0].b);
        }
        if ((material->flags & MATERIAL_COLOR2) != 0) {
            Light_AddSpecular(&out[1], light, normal, atten, material);
        }
    }
}
