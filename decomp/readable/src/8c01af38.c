#include "game.h"

/* Secondary fire input of a player's viewport. Analog presets read the pressed action bit. Otherwise the trigger
 * must pass 0.6 to fire, and its latch bit stops a held trigger firing again until it falls below 0.1. */
static s32 Player_SecondaryPressed(Viewport *vp)
{
    PadState *pad = vp->pad;
    f32 trigger;
    u32 latch_bit;

    if (g_inputPresetKind & INPUT_PRESET_ANALOG) {
        return (vp->input_map->pressed & INPUT_ACTION_SECONDARY) != 0u;
    }
    if (g_inputPresetKind & INPUT_PRESET_SWAP_TRIGGERS) {
        trigger = pad->trigger;
        latch_bit = TRIGGER_LATCH_A;
    } else {
        trigger = pad->trigger_b;
        latch_bit = TRIGGER_LATCH_B;
    }
    if (trigger > 0.6f) {
        if ((vp->trigger_latch & latch_bit) != 0u) {
            return 0;
        }
        vp->trigger_latch |= latch_bit;
        return 1;
    }
    if (0.1f > trigger) {
        vp->trigger_latch &= ~latch_bit;
    }
    return 0;
}

/* Fires the selected weapon slot of the unit for viewport `index`: slot 1 launches from the unit's launchers,
 * slot 2 spawns a projectile and slot 3 a mine at the unit's launch points. Subject to the fire input, the
 * launch delay and the slot's ammo. */
void Player_FireSecondary(s32 index, Entity *unit)
{
    Viewport *vp = &g_viewports[index];
    UnitExt *ext = unit->ext.unit;
    WeaponSlot *slot = &ext->slots[ext->weapon];
    const UnitLaunchPoints *launch = NULL;
    Entity *target;
    RigidBody *body;
    BodyModel *model;
    Transform *mine;
    Vec3 pos;
    u32 now;
    u32 delay;
    s32 point;

    if (slot->enabled == NULL) {
        return;
    }
    if (ext->weapon == 1) {
        if (!(unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) && slot->ammo <= 0) {
            return;
        }
    } else if (slot->ammo <= 0) {
        return;
    }

    if (!Player_SecondaryPressed(vp)) {
        return;
    }

    now = g_gameTime;
    if (vp->last_launch != 0u) {
        delay = (ext->weapon == 1) ? PLAYER_LAUNCH_DELAY_SLOT1 : PLAYER_LAUNCH_DELAY;
        if (now < vp->last_launch + delay) {
            return;
        }
    }
    vp->last_launch = now;

    if (ext->def != NULL && (ext->def->flags & UNIT_DEF_HAS_LAUNCH_POINTS) != 0u) {
        launch = UNIT_DEF_LAUNCH_POINTS(ext->def);
    }
    target = (Entity *)(uintptr_t)vp->lock;

    if (ext->weapon == 1) {
        Unit_FireLaunchers(unit, slot, target);
    } else if (ext->weapon == 2) {
        point = (launch != NULL) ? launch->projectile : 0;
        Projectile_Spawn(unit, point, slot, target, 1);
        slot->ammo -= 1;
    } else if (ext->weapon == 3) {
        point = (launch != NULL) ? launch->mine : 0;
        body = unit->body;
        model = body->model;
        if ((u32)point >= (u32)model->point_count) {
            return;
        }
        mine = body->points + point;
        if (mine == NULL) {
            return;
        }

        /* the mine's spot in the world: the body's position plus the launch point's offset */
        pos.x = body->xform.pos.x + mine->pos.x;
        pos.y = body->xform.pos.y + mine->pos.y;
        pos.z = body->xform.pos.z + mine->pos.z;

        if (Grid_PointInOtherBody(unit, &pos) != 0) {
            Entity_PlaySoundAt(unit, UNIT_SOUND_LAUNCH_BLOCKED, &body->xform.pos);
        } else {
            Projectile_Spawn(unit, point, slot, target, 1);
            slot->ammo -= 1;
        }
    }
}
