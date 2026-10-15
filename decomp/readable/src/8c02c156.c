#include "game.h"

/* Draws the VMU message screen: the backdrop, the current file name with a shadow, and a translucent panel. */
void Menu_DrawVmuMessage(void)
{
    const char *file_name;

    Menu_DrawBackdrop();

    file_name = g_vmuFileNames[g_vmuFileIndex];
    Menu_DrawShadowText(file_name + VMU_FILE_PREFIX_LEN, 0, 1, 0xffff6600u, TEXTBOX_COLOR_SHADOW, 1,
                        1.0f, 320.0f, 230.0f, 0.98999995f);

    Draw_BeginFlatAlpha();

    /* 0x7fffffff is ARGB: half-transparent white */
    Draw_FlatRect(0x7fffffffu, 40.0f, 100.0f, 600.0f, 370.0f, 0.0001f);
}
