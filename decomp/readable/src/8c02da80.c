#include "game.h"

/* A pointer as the 32-bit register value the callee sees. */
static u32 PTR(const void *p)
{
    return (u32)(uintptr_t)p;
}

/* The argument registers the callee sees. */
static void set_args(u32 a, u32 b, u32 c, u32 d)
{
    sh4_set_r(4, a);
    sh4_set_r(5, b);
    sh4_set_r(6, c);
    sh4_set_r(7, d);
}

/* Starts the body's animation on the sequence's controller at the current time. */
static void start_anim(RigidBody *body, LibAnimCtrl *ctrl, void *anim)
{
    set_args(PTR(body), PTR(ctrl), PTR(anim), g_gameTime);
    Menu_StartAnim((MeshNode *)body, ctrl, anim, g_gameTime);
}

/* Draws a body with a controller's pose buffer. */
static void draw_body(RigidBody *body, LibAnimCtrl *ctrl)
{
    set_args(PTR(body), PTR(LIB_ANIM_POSE_BUF_JOINTS(ctrl->out)), 0, 0);
    MeshNode_DrawShared((MeshNode *)body, LIB_ANIM_POSE_BUF_JOINTS(ctrl->out));
}

/* Places a body at the menu's slot position. */
static void place_body(RigidBody *body)
{
    if (body == NULL) {
        return;
    }
    body->xform.pos.x = MENU_PLACED_X;
    body->xform.pos.y = MENU_PLACED_Y;
    body->xform.pos.z = 0.0f;
}

/* Draws the menu's body sequence: sets up the camera and light, advances the animation of the
   current step's body, moves to the next step when it ends, and draws the bodies. */
