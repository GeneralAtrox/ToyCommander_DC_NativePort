#include "game.h"

/* The bit pattern of a float, as it is stored in a guest stack word. */
static u32 float_bits(f32 value)
{
    return *(u32 *)&value;
}

/* Projects each posed point of the node to the screen, draws a small rectangle there and prints its index
 * beside it. */
void Debug_DrawMeshNodePoints(MeshNode *node, u32 argb)
{
    Transform *points;
    Vec3 world;
    Vec3 view;
    ScreenPoint screen = {0};
    u32 i;

    if (node->mesh == NULL) {
        return;
    }
    points = node->points;
    if (points == NULL) {
        return;
    }

    Xmtrx_LoadTransform(&g_viewTransform);
    for (i = 0; i < (u32)node->mesh->point_count; i++) {
        world.x = points[i].pos.x + node->xform.pos.x;
        world.y = points[i].pos.y + node->xform.pos.y;
        world.z = points[i].pos.z + node->xform.pos.z;
        Xmtrx_TransformPoint(&view, &world);
        Camera_ProjectPoint(&screen, &view);
        PvrHeader_Submit(&g_pvrHeaders[PVR_HEADER_NO_DEPTH]);

        Draw_RectStrip(argb,
                       screen.x - 1.0f,
                       screen.y - 1.0f,
                       screen.x + 2.0f,
                       screen.y + 2.0f);

        g_textColor = TEXT_COLOR_DEBUG;
        g_textOutlineColor = TEXT_NO_OUTLINE;
        Text_Printf(screen.x, screen.y,
                    g_strIntFormat,
                    i,
                    argb,
                    float_bits(screen.y),
                    float_bits(screen.x),
                    float_bits(screen.depth),
                    float_bits(screen.x),
                    float_bits(screen.y));
    }
}
