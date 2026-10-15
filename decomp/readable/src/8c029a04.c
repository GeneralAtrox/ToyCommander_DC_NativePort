#include "game.h"

/* Draws the bodies of a level record: each body in the record's list is placed in a row of the
 * perspective, spun about its own axis and drawn. g_levelBounce is eased down afterwards. */
void Menu_DrawLevelRecordBodies(s32 record)
{
    LevelRecord *level = &g_levelRecords[record];
    u32 bodyCount = 0;
    u32 step;
    s32 half;
    s32 baseY;
    s32 index;
    s32 i;

    for (i = 0; i < RECORD_BODY_COUNT; i++) {
        if (level->bodies[i] != NULL) {
            bodyCount++;
        }
    }
    if (bodyCount == 0) {
        return;
    }

    g_levelSpinSeed = (g_gameTime * 50u) & 0xffffu;
    step = (u32)Shc_DivS32(bodyCount, 320u);
    half = (s32)step / 2;
    baseY = half + 25;

    for (index = (s32)bodyCount - 1; index >= 0; index--) {
        RigidBody *body = level->bodies[index];

        if (body != NULL) {
            s32 y = (s32)((u32)index * step + (u32)baseY);

            Menu_SetPerspective(480, y, 100, 90, 4000);
            Mat3_SetRotY(&body->xform.rot, (s32)(g_levelSpinSeed + (u32)index * 8000u));
            Vec3_SetAll(&body->xform.pos, 0.0f);
            Camera_SetOrbit(&body->xform.pos, 4000, 0, 0, 200.0f);
            body->xform.pos.x = g_levelBounce;
            MeshNode_DrawShared((MeshNode *)body, NULL);
        }
    }

    g_levelBounce *= 0.9f;
}
