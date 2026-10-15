#include "game.h"

/* Takes the pause snapshot once. If one is already held, reports that the background was saved instead. */
void Snapshot_Take(void)
{
    if (g_snapshot != 0) {
        Debug_Alert(g_errorStream, g_strBackgroundSaved, 0, 0);
        return;
    }
    g_snapshot = Snapshot_Capture();
}
