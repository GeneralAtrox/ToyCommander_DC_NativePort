#include "game.h"

/* Starts each wheel's AimNode at rest and clears its coasting state. Returns the wheel after the last one. */
WheelSpin *UnitSlots_InitWheels(WheelSpin *wheels, s32 count)
{
    WheelSpin *wheel = wheels;

    for (; count > 0; count--) {
        AimNode_Start((AimNode *)wheel, 0, 0, 0);
        wheel->coast_start = 0;
        wheel->coast_speed = 0;
        wheel++;
    }
    return wheel;
}
