#include "game.h"

/* Draws the level select screen: the hint line, the level wheel, the menu bodies, the camera and the
 * seven level entries, then the record bodies of the selected level. */

/* Draws the hint line while g_levelSelectHint is set, blinking with g_gameTime. */
static void LevelSelect_DrawHint(void)
{
    if (g_levelSelectHint == 0u) {
        return;
    }
    if ((g_gameTime & 0x200u) == 0u) {
        return;
    }

    /* The hint text. */
    Menu_DrawShadowText(g_textStrings[498], 0, 1u, TEXTBOX_COLOR_WHITE, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 240.0f, 70.0f, 0.99899995f);
}

/* Turns the wheel one seventh of a turn (0x2492 of 0x10000) when the selection moves to a neighbour; a
 * move from the last entry back to the first, or any other move, turns it the other way. */
static void LevelSelect_TurnWheel(void)
{
    if (g_levelSelectLast < 0) {
        return;
    }

    if (g_overlaySelectedButton == g_levelSelectLast + 1) {
        g_levelWheelAngle -= 0x2492;
    } else if (g_levelSelectLast == MENU_LEVEL_ENTRIES - 1 && g_overlaySelectedButton == 0) {
        g_levelWheelAngle -= 0x2492;
    } else {
        g_levelWheelAngle += 0x2492;
    }
    g_levelBounce = -200.0f;
}

/* Draws the level entries 1..7 of the current group. Entries 1..6 use the body and g_menuBodies[1]; entry 7
 * uses g_menuBodies[3] and g_menuBodies[4]. */
static void LevelSelect_DrawEntries(RigidBody *body)
{
    s32 index;
    s32 state;

    for (index = 1; index < 8; index++) {
        state = Progress_GetLevelState(g_menuRecordGroup, index);
        if (state > 1) {
            if (index < 7) {
                Menu_DrawLevelEntry(g_menuRecordGroup, index, (MeshNode *)g_menuBodies[1], state);
            } else {
                Menu_DrawLevelEntry(g_menuRecordGroup, index, (MeshNode *)g_menuBodies[4], state);
            }
        } else {
            if (index < 7) {
                Menu_DrawLevelEntry(g_menuRecordGroup, index, (MeshNode *)body, state);
            } else {
                Menu_DrawLevelEntry(g_menuRecordGroup, index, (MeshNode *)g_menuBodies[3], state);
            }
        }
    }
}

void Menu_DrawLevelSelect(void)
{
    RigidBody *body = g_menuBodies[0];
    s32 state;
    s32 i;

    if (body == NULL) {
        return;
    }

    LevelSelect_DrawHint();

    if (g_overlaySelectedButton != g_levelSelectLast) {
        LevelSelect_TurnWheel();
        g_levelSelectLast = g_overlaySelectedButton;
        Menu_StartAnim((MeshNode *)body, (LibAnimCtrl *)g_levelSelectCtrl, g_menuAnimA, g_gameTime);
    }

    for (i = 1; i < MENU_BODY_COUNT; i++) {
        g_menuBodies[i]->control = g_levelSelectCtrl;
    }

    Anim_Advance((MeshNode *)body, g_gameTime);

    Menu_SetPerspective(40, 80, 400, 400, 4000);
    Camera_SetOrbit(&body->xform.pos, 4000, ANGLE_HALF_TURN, 0, 450.0f);

    /* A third of a turn. */
    Menu_SetupLight(0x5555);
    LevelSelect_DrawEntries(body);

    /* A sixth of a turn. */
    Menu_SetupLight(0x2aaa);
    state = Progress_GetLevelState(g_menuRecordGroup, g_overlaySelectedButton + 1);
    if (state != 0) {
        Menu_DrawLevelRecordBodies(g_menuRecordGroup * RECORD_GROUPS_PER_ROW + g_overlaySelectedButton);
    }
}
