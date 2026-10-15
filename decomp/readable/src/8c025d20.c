#include "game.h"

/* Turns the light by the Euler angles in the kind data (words 0x0c, 0x10, 0x14). */
static void Light_SetRotationFromKind(Light *light, const u8 *kind)
{
    s32 angle_x = *(const s32 *)(kind + 0x0c);
    s32 angle_y = *(const s32 *)(kind + 0x10);
    s32 angle_z = *(const s32 *)(kind + 0x14);

    Mat3_FromEuler(&light->xform.rot, angle_x, angle_y, angle_z);
}

/* Sets the light's range from the kind data (words 0x68 and 0x6c). */
static void Light_SetRangeFromKind(Light *light, const u8 *kind)
{
    f32 near_dist = *(const f32 *)(kind + 0x68);
    f32 far_dist = *(const f32 *)(kind + 0x6c);

    Light_SetRange(light, near_dist, far_dist);
}

/* Sets up a light from its kind data: the mode picks its shape, then the kind data's flag turns it on or off. */
void Light_SetupFromKind(Light *light, const LightExt *ext)
{
    const u8 *kind = (const u8 *)ext;
    u32 mode = *(const u32 *)(kind + 0x54);

    if (mode == 0) {
        /* Directional: the position is negated and the light is oriented by its Euler angles. */
        f32 pos_x;
        f32 pos_y;
        f32 pos_z;

        light->flags = LIGHT_DIRECTIONAL;
        pos_x = -light->xform.pos.x;
        pos_y = -light->xform.pos.y;
        pos_z = -light->xform.pos.z;
        light->xform.pos.x = pos_x;
        light->xform.pos.y = pos_y;
        light->xform.pos.z = pos_z;
        Light_SetRotationFromKind(light, kind);
    } else if (mode == 1 || mode == 2) {
        light->flags = (mode == 1) ? 0x2u : 0x4u;
        Light_SetRangeFromKind(light, kind);
    } else if (mode == 3) {
        f32 tan_inner;
        f32 tan_outer;
        s32 inner_angle;
        s32 outer_angle;

        light->flags = LIGHT_SPOT;
        Light_SetRotationFromKind(light, kind);
        Light_SetRangeFromKind(light, kind);

        /* The cone angles are half angles, given in the kind data (words 0x70 and 0x74). */
        inner_angle = *(const s32 *)(kind + 0x70);
        tan_inner = Math_Tan((u32)(inner_angle / 2));
        outer_angle = *(const s32 *)(kind + 0x74);
        tan_outer = Math_Tan((u32)(outer_angle / 2));
        Light_SetCone(light, tan_inner, tan_outer);
    }

    if (*(const u32 *)(kind + 0x58) == 0) {
        light->flags &= ~LIGHT_ON;
    } else {
        light->flags |= LIGHT_ON;
    }
}
