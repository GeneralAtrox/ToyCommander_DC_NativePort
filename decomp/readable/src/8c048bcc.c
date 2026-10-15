#include "game.h"

/* The TrackState words at the start of a SplineTrack (before its Spline; not declared in the headers). */
static s32 *track_path_id(struct SplineTrack *track)
{
    return (s32 *)((u8 *)track + 0x00);
}

static u32 *track_flags(struct SplineTrack *track)
{
    return (u32 *)((u8 *)track + 0x04);
}

static const u8 **track_pc(struct SplineTrack *track)
{
    return (const u8 **)((u8 *)track + 0x08);
}

static s32 *track_label(struct SplineTrack *track)
{
    return (s32 *)((u8 *)track + 0x0c);
}

static s32 *track_locator_id(struct SplineTrack *track)
{
    return (s32 *)((u8 *)track + 0x10);
}

static Vec3 *track_dir(struct SplineTrack *track)
{
    return (Vec3 *)((u8 *)track + 0x14);
}

static Transform **track_target(struct SplineTrack *track)
{
    return (Transform **)((u8 *)track + 0x20);
}

/* Spline tracks: moves the spline along by one time step. When the current segment is passed, the next locator's
 * transform becomes the new key (the last key again when the path has no next locator). */
static void track_follow_spline(struct SplineTrack *track, s32 path_id, s32 locator_id, ScriptCtx *cursor,
                                const u8 *op_start)
{
    Spline *spline = &track->spline;
    Transform key;
    const u8 *next_pc;

    spline->step = g_timeStep * spline->speed + spline->step;
    if (spline->length > spline->step) {
        *track_pc(track) = op_start;
        return;
    }
    spline->step = spline->step - spline->length;
    *track_target(track) = World_GetLocator(locator_id);
    *track_locator_id(track) = TRACK_LOCATOR_NONE;

    next_pc = Track_NextLocator(&key, path_id, cursor->pc);
    if (next_pc == NULL) {
        key = track->spline.keys[3];
    } else if (Track_NextLocator(&key, path_id, next_pc) == NULL) {
        key = track->spline.keys[3];
    }
    Spline_PushKey(spline, &key, 0.0f, 0.0f);
    *track_pc(track) = cursor->pc;
}

/* The unit has reached a locator: a steered unit turns toward it. */
static void track_steer_to_locator(Entity *ent, struct SplineTrack *track, const Transform *xf,
                                   const Transform *locator)
{
    Vec3 forward;
    Vec3 to_locator;
    s32 with_pitch;

    if ((ent->state_flags & ENTITY_STATE_STEERED) == 0) {
        return;
    }
    /* the third column of the rotation */
    forward.x = xf->rot.row[0].z;
    forward.y = xf->rot.row[1].z;
    forward.z = xf->rot.row[2].z;
    to_locator.x = locator->pos.x - xf->pos.x;
    to_locator.y = locator->pos.y - xf->pos.y;
    to_locator.z = locator->pos.z - xf->pos.z;
    with_pitch = (*track_flags(track) & TRACK_FLAG_2) != 0 ? 1 : 0;
    Unit_SteerToward(ent, &forward, &to_locator, with_pitch);
}

/* TRACK_OP_SPEED: a steered unit ramps its throttle toward the speed, limited to what its kind allows; a spline
 * track takes the speed as a fraction of the spline's max speed. */
static void track_set_speed(Entity *ent, struct SplineTrack *track, f32 speed)
{
    UnitExt *unit;
    f32 throttle;
    f32 fraction;
    s32 kind;

    if ((ent->state_flags & ENTITY_STATE_STEERED) == 0) {
        if ((*track_flags(track) & TRACK_SPLINE) == 0) {
            return;
        }
        fraction = speed;
        if (fraction > RAMP_LIMIT) {
            fraction = RAMP_LIMIT;
        } else if (0.0f > fraction) {
            fraction = 0.0f;
        }
        track->spline.speed = track->spline.max_speed * fraction;
        return;
    }

    unit = ent->ext.unit;
    throttle = speed;
    if (throttle > RAMP_LIMIT) {
        throttle = RAMP_LIMIT;
    }
    kind = ent->desc->kind;
    if (kind == UNIT_KIND_K10 || kind == UNIT_KIND_K12) {
        if (-RAMP_LIMIT > throttle) {
            throttle = -RAMP_LIMIT;
        }
    } else if (kind == UNIT_KIND_K11) {
        if (0.0f > throttle) {
            throttle = 0.0f;
        }
    }
    unit->track_throttle = throttle;
    Ramp_SetTarget(&unit->throttle, unit->track_ramp_ticks, throttle);
}

/* Runs a SplineTrack's script from its saved position until it stops, ends, or reaches a locator (then it steers
 * the unit or feeds the spline), and saves the position again. */
void SplineTrack_Update(Entity *ent, struct SplineTrack *track, Transform *xf)
{
    const s32 path_id = *track_path_id(track);
    const u8 *script = (const u8 *)g_world->scripts[path_id - 1];
    const Vec3 *from_pos = NULL;
    ScriptCtx cursor;

    cursor.pc = *track_pc(track);
    for (;;) {
        const u8 *op_start = cursor.pc;
        const s16 *op_word = (const s16 *)(((uintptr_t)cursor.pc + 1u) & ~(uintptr_t)1u);
        s32 op = op_word[0];

        cursor.pc = (const u8 *)(op_word + 1);
        switch (op) {
        case TRACK_OP_END:
            *track_pc(track) = (const u8 *)op_word;
            *track_flags(track) |= TRACK_DONE;
            return;

        case TRACK_OP_LABEL:
            *track_label(track) = Script_ReadIntConst(&cursor);
            if ((*track_flags(track) & TRACK_SPLINE) != 0) {
                *track_pc(track) = cursor.pc;
                return;
            }
            break;

        case TRACK_OP_LOCATOR:
            {
                Transform *locator = NULL;
                s32 locator_id = Script_ReadIntConst(&cursor);
                f32 dot;

                if (*track_locator_id(track) != locator_id) {
                    *track_locator_id(track) = locator_id;
                    if ((*track_flags(track) & TRACK_SPLINE) == 0) {
                        locator = World_GetLocator(locator_id);
                        if (from_pos == NULL) {
                            *track_target(track) = xf;
                            from_pos = &xf->pos;
                        }
                        VecAcc_Load(&locator->pos);
                        VecAcc_Sub(from_pos);
                        VecAcc_Normalize();
                        VecAcc_Store(track_dir(track));
                    }
                }

                if ((*track_flags(track) & TRACK_SPLINE) != 0) {
                    track_follow_spline(track, path_id, locator_id, &cursor, op_start);
                    return;
                }

                locator = World_GetLocator(locator_id);
                VecAcc_Load(&xf->pos);
                VecAcc_Sub(&locator->pos);
                VecAcc_Normalize();
                dot = VecAcc_Dot(track_dir(track));
                if (TRACK_ARRIVE_DOT > dot) {
                    track_steer_to_locator(ent, track, xf, locator);
                    *track_pc(track) = op_start;
                    return;
                }
                *track_target(track) = locator;
                *track_locator_id(track) = TRACK_LOCATOR_NONE;
                from_pos = &locator->pos;
            }
            break;

        case TRACK_OP_JUMP:
            {
                s32 offset = Script_ReadIntConst(&cursor);

                cursor.pc = script + offset;
            }
            break;

        case TRACK_OP_SPEED:
            {
                f32 speed = Script_ReadFloatConst(&cursor);

                track_set_speed(ent, track, speed);
            }
            break;

        default:
            break;
        }
    }
}
