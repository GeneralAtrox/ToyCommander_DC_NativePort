#include "game.h"

/* Uses a strip head with the given mode and parameters; NULL means the current strip head. */
void StripHead_Use(StripHead *head, u32 mode, f32 a, f32 b)
{
    if (head == NULL) {
        head = &g_curStripHead;
    }
    Lib_SpriteSetPivot((LibSprite *)head, mode, a, b);
}
