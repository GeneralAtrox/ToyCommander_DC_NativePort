#include "game.h"

/* Sets the K12 body's turn output to the steering input scaled by the body's turn scale. */
void Body_SetK12Turn(UnitBodyK12 *body, f32 steer)
{
    f32 *turn_scale = (f32 *)((u8 *)body + 0x120);
    f32 *turn_out = (f32 *)((u8 *)body + 0x134);

    *turn_out = steer * *turn_scale;
}
