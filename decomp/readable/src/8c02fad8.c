#include "game.h"

/* Draws the match result screen: a panel and tally rows for each joined player (or the team figure in a team
 * game), the score text, and the figures of the winner and of the active viewport's player. */
void Menu_DrawMatchResult(void)
{
    f32 anchorX[4];
    f32 anchorY[4];
    char rowText[32];
    char scoreText[32];
    const char *intFormat = g_strIntFmt;
    MenuActors *actors = &g_menuActors;
    s32 bestScore = 0;
    s32 i;
    s32 j;

    /* The first entries of each table are stored after g_strNoLimit. */
    anchorX[0] = *(const f32 *)((const u8 *)g_strNoLimit + 0x48);
    anchorX[1] = 350.0f;
    anchorX[2] = 60.0f;
    anchorX[3] = 350.0f;
    anchorY[0] = *(const f32 *)((const u8 *)g_strNoLimit + 0x58);
    anchorY[1] = 40.0f;
    anchorY[2] = 270.0f;
    anchorY[3] = 270.0f;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    Draw_BeginFlat();
    Draw_FlatRect(0xff000000u, 0.0f, 238.0f, 639.0f, 241.0f, 0.98899996f);
    Draw_FlatRect(0xff000000u, 318.0f, 0.0f, 321.0f, 479.0f, 0.98899996f);

    for (j = 0; j < 4; j++) {
        if (g_gameValues[j] > bestScore) {
            bestScore = g_gameValues[j];
        }
    }
    Menu_SetupLight(0x2aaa);

    for (i = 0; i < PLAYER_COUNT; i++) {
        PlayerSetup *setup = &g_playerSetups[i];
        s32 team;
        s32 score;
        s32 isWinner;
        f32 left;
        f32 top;
        f32 panelTop;
        f32 rowRight;
        f32 rowY;

        if (setup->state < 2) {
            continue;
        }
        team = setup->team;
        score = g_gameValues[team];
        left = anchorX[i] - 20.0f;
        left = left + 16.0f;
        left = left + 5.0f;
        top = anchorY[i] + 185.0f;
        top = top - 52.0f;
        top = top - 20.0f;

        if (g_teamGame != 0) {
            MenuIconNode *icon = &g_menuIconNodes[setup->choice];

            Menu_SetPerspective(sh4_ftrc(left), sh4_ftrc(top), 100, 90, 4000);
            Mat3_SetRotY(&icon->node.xform.rot, (s32)(g_gameTime * 50u));
            Vec3_SetAll(&icon->node.xform.pos, 0.0f);
            Camera_SetOrbit(&icon->node.xform.pos, 4000, 0, 0, 200.0f);
            MeshNode_DrawShared(&icon->node, NULL);
        } else {
            panelTop = top - 18.0f;
            rowRight = left + 16.0f;
            Menu_DrawSprite(&g_menuPanelSprite, g_hudIconTextures[0], 0xffffffffu, 0,
                            left + 30.0f, panelTop, left + 46.0f, panelTop + 16.0f, 0.9999f);

            rowY = panelTop + 20.0f;
            for (j = 0; j < PLAYER_COUNT; j++) {
                PlayerSetup *rowSetup = &g_playerSetups[j];
                OverlaySprite *resultSprite;
                s32 count;

                if (rowSetup->state < 2) {
                    continue;
                }
                resultSprite = &g_menuResultSprites[rowSetup->team];
                Menu_DrawSprite(resultSprite, resultSprite->texture, 0xffffffffu, 0,
                                left, rowY, rowRight, rowY + 16.0f, 0.9999f);

                count = g_playerTallies[i].counts[j];
                sprintf(rowText, intFormat, count);
                Menu_DrawShadowText(rowText, 0, 0, 0xffffffffu, TEXTBOX_COLOR_SHADOW, 1,
                                    0.59999996f, left + 32.0f, rowY + 1.0f, 0.9999f);
                rowY = rowY + 18.0f;
            }
        }

        {
            OverlaySprite *markSprite = &g_menuMarkSprites[team];

            Menu_DrawSprite(markSprite, markSprite->texture, 0xffffffffu, 0,
                            anchorX[i], anchorY[i], anchorX[i] + 55.0f, anchorY[i] + 110.0f, 0.98999995f);
        }

        isWinner = (score > 0 && score >= bestScore);
        anchorX[i] = anchorX[i] + 75.0f;

        if (g_activeViewport == &g_viewports[i]) {
            s32 savedX = actors->x;
            s32 savedY = actors->y;
            RigidBody *body;

            actors->x = sh4_ftrc(anchorX[i]) + 60;
            actors->y = sh4_ftrc(anchorY[i]) + 110;
            Menu_SetupLight(21845);
            Menu_SetPerspective(actors->x, actors->y, 100, 90, 5000);
            actors->x = sh4_ftrc(anchorX[i]) - 50;
            actors->y = sh4_ftrc(anchorY[i]) + 20;
            Menu_SetPerspective(actors->x, actors->y, 100, 90, 5000);

            body = actors->body_a;
            if (body == NULL) {
                return;
            }
            Vec3_SetAll(&body->xform.pos, 0.0f);
            Camera_SetOrbit(&body->xform.pos, 10000, 32767, 0, 40.0f);
            body->xform.pos.x = 2.0f;
            Anim_Advance((MeshNode *)body, g_gameTime);
            MeshNode_DrawShared((MeshNode *)body, ANIM_CTRL_POSES(actors->ctrl_a));
            Menu_DrawShadowText(g_textStrings[4], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                                0.54999995f, (f32)(actors->x + 40), (f32)(actors->y + 55), 0.98999995f);

            actors->x = savedX;
            actors->y = savedY;
            Menu_SetupLight(0x2aaa);
        }

        sprintf(scoreText, intFormat, score);
        Menu_DrawShadowText(scoreText, 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                            1.0f, anchorX[i], anchorY[i], 0.98999995f);
        anchorX[i] = anchorX[i] + 50.0f;

        if (!isWinner) {
            continue;
        }
        Menu_SetPerspective(sh4_ftrc(anchorX[i]), sh4_ftrc(anchorY[i]) + 100, 100, 100, 4000);
        Mat3_SetRotY(&g_menuResultNode.node.xform.rot, (s32)(g_gameTime * 20u));
        Camera_SetOrbit(&g_menuResultNode.node.xform.pos, 4000, 0, 0, 23.0f);
        MeshNode_DrawShared(&g_menuResultNode.node, NULL);
    }
}
