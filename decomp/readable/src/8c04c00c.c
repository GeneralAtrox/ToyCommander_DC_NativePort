#include "game.h"

/* Installs fn as the frame callback in Kamui callback slot 8. */
void Frame_SetVblankCallback(KmCallbackFunc fn)
{
    Km_SetCallback(KM_CALLBACK_SLOT_8, fn, (void *)&g_frameCallbackState);
}
