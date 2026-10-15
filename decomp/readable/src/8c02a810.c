#include "game.h"

/* The joint pose array of a menu actor: the word at +0x44 of its animation control, plus 8. */
static JointPose *Actor_JointPoses(const u8 *ctrl)
{
    u32 poses = *(const u32 *)(ctrl + 0x44);

    return (JointPose *)(uintptr_t)(poses + 8u);
}

/* One shadowed caption line under the actor, at height 420, in the default colour. */
static void Actor_DrawText(const char *text, u32 align, f32 x)
{
    Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                        0.59999996f, x, 420.0f, 0.98999995f);
}

/* Sets up the light and perspective, poses the two menu actors and draws their captions. */
void Menu_DrawActorScreen(s32 show_text)
{
    RigidBody *body_b;
    RigidBody *body_a;

    Menu_SetupLight(0x5555);
    Menu_SetPerspective(0, 370, 640, 90, 4000);

    body_b = g_menuActors.body_b;
    if (body_b == NULL) {
        return;
    }

    Vec3_SetAll(&body_b->xform.pos, 0.0f);
    body_b->xform.pos.x = 5.0f;
    Camera_SetOrbit(&body_b->xform.pos, 10000, 32767, 0, 40.0f);
    body_b->xform.pos.x = 10.0f;

    if (g_menuNoCancel == 0) {
        Anim_Advance((MeshNode *)body_b, g_gameTime);
        MeshNode_DrawShared((MeshNode *)body_b, Actor_JointPoses(g_menuActors.ctrl_b));
    }

    body_a = g_menuActors.body_a;
    if (body_a == NULL) {
        return;
    }

    Vec3_SetAll(&body_a->xform.pos, 0.0f);
    body_a->xform.pos.x = 2.0f;
    Anim_Advance((MeshNode *)body_a, g_gameTime);
    MeshNode_DrawShared((MeshNode *)body_a, Actor_JointPoses(g_menuActors.ctrl_a));

    if (show_text != 0) {
        Actor_DrawText(g_textStrings[458], 4, 300.0f);
        if (g_menuNoCancel == 0) {
            Actor_DrawText(g_textStrings[459], 0, 360.0f);
        }
    } else if (g_menuNoCancel != 0) {
        Actor_DrawText(g_textStrings[4], 4, 300.0f);
    } else {
        Actor_DrawText(g_textStrings[18], 4, 300.0f);
        Actor_DrawText(g_textStrings[7], 0, 360.0f);
    }
}
