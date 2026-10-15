#include "game.h"

/* Casts a ray from `from` towards `to` through the spatial grid. On a hit, writes the hit point to out_hit and
 * returns 1; otherwise writes `to` to out_hit and returns 0. */
s32 Grid_Raycast(Vec3 *out_hit, Entity *ignore, const Vec3 *from, const Vec3 *to, f32 unused_fr4, f32 pass_fr5)
{
    GridQuery query;

    (void)unused_fr4;
    (void)pass_fr5;
    Grid_RayQuery(&query, ignore, from, to, 0.0f, 0.0f);
    if (query.hit != 0u) {
        *out_hit = query.hit_pos;
        return 1;
    }
    *out_hit = *to;
    return 0;
}
