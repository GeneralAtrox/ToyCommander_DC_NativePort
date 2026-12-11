/* Toy Commander: fixes for the original game's own bugs, the ones the user chose to fix (the port otherwise keeps
 * the original's behaviour, quirks included). Each is always on and says what the original does wrong.
 *
 * Projectile teleport (the user, 2026-11-05: "Fix for everyone"). Projectile_UpdateZones (8c045faa) teleports a
 * projectile by copying the zone's Transform (0x30 bytes) to &p->xform.pos (p + 0x24) instead of &p->xform, as the
 * original's code does (its matched C: a 0x30-byte copy to p + 0x24). That moves the projectile to the zone's rot row
 * 0 and overwrites its node_flags, mesh and points words; the GridNode_Update that follows then fails
 * MeshNode_ComputeBoundingBox's assertion ("ComputeBoundingBox no collision in this object") and the game stops. A
 * missile through a teleport zone (arenas 3, 4 and 5) froze the game, a player's or a computer opponent's alike.
 * Bodies teleport correctly (8c046402 copies to &body->xform). The repair: inside Projectile_UpdateZones the
 * projectile's words 0x30..0x53 are kept, and when GridNode_Update sees them changed the zone's Transform is moved to
 * p->xform, the words are put back, prev_pos follows and the launch velocity is turned to the new heading (same
 * length), all before the teleport's sound and effect read p->xform. A projectile no zone teleports is untouched. */
#include "game.h"
#include "platform.h"
#include "game_log.h"
#include "game_fixes.h"

static Projectile *g_zoneProj;
static u8 g_zoneKeep[0x24];
static Vec3 g_zoneFrom; /* where it was when the zones were tested */
static int g_teleports;

int GameFix_ProjectileTeleports(void) { return g_teleports; }

s32 GameFix_ProjectileZones(Projectile *p)
{
    s32 r;
    for (int k = 0; k < 0x24; k++) g_zoneKeep[k] = ((const u8 *)p)[0x30 + k];
    g_zoneFrom = p->xform.pos;
    g_zoneProj = p;
    r = Projectile_UpdateZones(p);
    g_zoneProj = NULL;
    return r;
}

s32 GameFix_GridUpdate(GridNode *node)
{
    Projectile *p = g_zoneProj;
    if (p != NULL && node == &p->grid) {
        u8 *w = (u8 *)p;
        int changed = 0;
        for (int k = 0; k < 0x24; k++) changed |= w[0x30 + k] != g_zoneKeep[k];
        if (changed) {
            Transform t;
            Vec3 dir, from = g_zoneFrom;
            u8 *tb = (u8 *)&t;
            for (int k = 0; k < (int)sizeof t; k++) tb[k] = w[0x24 + k];
            for (int k = 0; k < 0x24; k++) w[0x30 + k] = g_zoneKeep[k];
            p->xform = t;
            p->prev_pos = t.pos;
            if ((p->flags & PROJECTILE_DYNAMICS) != 0) {
                const Vec3 *v = &p->dyn.velocity;
                dir.x = 0.0f, dir.y = 0.0f, dir.z = sh4_fsqrt_rm(v->x * v->x + v->y * v->y + v->z * v->z);
                Mat3_MulVec3(&p->dyn.velocity, &p->xform.rot, &dir);
            }
            g_zoneProj = NULL;
            g_teleports++;
            game_log_line("game-fix: projectile teleport %d repaired (the original copies the zone to +0x24): from %.0f "
                          "%.0f %.0f to %.0f %.0f %.0f, owner a player's %d",
                          g_teleports, from.x, from.y, from.z, t.pos.x, t.pos.y, t.pos.z,
                          p->owner != NULL && (p->owner->state_flags & ENTITY_STATE_PLAYER) != 0);
        }
    }
    return GridNode_Update(node);
}
