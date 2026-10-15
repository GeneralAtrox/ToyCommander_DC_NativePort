#include "game.h"

/* A face is visible when its outward normal points at the camera: the dot product of the normal with the
 * vector from the face's first corner to the camera position is positive. */
s32 Occluder_FaceVisible(const Occluder *occ, s32 face)
{
    const Vec3 *camera = &g_cameraTransform.pos;
    const Vec3 *corner = &occ->corners[occ->faces[face][0]];
    Vec3 to_camera;
    f32 dot;

    to_camera.x = camera->x - corner->x;
    to_camera.y = camera->y - corner->y;
    to_camera.z = camera->z - corner->z;

    dot = Vec3_Dot(&occ->face_normals[face], &to_camera);

    return dot > 0.0f ? 1 : 0;
}
