#include "game.h"

/* Stops the sound, then asks the scene loop to end: success or failure, plus the text to show. */
void Scene_RequestEnd(s32 success, s32 text_id)
{
    Sound_StopAll();
    if (success == 0) {
        g_sceneEndRequest = SCENE_END_FAILURE;
    }
    else {
        g_sceneEndRequest = SCENE_END_SUCCESS;
    }
    g_sceneEndTextId = text_id;
}
