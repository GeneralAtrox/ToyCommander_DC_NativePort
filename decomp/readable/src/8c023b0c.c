#include "game.h"

/* Binds the animation with id anim_id to a menu slot. Ids <= 0 and unlisted slots do nothing. The animated
 * bodies (g_menuActors, the VMU node, the choice icons) are restarted with the new animation. */
void Menu_BindAnim(s32 anim_id, s32 slot)
{
    s32 index;
    void *anim;

    if (anim_id <= 0) {
        return;
    }

    /* Slots 0x47..0x66: 8 rows of 4 columns, one column per group of 8 slots. */
    if (slot >= 0x47 && slot <= 0x66) {
        index = slot - 0x47;
        g_menuSlotAnims[index % 8][index / 8] = World_GetAnim(anim_id);
        return;
    }

    switch (slot) {
    case 6:
        g_helpModel.anim_b = World_GetAnim(anim_id);
        break;
    case 7:
        g_helpModel.anim_a = World_GetAnim(anim_id);
        break;
    case 0x2b:
        anim = World_GetAnim(anim_id);
        g_menuActors.anim_a = anim;
        if (anim != NULL && g_menuActors.body_a != NULL) {
            Anim_Start((MeshNode *)g_menuActors.body_a, (LibAnimCtrl *)g_menuActors.ctrl_a, anim,
                       g_gameTime);
        }
        break;
    case 0x2c:
        anim = World_GetAnim(anim_id);
        g_menuActors.anim_b = anim;
        if (anim != NULL && g_menuActors.body_b != NULL) {
            /* The second figure's animation starts 800 ticks early. */
            Anim_Start((MeshNode *)g_menuActors.body_b, (LibAnimCtrl *)g_menuActors.ctrl_b, anim,
                       g_gameTime - 800u);
        }
        break;
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
        g_menuSeqAnims[slot - 0x2d] = World_GetAnim(anim_id);
        break;
    case 0x34:
        g_menuSeqAnims[0] = World_GetAnim(anim_id);
        break;
    case 0x3e:
        anim = World_GetAnim(anim_id);
        g_menuVmuNode.anim = anim;
        if (anim != NULL) {
            Anim_Start(&g_menuVmuNode.node.node, (LibAnimCtrl *)g_menuVmuNode.ctrl, anim, g_gameTime);
        }
        break;
    case 0x68:
    case 0x69:
    case 0x6a:
    case 0x6b:
    case 0x6c:
    case 0x6d:
        g_menuSequence.anims[slot - 0x68] = World_GetAnim(anim_id);
        break;
    case 0x6e:
        g_menuSequence.anim_6e = World_GetAnim(anim_id);
        break;
    case 0x6f:
        g_menuSequence.anim_6f = World_GetAnim(anim_id);
        break;
    case 0x71:
        g_menuSequence.anim_71 = World_GetAnim(anim_id);
        break;
    case 0x7e:
        anim = World_GetAnim(anim_id);
        g_menuChoiceAnim = anim;
        if (anim != NULL) {
            Anim_Start(&g_menuChoiceNodes[0].node, (LibAnimCtrl *)g_menuChoiceCtrl, anim, g_gameTime);
            /* Icons 1..3 show the same control block. */
            g_menuChoiceNodes[1].node.data_38 = g_menuChoiceCtrl;
            g_menuChoiceNodes[2].node.data_38 = g_menuChoiceCtrl;
            g_menuChoiceNodes[3].node.data_38 = g_menuChoiceCtrl;
        }
        break;
    case 0x83:
        g_menuExtraModel.anim_b = World_GetAnim(anim_id);
        break;
    case 0x84:
        g_menuExtraModel.anim_a = World_GetAnim(anim_id);
        break;
    default:
        break;
    }
}
