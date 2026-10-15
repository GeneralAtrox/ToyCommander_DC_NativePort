#include "game.h"

/* Releases the string of every overlay text, then empties the text list and the last-element marker. */
void Overlay_ClearTexts(void)
{
    s32 count = g_overlayTextCount;
    s32 i;

    for (i = 0; i < count; i++) {
        s32 text_id = g_overlayTexts[i].text_id;

        Font_ReleaseText(0, g_textStrings[text_id]);
    }
    g_overlayTextCount = 0;
    g_overlayLastKind = OVERLAY_KIND_NONE;
    Overlay_ClearTextsFlag();
}
