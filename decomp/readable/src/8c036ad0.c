#include "game.h"

/* Per-frame update of a K10 unit: aim and contacts always; when drive is set, it also drives the unit, updates
 * its motor sound and turns the body by the steering input. */
void Unit_ControlK10(Entity *e, s32 drive)
{
    RigidBody *body;
    UnitExt *unit;
    f32 steer;

    Entity_UpdateAimJoints(e);
    Unit_UpdateContacts(e);
    if (drive == 0) {
        return;
    }
    body = e->body;
    unit = ENTITY_UNIT(e);
    Entity_ExpireHit(e);
    Unit_DriveK10(e);
    Unit_UpdateMotorSoundK10(e, 0.0f);
    steer = unit->steer_input;
    Body_SetK10Turn((UnitBodyK10 *)body, steer);
    Unit_UpdateBeams(e);
    Unit_UpdateTurnSound(e);
    Unit_UpdateFuel(e);
}