void Menu_DrawBodySequence(void)
{
    LightBlock light;
    Transform light_xf;
    Vec3 light_color;
    Vec3 cam_target;
    Mat3 saved_rot = {0};
    Mat3 saved_rot_70 = {0};
    LibAnimCtrl *menu_seq_ctrl;
    LibAnimCtrl *slot_ctrl;
    RigidBody *body = NULL;
    RigidBody *body_70 = NULL;
    s32 step;
    u32 out4;
    u32 out5;
    u32 out6;
    u32 out7;
    u32 flash_left;
    f32 flash_left_f;

    if (g_menuSlotBody2D == NULL) {
        return;
    }
    if (g_menuSlotBody67 == NULL) {
        return;
    }

    Menu_ClearLights();

    set_args(PTR(&light_xf.rot), 0, 0, 0);
    Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
    set_args(PTR(&light_xf.pos), sh4_r(5), sh4_r(6), sh4_r(7));
    Vec3_SetAll(&light_xf.pos, 0.0f);
    light_xf.pos.z = 1000.0f;
    set_args(PTR(&light_color), sh4_r(5), sh4_r(6), sh4_r(7));
    Vec3_SetAll(&light_color, 1.0f);
    set_args(PTR(&light), PTR(&light_xf), 0x80000004u, PTR(&light_color));
    Light_Init((Light *)&light, &light_xf, 0x80000004u, (ColorRgbF *)&light_color,
               2400.0f, 4500.0f, 1.0f, 1.0f);
    set_args(PTR(&light), sh4_r(5), sh4_r(6), sh4_r(7));
    Light_AddToList((Light *)&light);

    set_args(0, 0, (u32)sh4_ftrc(g_screenWidth), (u32)sh4_ftrc(g_screenHeight));
    Menu_SetPerspective(0, 0, (s32)sh4_ftrc(g_screenWidth), (s32)sh4_ftrc(g_screenHeight), 4000);

    set_args(PTR(&cam_target), sh4_r(5), sh4_r(6), sh4_r(7));
    Vec3_SetAll(&cam_target, 0.0f);
    set_args(PTR(&cam_target), 0, 32767, 0);
    Camera_SetOrbit(&cam_target, 0, 32767, 0, 1000.0f);

    menu_seq_ctrl = (LibAnimCtrl *)g_menuSeqCtrl;
    slot_ctrl = (LibAnimCtrl *)g_menuSequence.ctrl;

    step = g_menuSequence.step;
    if (step == 1 || step == 3 || step == 4 || step == 5 || step == 6 || step == 9) {
        body = g_menuSlotBody67;
    } else if (step == 2) {
        body = g_menuSlotBody2D;
    } else if (step == 7 || step == 8) {
        body = g_menuSlotBody2D;
        body_70 = g_menuSlotBody70;
    }
    out4 = (u32)(uintptr_t)g_menuSlotBody2D;
    out5 = sh4_r(5);
    out6 = sh4_r(6);
    out7 = sh4_r(7);
    if (body == NULL) {
        sh4_set_r(4, out4);
        sh4_set_r(5, out5);
        return;
    }

    saved_rot = body->xform.rot;
    if (body_70 != NULL) {
        saved_rot_70 = body_70->xform.rot;
    }

    if (step != 8) {
        set_args(PTR(body), g_gameTime, 0, 0);
        g_sequenceAnimResult = Anim_Advance((MeshNode *)body, g_gameTime);
        out4 = sh4_r(4);
        out5 = sh4_r(5);
        out6 += sh4_r(6);
        out7 += sh4_r(7);
    }
    if (step == 7 && body_70 != NULL) {
        set_args(PTR(body_70), g_gameTime, 0, 0);
        Anim_Advance((MeshNode *)body_70, g_gameTime);
        out4 = (u32)(uintptr_t)body_70;
        out5 = sh4_r(5);
        out6 += sh4_r(6);
        out7 += sh4_r(7);
    }

    if ((g_sequenceAnimResult & 1) != 0) {
        s32 called = 1;

        out4 = (u32)(uintptr_t)g_menuSlotBody67;
        out5 = (u32)(uintptr_t)g_menuSlotBody2D;
        /* The animation ended: move to the next step (step 8 stays while its flash runs). */
        if (step != 8) {
            step++;
        }
        if (step > 9) {
            step = 1;
        }
        g_menuSequence.step = step;

        switch (step) {
        case 1:
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[0]);
            break;
        case 2:
            body = g_menuSlotBody2D;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anim_6e);
            break;
        case 3:
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[1]);
            break;
        case 4:
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[2]);
            break;
        case 5:
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[3]);
            break;
        case 6:
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[4]);
            break;
        case 7:
            body = g_menuSlotBody2D;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anim_6f);
            body_70 = g_menuSlotBody70;
            if (body_70 != NULL) {
                saved_rot_70 = body_70->xform.rot;
            }
            start_anim(body_70, slot_ctrl, g_menuSequence.anim_71);
            g_sequenceFlashEnd = 0;
            break;
        case 8:
            body = g_menuSlotBody2D;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            body_70 = g_menuSlotBody70;
            if (body_70 != NULL) {
                saved_rot_70 = body_70->xform.rot;
            }
            if (g_sequenceFlashEnd == 0) {
                g_sequenceFlashEnd = g_gameTime + 3000u;
                set_args(PTR(&g_sequenceFlashMaterial), sizeof(Material), 0, 0);
                Mem_Zero(&g_sequenceFlashMaterial, sizeof(Material));
                out4 = sh4_r(4);
                out5 = sh4_r(5);
                out6 += sh4_r(6);
                out7 += sh4_r(7);
                g_sequenceFlashMaterial.flags = MATERIAL_COLOR0 | MATERIAL_COLOR1
                                                | MATERIAL_ALPHA | MATERIAL_VALUE30;
            }
            called = 0;
            break;
        case 9:
            g_sequenceFlashEnd = 0;
            body = g_menuSlotBody67;
            if (body != NULL) {
                saved_rot = body->xform.rot;
            }
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[5]);
            break;
        default:
            called = 0;
            break;
        }
        if (called) {
            out4 = sh4_r(4);
            out5 = sh4_r(5);
            out6 = sh4_r(6);
            out7 = sh4_r(7);
        }

        place_body(body);
        place_body(body_70);
    }

    if (body == NULL) {
        sh4_set_r(4, out4);
        sh4_set_r(5, out5);
        return;
    }

    if (step != 8) {
        draw_body(body, menu_seq_ctrl);
        out4 = (u32)(uintptr_t)body;
        out5 = sh4_r(5);
        out6 += sh4_r(6);
        out7 += sh4_r(7);
    }
    out4 = (u32)step;
    if (step == 7 && body_70 != NULL) {
        draw_body(body_70, slot_ctrl);
        out4 = sh4_r(4);
        out5 = sh4_r(5);
        out6 += sh4_r(6);
        out7 += sh4_r(7);
    } else if (step == 8 && body_70 != NULL) {
        /* The flash fades out over its time; its material overrides the body's colours. */
        g_materialOverride = &g_sequenceFlashMaterial;
        if (g_gameTime < g_sequenceFlashEnd) {
            flash_left = g_sequenceFlashEnd - g_gameTime;
            flash_left_f = (f32)(s32)flash_left;
            if ((s32)flash_left < 0) {
                flash_left_f = flash_left_f + 4294967296.0f;
            }
            g_materialOverrideWeight = 1.0f - flash_left_f * 0.00033333333f;
        } else {
            g_materialOverrideWeight = 1.0f;
            g_menuSequence.step = g_menuSequence.step + 1;
            body = g_menuSlotBody67;
            start_anim(body, menu_seq_ctrl, g_menuSequence.anims[5]);
            out4 = sh4_r(4);
            out5 = (u32)(uintptr_t)g_menuSeqCtrl;
            out6 = sh4_r(6);
            out7 = sh4_r(7);
        }
        draw_body(body_70, slot_ctrl);
        out4 = sh4_r(4);
        out5 = sh4_r(5);
        out6 += sh4_r(6);
        out7 += sh4_r(7);
        g_materialOverride = NULL;
    }

    /* Put back the rotations saved before the animations ran. */
    if (body != NULL) {
        body->xform.rot = saved_rot;
    }
    if (body_70 != NULL) {
        body_70->xform.rot = saved_rot_70;
    }
    set_args(out4, out5, out6, out7);
}
