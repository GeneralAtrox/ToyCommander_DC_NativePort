#include "game.h"

/* Fires the unit's selected secondary weapon (slots 1..3) when the player presses the fire input:
 * slot 1 runs the launchers, slot 2 launches a projectile, slot 3 drops a mine unless its point
 * is inside another body. Shots are spaced by PLAYER_LAUNCH_DELAY(_SLOT1) ticks. */
void Player_FireSecondary(s32 index, Entity *unit)
{
    Viewport *player = &g_viewports[index];
    UnitExt *ext = unit->ext.unit;
    WeaponSlot *slot = &ext->slots[ext->weapon];
    u32 preset;
    s32 fire;
    u32 now;
    const UnitLaunchPoints *launch_points = NULL;
    UnitDef *def;
    s32 point;

    if (slot->enabled == NULL)
        return;
    if (ext->weapon == 1) {
        if ((unit->state_flags & ENTITY_STATE_SLOT1_LOCKED) == 0 && slot->ammo <= 0)
            return;
    } else if (slot->ammo <= 0) {
        return;
    }

    preset = g_inputPresetKind;
    if (preset & INPUT_PRESET_ANALOG) {
        fire = (player->input_map->pressed & INPUT_ACTION_SECONDARY) != 0;
    } else {
        PadState *pad = player->pad;
        f32 trigger;
        u32 latch_bit;

        if (preset & INPUT_PRESET_SWAP_TRIGGERS) {
            trigger = pad->trigger;
            latch_bit = TRIGGER_LATCH_A;
        } else {
            trigger = pad->trigger_b;
            latch_bit = TRIGGER_LATCH_B;
        }
        fire = 0;
        if (trigger > 0.59999996f) {
            /* counts once per press */
            if ((player->trigger_latch & latch_bit) == 0) {
                player->trigger_latch |= latch_bit;
                fire = 1;
            }
        } else if (0.099999994f > trigger && (player->trigger_latch & latch_bit) != 0) {
            player->trigger_latch &= ~latch_bit;
        }
    }
    if (!fire)
        return;

    now = g_gameTime;
    if (player->last_launch > 0) {
        u32 delay = ext->weapon == 1 ? PLAYER_LAUNCH_DELAY_SLOT1 : PLAYER_LAUNCH_DELAY;
        if (now < player->last_launch + delay)
            return;
    }
    player->last_launch = now;

    def = ext->def;
    if (def != NULL && (def->flags & UNIT_DEF_HAS_LAUNCH_POINTS) != 0)
        launch_points = UNIT_DEF_LAUNCH_POINTS(def);

    switch (ext->weapon) {
    case 1:
        Unit_FireLaunchers(unit, slot, (Entity *)(uintptr_t)player->lock);
        break;
    case 2:
        point = launch_points != NULL ? launch_points->projectile : 0;
        Projectile_Spawn(unit, point, slot, (Entity *)(uintptr_t)player->lock, 1);
        slot->ammo--;
        break;
    case 3: {
        RigidBody *body;
        Transform *point_xf;
        Vec3 pos;

        point = launch_points != NULL ? launch_points->mine : 0;
        body = unit->body;
        if ((u32)point >= (u32)body->model->point_count)
            point_xf = NULL;
        else
            point_xf = &body->points[point];
        if (point_xf == NULL)
            return;
        pos.x = body->xform.pos.x + point_xf->pos.x;
        pos.y = body->xform.pos.y + point_xf->pos.y;
        pos.z = body->xform.pos.z + point_xf->pos.z;
        if (Grid_PointInOtherBody(unit, &pos)) {
            Entity_PlaySoundAt(unit, UNIT_SOUND_LAUNCH_BLOCKED, &body->xform.pos);
            return;
        }
        Projectile_Spawn(unit, point, slot, (Entity *)(uintptr_t)player->lock, 1);
        slot->ammo--;
        break;
    }
    default:
        break;
    }
}
