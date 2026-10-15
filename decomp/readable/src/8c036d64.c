#include "game.h"

/* Per-frame control of a K12 unit: aim joints, contacts, drive, then the body's steer and pitch. */
void Unit_ControlK12(Entity *e, s32 drive)
{
    RigidBody *body;
    UnitExt *unit;
    f32 pitch;

    Entity_UpdateAimJoints(e);
    Unit_UpdateContacts(e);
    if (drive == 0) {
        return;
    }

    body = e->body;
    unit = ENTITY_UNIT(e);
    Entity_ExpireHit(e);
    Unit_DriveK12(e);

    if ((e->state_flags & 0x20000u) != 0u) {
        if (unit->pitch_input > 0.0f) {
            unit->pitch_input = 0.0f;
        }
    }

    Body_SetK12Turn((UnitBodyK12 *)body, unit->steer_input);

    if ((e->state_flags & (ENTITY_STATE_PLAYER | ENTITY_STATE_FUEL_EMPTY)) ==
        (ENTITY_STATE_PLAYER | ENTITY_STATE_FUEL_EMPTY)) {
        pitch = unit->pitch_input * 0.25f;
    } else {
        pitch = unit->pitch_input;
    }
    Body_SetK12Pitch((UnitBodyK12 *)body, pitch);

    Unit_UpdateMotorSoundK12(e);
    Unit_UpdateThrustBeams(e);
    Unit_UpdateFuel(e);
}
