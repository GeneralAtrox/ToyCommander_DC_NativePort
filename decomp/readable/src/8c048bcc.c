#include "game.h"

/* Runs a track's script from its saved position: a locator op steers the entity towards the locator, and a
 * spline track moves along its spline (pushing the next key when a segment is passed). Saves the position
 * where it stopped. */
void SplineTrack_Update(Entity *ent, struct SplineTrack *track, Transform *xf)
{
    GameWorld *world = g_world;
    const u16 *code = world->scripts[track->head.path_id - 1];
    ScriptCtx cursor;
    Transform next_key;
    Vec3 *out_pos = NULL;
    const u8 *op_start;
    const u8 *op_addr;
    const u8 *next_pc;
    s32 op;
    s32 locator_id;
    s32 jump_offset;
    s32 with_pitch;
    Transform *locator;
    UnitExt *unit;
    Spline *spline;
    Vec3 facing;
    Vec3 to_locator;
    f32 throttle;
    f32 dot;
    f32 step;

    cursor.pc = track->head.pc;
    for (;;) {
        op_start = cursor.pc;
        op_addr = (const u8 *)(((uintptr_t)op_start + 1u) & ~(uintptr_t)1u);
        op = *(const s16 *)op_addr;
        cursor.pc = op_addr + 2;

        switch (op) {
        case TRACK_OP_END:
            track->head.pc = op_addr;
            track->head.flags |= TRACK_DONE;
            return;

        case TRACK_OP_LABEL:
            track->head.label = Script_ReadIntConst(&cursor);
            if ((track->head.flags & TRACK_SPLINE) != 0u) {
                track->head.pc = cursor.pc;
                return;
            }
            break;

        case TRACK_OP_LOCATOR:
            locator_id = Script_ReadIntConst(&cursor);
            if (track->head.locator_id != locator_id) {
                track->head.locator_id = locator_id;
                if ((track->head.flags & TRACK_SPLINE) == 0u) {
                    locator = World_GetLocator(locator_id);
                    if (out_pos == NULL) {
                        track->head.target = xf;
                        out_pos = &xf->pos;
                    }
                    VecAcc_Load(&locator->pos);
                    VecAcc_Sub(out_pos);
                    VecAcc_Normalize();
                    VecAcc_Store(&track->head.dir);
                }
            }

            if ((track->head.flags & TRACK_SPLINE) != 0u) {
                spline = &track->spline;
                step = sh4_fmac(g_timeStep, spline->speed, spline->step);
                spline->step = step;
                if (spline->length > step) {
                    track->head.pc = op_start;
                    return;
                }
                spline->step = spline->step - spline->length;

                locator = World_GetLocator(locator_id);
                track->head.target = locator;
                track->head.locator_id = TRACK_LOCATOR_NONE;

                /* the key after the next one; the spline's last key when the track has no more locators */
                next_pc = Track_NextLocator(&next_key, track->head.path_id, cursor.pc);
                if (next_pc == NULL) {
                    next_key = track->spline.keys[3];
                } else if (Track_NextLocator(&next_key, track->head.path_id, next_pc) == NULL) {
                    next_key = track->spline.keys[3];
                }
                Spline_PushKey(&track->spline, &next_key, 0.0f, 0.0f);
                track->head.pc = cursor.pc;
                return;
            }

            locator = World_GetLocator(locator_id);
            VecAcc_Load(&xf->pos);
            VecAcc_Sub(&locator->pos);
            VecAcc_Normalize();
            dot = VecAcc_Dot(&track->head.dir);
            if (TRACK_ARRIVE_DOT > dot) {
                if (ent->state_flags & ENTITY_STATE_STEERED) {
                    facing.x = xf->rot.row[0].z;
                    facing.y = xf->rot.row[1].z;
                    facing.z = xf->rot.row[2].z;
                    to_locator.x = locator->pos.x - xf->pos.x;
                    to_locator.y = locator->pos.y - xf->pos.y;
                    to_locator.z = locator->pos.z - xf->pos.z;
                    with_pitch = (track->head.flags & TRACK_FLAG_2) != 0u ? 1 : 0;
                    Unit_SteerToward(ent, &facing, &to_locator, with_pitch);
                }
                track->head.pc = op_start;
                return;
            }
            track->head.target = locator;
            track->head.locator_id = TRACK_LOCATOR_NONE;
            out_pos = &locator->pos;
            break;

        case TRACK_OP_JUMP:
            jump_offset = Script_ReadIntConst(&cursor);
            cursor.pc = (const u8 *)code + jump_offset;
            break;

        case TRACK_OP_SPEED:
            throttle = Script_ReadFloatConst(&cursor);
            if (ent->state_flags & ENTITY_STATE_STEERED) {
                unit = ENTITY_UNIT(ent);
                if (throttle > 1.0f) {
                    throttle = 1.0f;
                }
                switch (ent->desc->kind) {
                case ENTITY_KIND_UNIT_K10:
                case ENTITY_KIND_UNIT_K12:
                    if (-1.0f > throttle) {
                        throttle = -1.0f;
                    }
                    break;
                case ENTITY_KIND_UNIT_K11:
                    if (0.0f > throttle) {
                        throttle = 0.0f;
                    }
                    break;
                default:
                    break;
                }
                unit->track_throttle = throttle;
                Ramp_SetTarget(&unit->throttle, unit->track_ramp_ticks, throttle);
            } else if ((track->head.flags & TRACK_SPLINE) != 0u) {
                if (throttle > 1.0f) {
                    throttle = 1.0f;
                } else if (0.0f > throttle) {
                    throttle = 0.0f;
                }
                track->spline.speed = track->spline.max_speed * throttle;
            }
            break;

        default:
            break;
        }
    }
}
