#include "game.h"

/* Fills the normals of the four side planes of the view frustum, in world space, and the plane distances:
 * dists[0] is the camera's depth along the view forward, dists[1..4] the camera's distance to each side plane. */
void Camera_UpdateFrustum(void)
{
    Vec3 *normals = g_frustumNormals;
    f32 *dists = g_frustumDists;

    Xmtrx_LoadMat3(&g_cameraTransform.rot);
    VecAcc_Load(&g_cameraTransform.pos);
    dists[0] = VecAcc_Dot(&g_viewTransform.rot.row[2]);

    normals[0].x = 1.0f;
    normals[0].y = 0.0f;
    normals[0].z = -g_frustumSlopeX;
    Vec3_Normalize(&normals[0], &normals[0]);

    normals[1].x = -normals[0].x;
    normals[1].y = 0.0f;
    normals[1].z = normals[0].z;

    Xmtrx_TransformDir(&normals[0], &normals[0]);
    dists[1] = VecAcc_Dot(&normals[0]);

    Xmtrx_TransformDir(&normals[1], &normals[1]);
    dists[2] = VecAcc_Dot(&normals[1]);

    normals[2].x = 0.0f;
    normals[2].y = 1.0f;
    normals[2].z = -g_frustumSlopeY;
    Vec3_Normalize(&normals[2], &normals[2]);

    normals[3].x = 0.0f;
    normals[3].y = -normals[2].y;
    normals[3].z = normals[2].z;

    Xmtrx_TransformDir(&normals[2], &normals[2]);
    dists[3] = VecAcc_Dot(&normals[2]);

    Xmtrx_TransformDir(&normals[3], &normals[3]);
    dists[4] = VecAcc_Dot(&normals[3]);
}
