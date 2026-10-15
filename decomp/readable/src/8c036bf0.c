#include "game.h"

/* Controls a K11 unit each frame: aims its body from the steer and pitch inputs, then steps the physics. */
void Unit_ControlK11(Entity *e, s32 drive)
{
    UnitExt *unit;
    RigidBody *body;

    Entity_UpdateAimJoints(e);
    Unit_UpdateContacts(e);
    if (drive == 0) {
        return;
    }

    unit = e->ext.unit;
    body = e->body;

    Entity_ExpireHit(e);
    Unit_DriveK11(e);

    /* A unit that is not driven by a controller drops out of the landed hold once its wheels leave the ground. */
    if (unit->meter_shown == 0 && (e->state_flags & ENTITY_STATE_HOLD_TILT) != 0) {
        if (Unit_FirstTwoWheelsOnGround(e) == 0) {
            e->state_flags &= ~ENTITY_STATE_HOLD_TILT;
        }
    }

    if ((e->state_flags & ENTITY_STATE_HOLD_TILT) != 0) {
        unit->pitch_input = 0.0f;
        Body_SetK11YawLanded((UnitBodyK11 *)body, unit->steer_input);
        Body_UseK11Step(body);
    } else {
        Body_SetK11Yaw((UnitBodyK11 *)body, unit->steer_input);
        Body_SetK11Pitch((UnitBodyK11 *)body, unit->pitch_input);
        Body_UseStabilizeStep(body);
    }

    Unit_UpdateMotorSoundK11(e);
    Unit_UpdateThrustBeams(e);
    Unit_UpdateFuel(e);
}
