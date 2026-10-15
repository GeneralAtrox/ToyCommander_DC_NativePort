#include "game.h"

/* The joint poses of a LibAnimCtrl: its pose block (word 0x44) holds them from +8. */
static JointPose *anim_ctrl_poses(u8 *ctrl)
{
    return (JointPose *)(*(u8 **)(ctrl + 0x44) + 8);
}

/* Puts a body at the menu's placed position. */
static void place_body(RigidBody *body)
{
    if (body == NULL) {
        return;
    }
    body->xform.pos.x = MENU_PLACED_X;
    body->xform.pos.y = MENU_PLACED_Y;
    body->xform.pos.z = 0.0f;
}

/* Starts an animation on a body. The body's rotation is saved first and put back at the end. */
static void start_body_anim(RigidBody *body, Mat3 *saved_rot, void *anim)
{
    if (body != NULL) {
        *saved_rot = body->xform.rot;
    }
    Menu_StartAnim((MeshNode *)body, (LibAnimCtrl *)g_menuSeqCtrl, anim, g_gameTime);
}

/* Draws the menu body sequence: sets up the light, the perspective and the camera, runs the current
   step's animation, and draws the bodies. */
void Menu_DrawBodySequence(void)
{
    RigidBody *body;
    RigidBody *body70;
    Mat3 body_rot;
    Mat3 body70_rot = {0};
    Transform light_xf;
    ColorRgbF light_color;
    Light light;
    Vec3 target;
    u32 flash_ticks_left;
    f32 remaining;
    f32 scaled;

    if (g_menuSlotBody2D == NULL || g_menuSlotBody67 == NULL) {
        return;
    }

    Menu_ClearLights();

    Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
    Vec3_SetAll(&light_xf.pos, 0.0f);
    light_xf.pos.z = 1000.0f;
    Vec3_SetAll((Vec3 *)&light_color, 1.0f);
    Light_Init(&light, &light_xf, LIGHT_ON | 0x4u, &light_color, 2400.0f, 4500.0f, 1.0f, 1.0f);
    Light_AddToList(&light);

    Menu_SetPerspective(0, 0, sh4_ftrc(g_screenWidth), sh4_ftrc(g_screenHeight), 4000);

    Vec3_SetAll(&target, 0.0f);
    Camera_SetOrbit(&target, 0, 32767, 0, 1000.0f);

    body = NULL;
    body70 = NULL;
    switch (g_menuSequence.step) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
        body = g_menuSlotBody67;
        break;
    case 2:
        body = g_menuSlotBody2D;
        break;
    case 7:
    case 8:
        body = g_menuSlotBody2D;
        body70 = g_menuSlotBody70;
        break;
    default:
        break;
    }
    if (body == NULL) {
        return;
    }
    body_rot = body->xform.rot;
    if (body70 != NULL) {
        body70_rot = body70->xform.rot;
    }

    if (g_menuSequence.step != 8) {
        g_sequenceAnimResult = Anim_Advance((MeshNode *)body, g_gameTime);
    }
    if (g_menuSequence.step == 7 && body70 != NULL) {
        Anim_Advance((MeshNode *)body70, g_gameTime);
    }

    if (g_sequenceAnimResult & 1u) {
        if (g_menuSequence.step != 8) {
            g_menuSequence.step += 1;
        }
        if (g_menuSequence.step > 9) {
            g_menuSequence.step = 1;
        }

        switch (g_menuSequence.step) {
        case 1:
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[0]);
            break;
        case 2:
            body = g_menuSlotBody2D;
            start_body_anim(body, &body_rot, g_menuSequence.anim_6e);
            break;
        case 3:
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[1]);
            break;
        case 4:
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[2]);
            break;
        case 5:
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[3]);
            break;
        case 6:
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[4]);
            break;
        case 7:
            body = g_menuSlotBody2D;
            start_body_anim(body, &body_rot, g_menuSequence.anim_6f);
            body70 = g_menuSlotBody70;
            if (body70 != NULL) {
                body70_rot = body70->xform.rot;
            }
            Menu_StartAnim((MeshNode *)body70, (LibAnimCtrl *)g_menuSequence.ctrl,
                           g_menuSequence.anim_71, g_gameTime);
            g_sequenceFlashEnd = 0;
            break;
        case 8:
            body = g_menuSlotBody2D;
            if (body != NULL) {
                body_rot = body->xform.rot;
            }
            body70 = g_menuSlotBody70;
            if (body70 != NULL) {
                body70_rot = body70->xform.rot;
            }
            if (g_sequenceFlashEnd == 0) {
                g_sequenceFlashEnd = g_gameTime + 3000u;
                Mem_Zero(&g_sequenceFlashMaterial, (u32)sizeof(g_sequenceFlashMaterial));
                g_sequenceFlashMaterial.flags = MATERIAL_COLOR0 | MATERIAL_COLOR1 | MATERIAL_ALPHA | MATERIAL_VALUE30;
            }
            break;
        case 9:
            g_sequenceFlashEnd = 0;
            body = g_menuSlotBody67;
            start_body_anim(body, &body_rot, g_menuSequence.anims[5]);
            break;
        default:
            break;
        }
        place_body(body);
        place_body(body70);
    }

    if (body == NULL) {
        return;
    }
    if (g_menuSequence.step != 8) {
        MeshNode_DrawShared((MeshNode *)body, anim_ctrl_poses(g_menuSeqCtrl));
    }

    if (g_menuSequence.step == 7 && body70 != NULL) {
        MeshNode_DrawShared((MeshNode *)body70, anim_ctrl_poses(g_menuSequence.ctrl));
    } else if (g_menuSequence.step == 8 && body70 != NULL) {
        /* The flash material fades out over the flash time; the step then moves on. */
        g_materialOverride = &g_sequenceFlashMaterial;
        if (g_gameTime >= g_sequenceFlashEnd) {
            g_materialOverrideWeight = 1.0f;
            g_menuSequence.step += 1;
            body = g_menuSlotBody67;
            Menu_StartAnim((MeshNode *)body, (LibAnimCtrl *)g_menuSeqCtrl, g_menuSequence.anims[5], g_gameTime);
        } else {
            flash_ticks_left = g_sequenceFlashEnd - g_gameTime;
            remaining = (f32)(s32)flash_ticks_left;
            if ((s32)flash_ticks_left < 0) {
                remaining = remaining + 4294967296.0f;
            }
            scaled = remaining * 0.00033333333f;
            g_materialOverrideWeight = 1.0f - scaled;
        }
        MeshNode_DrawShared((MeshNode *)body70, anim_ctrl_poses(g_menuSequence.ctrl));
        g_materialOverride = NULL;
    }

    if (body != NULL) {
        body->xform.rot = body_rot;
    }
    if (body70 != NULL) {
        body70->xform.rot = body70_rot;
    }
}
