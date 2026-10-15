#include "game.h"

/* Turn speed for a turn from one 16-bit angle to another: the speed is
   flipped to the direction of the shorter way round (a difference of more
   than half a turn, 32768, reverses it). Returns 0 when there is no turn. */
s32 Angle_TurnSpeed(s32 speed, u32 from, u32 to)
{
    s32 diff = (s32)(to & 0xffff) - (s32)(from & 0xffff);

    if (diff == 0) {
        return 0;
    }
    if (diff < 0) {
        speed = -speed;
        diff = -diff;
    }
    if (diff >= 32768) {
        speed = -speed;
    }
    return speed;
}
