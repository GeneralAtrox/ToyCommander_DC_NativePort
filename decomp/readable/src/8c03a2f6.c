#include "game.h"

/* fabs: clears the sign bit only. A bit operation, so a denormal stays a denormal. */
static f32 fabs_bits(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* Wraps a tread texture offset back into [-1, 1] (one step of 2 at most). */
static f32 wrap_tread_uv(f32 uv)
{
    if (1.0f > uv) {
        if (uv > -1.0f) {
            return uv;
        }
        return uv + 1.0f;
    }
    return uv - 1.0f;
}

/* Scrolls the left and right tread textures of a unit. A unit moving along its body z axis scrolls them by
 * its speed; otherwise a kind 10 unit scrolls them by its track turn rate and the others by the step. */
void Unit_AnimateTreads(Entity *e, f32 step)
{
    UnitExt *unit = ENTITY_UNIT(e);
    UnitDef *def = unit->def;
    UnitSlots *slots;
    RigidBody *body;
    f32 *tread_uv;
    const f32 *tread_rates;
    f32 forward_speed;
    f32 advance;
    f32 turn_rate;
    f32 scaled;

    if (!def) {
        return;
    }
    if ((def->flags & UNIT_DEF_TREADS) == 0u) {
        return;
    }

    slots = unit->slots_info;
    body = e->body;
    tread_uv = slots->tread_uv;
    tread_rates = def->tread_rates;

    forward_speed = Vec3_DotXyz(&body->dyn.velocity,
                                body->xform.rot.row[0].z,
                                body->xform.rot.row[1].z,
                                body->xform.rot.row[2].z);

    if (fabs_bits(forward_speed) > 0.0001f) {
        advance = forward_speed * g_timeStep;
        tread_uv[0] = wrap_tread_uv(sh4_fmac(tread_rates[0], advance, tread_uv[0]));
        tread_uv[1] = wrap_tread_uv(sh4_fmac(tread_rates[1], advance, tread_uv[1]));
        return;
    }

    if (e->desc->kind == ENTITY_KIND_UNIT_K10) {
        turn_rate = BODY_TURN_RATE(body);
        if (1e-08f > fabs_bits(turn_rate)) {
            return;
        }
        advance = (g_timeStep * turn_rate) / fabs_bits(BODY_SPIN_RADIUS(body));
    } else {
        advance = step;
    }

    scaled = advance * 0.005f;
    tread_uv[0] = wrap_tread_uv(tread_uv[0] + scaled);
    tread_uv[1] = wrap_tread_uv(tread_uv[1] - scaled);
}
