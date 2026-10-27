#include "game.h"

/* Steers the unit of one viewport: works out whether it may be switched, handles the switch button, then runs
 * the camera, weapon, stick and drive input. */
static void Players_UpdateViewportControls(s32 index)
{
    Viewport *vp = &g_viewports[index];
    Entity *unit;
    EntityExtB *ext;
    RigidBody *body;
    InputMap *input;
    Vec3 horiz;
    f32 along;
    f32 neg_along;
    f32 drive = 0.0f;
    f32 speed_sq = 0.0f;
    s32 upright = 0;
    u32 may_switch = 0;
    s32 camera_count = 0;
    s32 camera_class = 0;

    if ((vp->flags & VIEWPORT_IN_USE) == 0) {
        return;
    }
    unit = vp->followed;
    if (unit == NULL) {
        return;
    }
    ext = unit->ext.b;
    if (ext->value_158 != 0) {
        return;
    }
    input = vp->input_map;
    body = unit->body;

    switch (unit->desc->kind) {
    case UNIT_KIND_K10:
        drive = BODY_FWD_ACCEL(body);
        speed_sq = Vec3_LengthSq(&body->dyn.velocity);
        upright = Mat3_ColumnYWithinAngle(&ext->accel_dir, &body->xform.rot, UNIT_UPRIGHT_ANGLE_K10);
        break;
    case UNIT_KIND_K11:
        drive = *(f32 *)((u8 *)body + 0x140);
        /* Velocity without its component along the gravity direction. */
        along = Vec3_Dot(&ext->accel_dir, &body->dyn.velocity);
        neg_along = -along;
        horiz.x = sh4_fmac(neg_along, ext->accel_dir.x, body->dyn.velocity.x);
        horiz.y = sh4_fmac(neg_along, ext->accel_dir.y, body->dyn.velocity.y);
        horiz.z = sh4_fmac(neg_along, ext->accel_dir.z, body->dyn.velocity.z);
        speed_sq = Vec3_LengthSq(&horiz);
        upright = Mat3_ColumnYWithinAngle(&ext->accel_dir, &body->xform.rot, UNIT_UPRIGHT_ANGLE_K11);
        break;
    case UNIT_KIND_K12:
        drive = BODY_FWD_ACCEL(body);
        speed_sq = Vec3_LengthSq(&body->dyn.velocity);
        upright = Mat3_ColumnYWithinAngle(&ext->accel_dir, &body->xform.rot, UNIT_UPRIGHT_ANGLE_K12);
        break;
    default:
        break;
    }

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        may_switch = 1;
    } else if (upright == 1 && drive == 0.0f) {
        f32 mag = speed_sq;

        if (mag < 0.0f) {
            mag = -mag;
        }
        if (mag < 0.00001f && Unit_AllWheelsOnGround(unit) != 0) {
            may_switch = 1;
        }
    }
    vp->value_08 = may_switch;

    if ((input->pressed & INPUT_ACTION_SWITCH_UNIT) != 0 && may_switch == 1) {
        Entity *next_unit = Viewport_Update(index);

        if (next_unit == NULL) {
            return;
        }
        if (next_unit != vp->followed) {
            Rumble_Stop(vp->port);
        }
        vp->followed = next_unit;
        unit = next_unit;
        ext = unit->ext.b;
    }

    if ((unit->state_flags & ENTITY_STATE_HALTED) != 0) {
        if (vp->halt_time == 0) {
            if (ext->cam_index == 0) {
                ext->cam_index = 1;
            }
            vp->mount_override = 0;
            vp->value_240 = -1;
            vp->bump_dist = 0.0f;
            vp->follow_dist = 8192.0f;
            vp->halt_time = g_gameTime;
            vp->fire_start = 0;
            vp->last_launch = 0;
        } else if (g_gameTime > vp->halt_time + PLAYER_HALT_SWITCH_TICKS) {
            Entity *next_unit = Viewport_Update(index);

            if (next_unit != NULL) {
                if (next_unit == unit) {
                    vp->halt_time = g_gameTime;
                } else {
                    vp->halt_time = 0;
                    vp->followed = next_unit;
                }
            }
        }
        return;
    }

    /* A single held camera button selects the camera class; pressing the same one again cycles its view. */
    if ((input->held & INPUT_ACTION_CAMERA_1) != 0) {
        camera_count++;
    }
    if ((input->held & INPUT_ACTION_CAMERA_2) != 0) {
        camera_count++;
    }
    if ((input->held & INPUT_ACTION_CAMERA_3) != 0) {
        camera_count++;
    }
    if ((input->held & INPUT_ACTION_CAMERA_4) != 0) {
        camera_count++;
    }
    if (camera_count == 1) {
        if ((input->pressed & INPUT_ACTION_CAMERA_1) != 0) {
            camera_class = 1;
        } else if ((input->pressed & INPUT_ACTION_CAMERA_2) != 0) {
            camera_class = 2;
        } else if ((input->pressed & INPUT_ACTION_CAMERA_3) != 0) {
            camera_class = 3;
        } else if ((input->pressed & INPUT_ACTION_CAMERA_4) != 0) {
            camera_class = 4;
        }
        if (camera_class != 0) {
            vp->mount_override = 0;
            vp->value_240 = -1;
            vp->bump_dist = 0.0f;
            vp->follow_dist = 8192.0f;
            if (ext->cam_mode == camera_class) {
                if (ext->cam_index >= 2) {
                    ext->cam_index = 0;
                } else {
                    ext->cam_index++;
                }
            } else {
                ext->cam_mode = camera_class;
            }
        }
    }

    if (Unit_IsUnarmed(unit) != 0) {
        Player_UpdateItemButtons(index);
    } else {
        if ((input->pressed & INPUT_ACTION_CYCLE) != 0) {
            Player_CycleWeapon(index);
        }
        Player_FireMain(index, unit);
        Player_FireSecondary(index, unit);
    }

    Input_CurveStick(&vp->pad->stick_x, &vp->pad->stick_y);
    Input_SquareStick(&vp->pad->stick_x, &vp->pad->stick_y);

    switch (vp->follow_mode) {
    case VIEW_FOLLOW_KIND10:
        Player_DriveK10(index, unit);
        break;
    case VIEW_FOLLOW_KIND11:
        Player_DriveK11(index, unit);
        break;
    case VIEW_FOLLOW_KIND12:
        Player_DriveK12(index, unit);
        break;
    default:
        break;
    }
}

/* Runs the player controls of every viewport, once per frame. */
void Players_UpdateControls(void)
{
    s32 index;

    for (index = 0; index < VIEWPORT_COUNT; index++) {
        Players_UpdateViewportControls(index);
    }
}
