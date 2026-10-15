#include "game.h"

/* Pushes a new key onto the spline: the four keys move down one slot (the oldest is dropped), the new key
 * takes the last slot, and the spline is rebuilt from the updated keys. */
void Spline_PushKey(Spline *s, const Transform *key, f32 unused_fr4, f32 pass_fr5)
{
    (void)unused_fr4;
    s->keys[0] = s->keys[1];
    s->keys[1] = s->keys[2];
    s->keys[2] = s->keys[3];
    s->keys[3] = *key;

    Spline_Rebuild(s, 0.0f, pass_fr5);
}
