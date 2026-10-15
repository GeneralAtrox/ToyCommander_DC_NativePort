#include "game.h"

/* Whether the secondary fire input went down this frame. With the analog preset it is the fire action; otherwise
 * the trigger crossing its threshold, and the trigger latch stops it counting again until the trigger is released. */
static u32 Player_SecondaryPressed(Viewport *vp)
{
    s32 preset = g_inputPresetKind;
    PadState *pad;
    u32 latch_bit;
    f32 trigger;

    if ((preset & INPUT_PRESET_ANALOG) != 0) {
        return (vp->input_map->pressed & INPUT_ACTION_SECONDARY) != 0;
    }

    pad = vp->pad;
    if ((preset & INPUT_PRESET_SWAP_TRIGGERS) == 0) {
        trigger = pad->trigger_b;
        latch_bit = TRIGGER_LATCH_B;
    } else {
        trigger = pad->trigger;
        latch_bit = TRIGGER_LATCH_A;
    }

    if (trigger > 0.59999996f) {
        if ((vp->trigger_latch & latch_bit) == 0) {
            vp->trigger_latch |= latch_bit;
            return 1;
        }
        return 0;
    }
    if (0.099999994f > trigger && (vp->trigger_latch & latch_bit) != 0) {
        vp->trigger_latch &= ~latch_bit;
    }
    return 0;
}

/* Spawns a projectile of the slot from a point of the unit, aimed at the viewport's lock, and uses one ammo. */
static void Player_LaunchFromSlot(Viewport *vp, Entity *unit, WeaponSlot *slot, s32 point)
{
    Entity *target = (Entity *)(uintptr_t)vp->lock;

    Projectile_Spawn(unit, point, slot, target, 1);
    slot->ammo -= 1;
}

/* Fires the unit's selected secondary weapon for a player when fire is pressed, if the slot has a weapon and
 * ammo (slot 1 needs none while locked) and its fire delay has passed. Slot 1 fires the launchers, slot 2 a
 * projectile, slot 3 a mine (not placed when its point is inside another body). */
void Player_FireSecondary(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    UnitExt *ext = unit->ext.unit;
    WeaponSlot *slot = &ext->slots[ext->weapon];
    UnitDef *def = ext->def;
    const UnitLaunchPoints *launch_points = NULL;
    u32 delay;
    s32 point;
    RigidBody *body;
    Transform *body_point;
    Vec3 pos;
    u32 slot1_locked;

    if (slot->enabled == NULL) {
        return;
    }
    slot1_locked = (ext->weapon == 1) && (unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) != 0;
    if (!slot1_locked && slot->ammo <= 0) {
        return;
    }

    if (!Player_SecondaryPressed(vp)) {
        return;
    }

    delay = (ext->weapon == 1) ? PLAYER_LAUNCH_DELAY_SLOT1 : PLAYER_LAUNCH_DELAY;
    if (vp->last_launch != 0 && g_gameTime < vp->last_launch + delay) {
        return;
    }
    vp->last_launch = g_gameTime;

    if (def != NULL && (def->flags & UNIT_DEF_HAS_LAUNCH_POINTS) != 0) {
        launch_points = UNIT_DEF_LAUNCH_POINTS(def);
    }

    if (ext->weapon == 1) {
        Unit_FireLaunchers(unit, slot, (Entity *)(uintptr_t)vp->lock);
        return;
    }
    if (ext->weapon == 2) {
        point = (launch_points != NULL) ? launch_points->projectile : 0;
        Player_LaunchFromSlot(vp, unit, slot, point);
        return;
    }
    if (ext->weapon == 3) {
        point = (launch_points != NULL) ? launch_points->mine : 0;
        body = unit->body;
        body_point = NULL;
        if ((u32)point < (u32)body->model->point_count) {
            body_point = &body->points[point];
        }
        if (body_point == NULL) {
            return;
        }

        pos.x = body->xform.pos.x + body_point->pos.x;
        pos.y = body->xform.pos.y + body_point->pos.y;
        pos.z = body->xform.pos.z + body_point->pos.z;

        if (Grid_PointInOtherBody(unit, &pos) != 0) {
            Entity_PlaySoundAt(unit, UNIT_SOUND_LAUNCH_BLOCKED, &body->xform.pos);
        } else {
            Player_LaunchFromSlot(vp, unit, slot, point);
        }
    }
}
