#include "game.h"

/* Sends the music volume to the CD audio. While g_optStereo is 0 the volume goes through a float conversion. */
static void Menu_ApplyMusicVolume(void)
{
    if (g_optStereo == 0) {
        Cdda_SetVolume(sh4_ftrc((f32)g_optMusicVolumeEdit));
    } else {
        Cdda_SetVolume(g_optMusicVolumeEdit);
    }
}

/* Draws the sound options screen: the stereo selector, the music volume slider and the music track selector.
 * A changed stereo choice is applied to the sound system, and the music volume is applied before and after
 * the drawing. */
void Menu_DrawSoundOptions(void)
{
    const char *labels[12];
    s32 label_count;
    s32 i;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    if (g_launcherMode == 0) {
        labels[0] = g_textStrings[189];
        labels[1] = g_textStrings[190];
        Menu_DrawOptionSelector(&g_optStereo, 2, labels, 2, 600.0f, 263.0f, 0.7f);
        if (g_optStereoApplied != g_optStereo) {
            g_optStereoApplied = g_optStereo;
            Sound_SetStereo(g_optStereo);
            Sound_ApplyStereo();
        }
    }

    Menu_ApplyMusicVolume();

    if (g_launcherMode == 0) {
        for (i = 0; i < 12; i++) {
            labels[i] = g_textStrings[192 + i];
        }
        label_count = 12;
    } else {
        labels[0] = g_textStrings[195];
        label_count = 1;
    }
    Menu_DrawOptionSelector(&g_optMusicTrackEdit, label_count, labels, 0, 600.0f, 143.0f, 0.7f);

    Menu_DrawSlider(&g_optMusicVolumeEdit, 0x7f, 1, 400.0f, 600.0f, 203.0f, 0.7f);

    Menu_ApplyMusicVolume();
}
