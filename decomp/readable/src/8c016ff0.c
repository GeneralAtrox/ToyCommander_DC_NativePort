#include "game.h"

/* A projectile hit something: its weapon's damage at this level explodes at the hit point if it has a radius,
 * the impact effect plays, and the projectile is freed. */
Projectile *Projectile_Hit(Projectile *p, Entity *hit, const Vec3 *pos)
{
    const WeaponDamage *damage;

    damage = WeaponDef_GetDamage(p->def, p->level);
    if (damage != NULL && damage->radius > 0.0f) {
        /* Explosion_ApplyDesc's fr5 argument is the caller's own fr5 (this function has no such parameter). */
        Explosion_ApplyDesc((Entity *)p, hit, pos, (const ExplosionDesc *)damage, 0.0f, sh4_fr(5));
    }
    Projectile_PlayImpactFx(p, hit, pos);
    return Projectile_Free(p);
}
