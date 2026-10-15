#include "game.h"

/* Calls buExit until the backup device reports it is no longer busy. */
void Backup_Shutdown(void)
{
    s32 result;

    do {
        result = buExit();
    } while (result != 0);
}
