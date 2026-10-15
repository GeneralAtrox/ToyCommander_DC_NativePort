#include "game.h"

/* Burns the fuel of a moving unit, refills its fuel meter, and warns a player while the fuel runs low. */
void Unit_UpdateFuel(Entity *e)
{
    UnitExt *unit = ENTITY_UNIT(e);
    Player *player;
    f32 moving_sq;
    f32 fuel_ratio;
    s32 kind;
    s32 burn_rate;

    if (unit->meter_shown == 0) {
        return;
    }

    kind = e->desc->kind;
    /* Squared speed. A kind-12 unit that does not hold its tilt is always treated as moving. */
    if (kind == 12 && (e->state_flags & ENTITY_STATE_HOLD_TILT) == 0u) {
        moving_sq = 0.0009999999f;
    } else {
        moving_sq = Vec3_LengthSq(&e->body->dyn.velocity);
    }

    unit->fuel = MeterAnim_Step(&unit->fuel_meter);
    if (unit->fuel <= 0) {
        if ((e->state_flags & ENTITY_STATE_FUEL_EMPTY) == 0u) {
            unit->fuel = 0;
            Unit_SetThrottleLimits(kind, unit);
            e->state_flags |= ENTITY_STATE_FUEL_EMPTY;
        }
    }

    if ((e->state_flags & ENTITY_STATE_PLAYER) != 0u) {
        player = unit->player;
        if (player != NULL) {
            if (unit->fuel_max > 0) {
                fuel_ratio = (f32)unit->fuel / (f32)unit->fuel_max;
                if (0.19999999f > fuel_ratio) {
                    if (player->low_fuel_start == 0u) {
                        player->low_fuel_start = g_gameTime;
                        player->low_fuel_beeps = 0;
                    }
                } else if (player->low_fuel_start != 0u) {
                    player->low_fuel_start = 0u;
                }
            }

            if (player->low_fuel_start != 0u && player->low_fuel_beeps < PLAYER_LOW_FUEL_BEEPS) {
                u32 beep_time;

                beep_time = (u32)player->low_fuel_beeps * PLAYER_LOW_FUEL_BEEP_TICKS + player->low_fuel_start;
                if (g_gameTime >= beep_time) {
                    player->low_fuel_beeps += 1;
                    Entity_PlaySoundAt(e, UNIT_SOUND_LOW_FUEL, &e->body->xform.pos);
                }
            }
        }
    }

    if (0.0009999999f > moving_sq) {
        burn_rate = 0;
    } else {
        burn_rate = UNIT_FUEL_BURN_RATE;
    }
    MeterAnim_SetTarget(&unit->fuel_meter, burn_rate, 0);
}
