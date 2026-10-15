#include "game.h"

/* Returns to the title menu by handing off to the manifest-driven menu loader. */
void System_ReturnToMenu(void)
{
    Lib_ManifestReturnToMenu();
}
