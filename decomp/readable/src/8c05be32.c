#include "game.h"

/* Draws one line per ring point: from[i] to to[i], all in the same colour. */
void Draw_Spokes16(const Vec3 *from, const Vec3 *to, u32 color)
{
    s32 i;

    for (i = 0; i < RING_POINT_COUNT; i++) {
        Draw_Line3D(&from[i], &to[i], color);
    }
}
