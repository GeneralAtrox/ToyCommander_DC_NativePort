#include "game.h"

/* Submits the backdrop sprite's polygon header, then draws its quad as four textured vertices
 * (the first three through Menu_WriteTexVertex, the last through Menu_WriteTexVertexEnd). */
void Menu_DrawBackdrop(void)
{
    PvrHeader_Submit(&g_menuBackdropSprite.header);

    Menu_WriteTexVertex(0.0f, 0.0f, 1e-05f, 0.0f, 0.0f, 0xffffffffu, 0xff000000u);
    Menu_WriteTexVertex(639.0f, 0.0f, 1e-05f, 2.6699998f, 0.0f, 0xffffffffu, 0xff000000u);
    Menu_WriteTexVertex(0.0f, 479.0f, 1e-05f, 0.0f, 2.0f, 0xffffffffu, 0xff000000u);
    Menu_WriteTexVertexEnd(639.0f, 479.0f, 1e-05f, 2.6699998f, 2.0f, 0xffffffffu, 0xff000000u);
}
