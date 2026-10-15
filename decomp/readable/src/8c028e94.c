#include "game.h"

/* Sets up the menu's white directional light, turned by angle_x, and adds it to the light list. */
void Menu_SetupLight(s32 angle_x)
{
    Transform xform = {0};
    Light *light;

    Light_SetList(NULL);

    Mat3_FromEuler(&xform.rot, angle_x, 0, 0);
    xform.pos.x = 0.0f;
    xform.pos.y = 0.0f;
    xform.pos.z = 0.0f;

    Mem_Zero(&g_menuLight, (u32)sizeof(g_menuLight));

    light = &g_menuLight.light;
    light->xform = xform;
    light->flags = LIGHT_ON | LIGHT_DIRECTIONAL;
    light->color.r = 1.0f;
    light->color.g = 1.0f;
    light->color.b = 1.0f;

    Light_SetCone(light, 1.0f, 1.0f);
    Light_SetRange(light, 1.0f, 1.0f);
    Light_AddToList(light);
}
