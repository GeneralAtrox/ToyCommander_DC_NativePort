#include "game.h"

/* Sets up input for the four player viewports: each gets its pad slot and input map, and the pad's status is
 * stored in the viewport. Then the control preset is applied to all of them. */
void Input_InitPlayers(void)
{
    s32 i;

    g_padRequirementDefault.type_mask = 1u;
    g_padRequirementDefault.caps = 0x000f06feu;
    g_padRequirement = &g_padRequirementDefault;
    Input_Init();

    for (i = 0; i < VIEWPORT_COUNT; i++) {
        Viewport *vp = &g_viewports[i];
        PadSlot *pad = &g_pads[i];

        vp->flags = 0u;
        vp->port = i;
        VIEWPORT_INPUT_MAP(vp) = &g_playerInputMaps[i];
        vp->pad = (PadState *)pad;
        VIEWPORT_PAD_STATUS(vp) = Pad_GetStatus(pad);
    }

    Input_ApplyPresetAll(g_controlPreset);
}
