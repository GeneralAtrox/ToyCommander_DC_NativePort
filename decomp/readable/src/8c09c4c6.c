#include "game.h"

/* Wrapper: calls Movie_OpenStream with value in the second argument and all others zero. */
void Obj_SetValue(u32 value)
{
    Movie_OpenStream(0, (s32)value, 0, 0);
}
