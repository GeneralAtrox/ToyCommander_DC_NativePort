#include "game.h"

/* The mount's offset from the body: its distance along (dir_x, 0, dir_z). */
static Vec3 cam_mount_offset(const CamMount *mount, f32 dir_x, f32 dir_z)
{
    Vec3 offset;

    offset.x = dir_x * mount->distance;
    offset.y = 0.0f * mount->distance;
    offset.z = dir_z * mount->distance;
    return offset;
}

/* Writes the camera pose of mount `index` for `mode` into out and returns 1. Mode 2 is the front mount, 3 left,
 * 4 right, any other mode back. Returns 0 and writes nothing if that mount is not enabled. */
s32 Entity_GetCamMount(Entity *ent, Transform *out, s32 mode, s32 index)
{
    RigidBody *body = ent->body;
    CamMountSet *mounts = *(CamMountSet **)((u8 *)ent->ext.base + 0x20c);
    CamMount *mount;
    Mat3 mount_rot;
    Mat3 turn;
    Mat3 body_turned;
    Vec3 offset;

    if (mounts == NULL) {
        return 0;
    }

    switch (mode) {
    case 2:
        if ((mounts->flags & CAM_MOUNT_FRONT) == 0u) {
            return 0;
        }
        mount = mounts->front + index;
        offset = cam_mount_offset(mount, 0.0f, 1.0f);
        Mat3_SetRotX(&mount_rot, -mount->angle_a);
        Mat3_MulVec3(&out->pos, &mount_rot, &offset);
        Mat3_SetRotX(&mount_rot, mount->angle_b);
        Mat3_SetRotY(&turn, 0x8000u);
        Mat3_Mul(&body_turned, &body->xform.rot, &turn);
        Mat3_Mul(&out->rot, &body_turned, &mount_rot);
        break;

    case 3:
        if ((mounts->flags & CAM_MOUNT_LEFT) == 0u) {
            return 0;
        }
        mount = mounts->left + index;
        offset = cam_mount_offset(mount, -1.0f, 0.0f);
        Mat3_SetRotZ(&mount_rot, -mount->angle_a);
        Mat3_MulVec3(&out->pos, &mount_rot, &offset);
        Mat3_SetRotX(&mount_rot, mount->angle_b);
        Mat3_SetRotY(&turn, 0x4000u);
        Mat3_Mul(&body_turned, &body->xform.rot, &turn);
        Mat3_Mul(&out->rot, &body_turned, &mount_rot);
        break;

    case 4:
        if ((mounts->flags & CAM_MOUNT_RIGHT) == 0u) {
            return 0;
        }
        mount = mounts->right + index;
        offset = cam_mount_offset(mount, 1.0f, 0.0f);
        Mat3_SetRotZ(&mount_rot, mount->angle_a);
        Mat3_MulVec3(&out->pos, &mount_rot, &offset);
        Mat3_SetRotX(&mount_rot, mount->angle_b);
        Mat3_SetRotY(&turn, 0xffffc000u);
        Mat3_Mul(&body_turned, &body->xform.rot, &turn);
        Mat3_Mul(&out->rot, &body_turned, &mount_rot);
        break;

    default:
        if ((mounts->flags & CAM_MOUNT_BACK) == 0u) {
            return 0;
        }
        mount = mounts->back + index;
        offset = cam_mount_offset(mount, 0.0f, -1.0f);
        Mat3_SetRotX(&mount_rot, mount->angle_a);
        Mat3_MulVec3(&out->pos, &mount_rot, &offset);
        Mat3_SetRotX(&mount_rot, mount->angle_b);
        Mat3_Mul(&out->rot, &body->xform.rot, &mount_rot);
        break;
    }

    /* Move the offset into the body's frame: out->pos = body * (offset from the mount). */
    offset = out->pos;
    Vec3_Transform(&out->pos, &body->xform, &offset);
    return 1;
}
