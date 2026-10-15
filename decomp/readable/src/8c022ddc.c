#include "game.h"

/* Text id of the current scene: 13 ids per group, 2 per number, offset 251; numbers above 6 are one lower. */
s32 Scene_GetTextId(void)
{
    u32 group = (u32)g_sceneGroup;
    u32 number = (u32)g_sceneNumber;
    u32 textId = (group - 1u) * 13u + (number - 1u) * 2u + 251u;

    if (g_sceneNumber > 6)
    {
        textId -= 1u;
    }
    return (s32)textId;
}
