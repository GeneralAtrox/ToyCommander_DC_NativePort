#include "game.h"

/* The transform an effect follows on a projectile point: the point's transform moved by the projectile's position,
 * or the projectile's own transform when the point index is out of range. Returns 0 once the projectile's pool slot
 * has been reused (seq differs). */
s32 Effect_GetProjectilePointTransform(Transform *out, const EffectProjectilePoint *ref)
{
    const Projectile *projectile;
    const Transform *point;
    u32 index;
    u32 count;

    projectile = ref->projectile;
    if (projectile->seq != ref->seq) {
        return 0;
    }

    index = (u32)ref->point;
    count = (u32)projectile->mesh->point_count;
    if (index >= count) {
        point = 0;
    } else {
        point = projectile->points + index;
    }

    if (point == 0) {
        *out = projectile->xform;
        return 1;
    }

    *out = *point;
    out->pos.x = out->pos.x + projectile->xform.pos.x;
    out->pos.y = out->pos.y + projectile->xform.pos.y;
    out->pos.z = out->pos.z + projectile->xform.pos.z;
    return 1;
}
