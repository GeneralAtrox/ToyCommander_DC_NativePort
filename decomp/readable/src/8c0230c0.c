#include "game.h"

/* Music is CD-DA audio, so resuming music means resuming the CD-DA player. */
void Music_Resume(void)
{
    Cdda_Resume();
}
