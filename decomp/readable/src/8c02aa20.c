#include "game.h"

/* The words after g_overlayButtonCursor (offsets 0xc and 0x10) have no declaration of their own. */
static s32 *overlay_cursor_word(u32 offset)
{
    return (s32 *)((u8 *)&g_overlayButtonCursor + offset);
}

/* The pose array of a menu actor: the pointer at word 0x44 of its animation control block, plus 8. */
static JointPose *menu_actor_poses(u8 *ctrl)
{
    return (JointPose *)(*(u8 **)(ctrl + 0x44) + 8);
}

/* Draws the prompt line, shadowed, at height 420 (the align and depth vary by caller). */
static void draw_prompt_text(const char *text, u32 align, f32 x, f32 depth)
{
    Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, x, 420.0f, depth);
}

/* The first actor is drawn unless the overlay cursor is set, or the menu flags leave it out. */
static s32 menu_actor_a_visible(void)
{
    u32 flags;

    if (*overlay_cursor_word(0x10) != 0) {
        return 1;
    }
    flags = g_menuFlags;
    if ((flags & 0x10000u) != 0) {
        return 1;
    }
    return (flags & 0x102400u) == 0;
}

static void draw_actor_a_prompt(RigidBody *body, u8 *ctrl, s32 show_text)
{
    Vec3_SetAll(&body->xform.pos, 0.0f);
    body->xform.pos.x = 2.0f;
    Anim_Advance((MeshNode *)body, g_gameTime);
    MeshNode_DrawShared((MeshNode *)body, menu_actor_poses(ctrl));
    if (show_text != 0) {
        draw_prompt_text(g_textStrings[4], 4u, 495.0f, 0.99009997f);
    }
}

/* Poses the two menu actors, aims the camera at the second one, and draws the prompt text beside each actor
 * (the second actor's text is drawn only while the overlay cursor is clear). The overlay cursor words are
 * cleared at the end unless the first actor is missing. */
void Menu_DrawActorPrompt(s32 show_text, f32 rate)
{
    MenuActors *actors = &g_menuActors;
    RigidBody *body;
    s32 fov;

    Menu_SetupLight(0x5555);
    fov = sh4_ftrc(4000.0f / rate);
    Menu_SetPerspective(actors->x, actors->y, 100, 90, fov);

    body = actors->body_b;
    if (body == NULL) {
        return;
    }
    Vec3_SetAll(&body->xform.pos, 0.0f);
    body->xform.pos.x = 5.0f;
    Camera_SetOrbit(&body->xform.pos, 10000, 0x7fff, 0, 40.0f);

    if (*overlay_cursor_word(0x10) == 0) {
        body->xform.pos.x = 10.0f;
        Anim_Advance((MeshNode *)body, g_gameTime);
        MeshNode_DrawShared((MeshNode *)body, menu_actor_poses(actors->ctrl_b));
        if (show_text != 0) {
            if ((g_menuFlags & 0x40000100u) != 0) {
                draw_prompt_text(g_textStrings[505], 0u, 552.0f, 0.99009997f);
            } else {
                draw_prompt_text(g_textStrings[3], 0u, 552.0f, 0.099999994f);
            }
        }
    }

    if (*overlay_cursor_word(0x0c) == 0 && menu_actor_a_visible()) {
        body = actors->body_a;
        if (body == NULL) {
            return;
        }
        draw_actor_a_prompt(body, actors->ctrl_a, show_text);
    }

    *overlay_cursor_word(0x10) = 0;
    *overlay_cursor_word(0x0c) = 0;
}
